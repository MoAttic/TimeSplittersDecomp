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
extern void textSelect(int font);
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

#ifndef VERSION_US_1_1
__asm__(".include \"asm/fn/loadingGfx.s\"");
#else
void loadingGfx(void)
{
	int tex[3];
	int w, h;
	int x, y;
	char buf[2000];
	int i;

	windowSet(currentplayer->x, currentplayer->y, currentplayer->w, currentplayer->h);
	windowGfx();
	for (i = 0; i < 3; i++) {
		tex[i] = preloadGetTexName(loadingtexfilenames[i])->tex;
	}
	dlSetClipTag(1);
	dlSelectTextureKick(tex[0]);
	dlTextureRectangle(64, 10, 576, 74, 0, 0, 8192, 2048, 0x7f7f7f7f);
	dlSelectTextureKick(tex[1]);
	dlTextureRectangle(64, 74, 576, 138, 0, 0, 8192, 2048, 0x7f7f7f7f);
	dlSelectTextureKick(tex[2]);
	dlTextureRectangle(64, 138, 576, 170, 0, 0, 8192, 1024, 0x7f7f7f7f);
	sprintf(buf, languages[cur_language][854]);
	textSelect(1);
	fontflags |= 1;
	textSize(&w, &h, buf);
	x = window.centrex - w / 2;
	y = window.bottom - h - 10;
	dlSetBlend(1);
	textPrint(&x, &y, buf, 0x7f7f7f7f);
	fontflags &= ~1;
}
#endif
