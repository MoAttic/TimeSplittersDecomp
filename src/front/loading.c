/* TimeSplitters (USA) v2.00, front/loading.c. */
typedef struct {
	int pad0[16];
	int level;
	int pad1[3];
	int pad2[8];
} DemoStart;

typedef struct {
	int pad0;
	int x, y, w, h;
} PlayerView;

typedef struct {
	int pad0[2];
	int centrex;
	int pad1[3];
	int bottom;
	int centrey;
} Window;

typedef struct {
	int pad0[5];
	int tex;
} TexName;

extern int sprintf(char *buf, char *fmt, ...);
extern void *memset();
extern void preloadAddTexName(char *name, int flags);
extern TexName *preloadGetTexName(char *name);
extern void gameDeferedReset(DemoStart *start);
extern void windowSet(int x, int y, int w, int h);
extern void windowGfx(void);
extern void dlSetClipTag(int tag);
extern void dlSelectTextureKick(int tex);
extern void dlTextureRectangle(int x0, int y0, int x1, int y1, int u, int v, int du, int dv, int col);
extern void dlSetBlend(int mode);
extern int textSelect(int font);
extern void textSize(int *w, int *h, char *str);
extern void textPrint(int *x, int *y, char *str, int col);

extern PlayerView *currentplayer;
extern int cur_language;
extern char **languages[];
extern unsigned char fontflags;
extern Window window;

static int state;
static int count;
#ifdef VERSION_EU
int curitem __attribute__((section(".sbss")));
const char *items[6] = { "English", "Francais", "Deutsch", "Italiano", "Spanish", 0 };
#endif
static char loadingtexfilenames[3][100];

/**
 * Resets the loading screen state.
 */
void loadingReset(void)
{
#ifdef VERSION_EU
	count = 0;
	state = 0;
	curitem = 0;
#else
	state = 2;
	count = 0;
#endif
}

/**
 * Queues the loading screen textures.
 */
void loadingPreload(void)
{
	int i;

	for (i = 0; i < 3; i++) {
		sprintf(loadingtexfilenames[i], "host0:textures/misc/loading%db.qpm", i + 1);
		preloadAddTexName(loadingtexfilenames[i], 0);
	}
}

#ifdef VERSION_EU
extern int sceScfGetLanguage(void);
extern int joyNewBut(int pad);
/**
 * Per frame update of the loading screen, which picks the language art and starts the attract
 * demo.
 */
void loadingTick(void)
{
	DemoStart start;

	if (state == 0) {
		switch (sceScfGetLanguage()) {
		case 1:
			cur_language = 0;
			state = 2;
			break;
		case 2:
			cur_language = 1;
			state = 2;
			break;
		case 5:
			cur_language = 2;
			state = 2;
			break;
		case 4:
			cur_language = 3;
			state = 2;
			break;
		case 3:
			cur_language = 4;
			state = 2;
			break;
		case 0:
		case 7:
		default:
			state = 1;
			break;
		}
	}
	if (state == 1) {
		if (joyNewBut(0) & 0x1000) {
			curitem = (curitem < 1) ? 4 : curitem - 1;
		} else if (joyNewBut(0) & 0x4000) {
			curitem = (curitem > 3) ? 0 : curitem + 1;
		} else if (joyNewBut(0) & 0x8f0) {
			switch (curitem) {
			case 0:
				cur_language = 0;
				break;
			case 1:
				cur_language = 1;
				break;
			case 3:
				cur_language = 2;
				break;
			case 2:
				cur_language = 3;
				break;
			case 4:
				cur_language = 4;
				break;
			}
			state = 2;
		}
	} else {
		count++;
		if (count == 10) {
			memset(&start, 0, 112);
			start.level = 102;
			gameDeferedReset(&start);
		}
	}
}
#else
/**
 * Per frame update of the loading screen, which picks the language art and starts the attract
 * demo.
 */
void loadingTick(void)
{
	DemoStart start;

	count++;
	if (count == 10) {
		memset(&start, 0, 112);
		start.level = 102;
		gameDeferedReset(&start);
	}
}
#endif

#ifdef VERSION_EU
typedef struct {
	int pad[3];
	int h;
} MenuFont;
extern MenuFont *curfont;
extern unsigned char flashalpha;
extern void guiFlashAlpha(void);
extern int textWidth(const char *s);
extern void textOutline(int x, int y, const char *s, int fg, int bg);
extern void guiTriGradient(int x, int y, int x2, int y2, int colour, int size, int flags);
#define LOADING_TOP 27
#else
#define LOADING_TOP 10
#endif

/**
 * Draws the loading screen.
 */
void loadingGfx(void)
{
	char buf[2000];
	int tex[3];
#ifdef VERSION_EU
	int px, py;
#endif
	int w, h;
	int x, y;
	int j;

	windowSet(currentplayer->x, currentplayer->y, currentplayer->w, currentplayer->h);
	windowGfx();
#ifdef VERSION_EU
	if (state == 1) {
		int i;
		int old = textSelect(2);
		int step = ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) + 2;
		int row = window.centrey;
		unsigned int fg, bg;
		row -= step * 5 / 2;
		dlSetBlend(1);
		guiFlashAlpha();
		fg = ((unsigned)flashalpha << 24) | 0x787880;
		bg = ((flashalpha + 40) << 7) | 0x80;
		for (i = 0; i < 5; i++) {
			px = window.centrex - textWidth(items[i]) / 2;
			py = row;
			if (i == curitem) {
				guiTriGradient(window.centrex, py + 8, window.centrex - 128, py, (flashalpha << 15) | 0x8080, 128, 0);
				guiTriGradient(window.centrex, py + 8, window.centrex - 128, py + 16, (flashalpha << 15) | 0x8080, 128, 0);
				guiTriGradient(window.centrex, py + 8, window.centrex + 128, py, (flashalpha << 15) | 0x8080, 128, 0);
				guiTriGradient(window.centrex, py + 8, window.centrex + 128, py + 16, (flashalpha << 15) | 0x8080, 128, 0);
				textOutline(px, py, items[i], fg, bg);
			} else {
				textPrint(&px, &py, (char *)items[i], 0x50505080);
			}
			row += step;
		}
		textSelect(old);
		return;
	}
#endif
	for (j = 0; j < 3; j++) {
		tex[j] = preloadGetTexName(loadingtexfilenames[j])->tex;
	}
	dlSetClipTag(1);
	dlSelectTextureKick(tex[0]);
	dlTextureRectangle(64, LOADING_TOP, 576, LOADING_TOP + 64, 0, 0, 8192, 2048, 0x7f7f7f7f);
	dlSelectTextureKick(tex[1]);
	dlTextureRectangle(64, LOADING_TOP + 64, 576, LOADING_TOP + 128, 0, 0, 8192, 2048, 0x7f7f7f7f);
	dlSelectTextureKick(tex[2]);
	dlTextureRectangle(64, LOADING_TOP + 128, 576, LOADING_TOP + 160, 0, 0, 8192, 1024, 0x7f7f7f7f);
	sprintf(buf, languages[cur_language][854]);
	textSelect(1);
	fontflags |= 1;
	textSize(&w, &h, buf);
#ifdef VERSION_EU
	x = window.centrex - w / 2;
#else
	x = w / 2;
	x = window.centrex - x;
#endif
	y = window.bottom - h - 10;
	dlSetBlend(1);
	textPrint(&x, &y, buf, 0x7f7f7f7f);
	fontflags &= ~1;
}
