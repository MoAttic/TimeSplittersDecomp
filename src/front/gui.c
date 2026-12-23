#include "../../include/gui.h"
typedef struct {
	int unk00;
	int unk04;
	int w;
	int h;
} Font;

typedef struct {
	int x1;
	int x2;
	int cx;
	int unk0c;
	int unk10;
	int y1;
	int y2;
	int unk1c;
	int w;
	int cy;
} Window;

typedef struct {
	unsigned int col;
	int x, y;
} GuiVtx;

typedef struct {
	int pad;
	unsigned short *texinfos;
} TexBuf;

extern int preloadGetTexName(const char *name);
extern void dlSelectTextureKick(int tex);
extern void dlTextureRectangle(int x1, int y1, int x2, int y2, int texU1, int texV1, int texU2, int texV2, unsigned int col);
extern void dlTextureRectangleFloat(int texU1, int texV1, int texU2, int texV2, int col, float x1, float y1, float x2, float y2);
extern void dlDrawTriangleStrip(GuiVtx *vtx, int count, int unk);
extern void dlFillRectangle(int x1, int y1, int x2, int y2, unsigned int col);
extern int dlSetBlend(int mode);
extern int dlSetDitherMatrix(int mode);
extern int dlSetZB(int mode);
extern int textSelect(int font);
extern void textSize(int *w, int *h, const char *str);
extern void textOutline(int x, int y, const char *str, unsigned int col1, unsigned int col2);
extern double floor(double x);
extern void preloadAddTexName(const char *name, int flags);
extern int sprintf(char *buf, const char *fmt, ...);
extern char *strchr(const char *s, int c);
extern unsigned int strlen(const char *s);
extern int textWidth(const char *s);

extern Font *curfont;
extern unsigned char fontflags;
extern Window window;

extern int tickframenum;
extern int lvlevelnum;
extern int texnum_text_gfx[9];
extern TexBuf *thistexbuf;
extern int cur_language;
extern char **languages[];

#ifdef VERSION_US_1_1
extern const char gui_loading_str[];
__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.word 0\n"
"gui_loading_str:\n"
	"\t.asciz \"LOADING\"\n"
	"\t.popsection\n"
);
#endif
unsigned char flashalpha __attribute__((section(".sdata"))) = 0;
unsigned char quickflash __attribute__((section(".sdata"))) = 0;
#ifdef VERSION_US_2_0
static const int sdata_5f __attribute__((section(".sdata"))) = 0x5f;
#endif



char buttontex_filenames[5][38] __attribute__((section(".bss")));
char cursortex_filenames[37][38] __attribute__((section(".bss")));
int cursortexnum[38] __attribute__((section(".bss")));

/**
 * Updates the pulsing alpha used for flashing items.
 */
void guiFlashAlpha(void)
{
	flashalpha = tickframenum & 0x7f;
	if (flashalpha >= 64) {
		flashalpha = 128 - flashalpha;
	}
	flashalpha += 64;
	quickflash = (tickframenum & 0x20) ? 128 : 64;
}

#ifdef VERSION_US_2_0
extern const char guiButtonTextureFormat[];
extern const char guiCursorTextureFormat[];
#else
#define guiButtonTextureFormat "host0:textures/misc/mm_button0%d.qpm"
#define guiCursorTextureFormat "host0:textures/misc/mm_cursor%d.qpm"
#endif
/**
 * Queues the button textures.
 */
void guiPreload(void)
{
	int i;
	for (i = 4; i >= 0; i--) {
		sprintf(buttontex_filenames[i], guiButtonTextureFormat, i + 1);
		preloadAddTexName(buttontex_filenames[i], 0);
	}
	for (i = 0; i < 37; i++) {
		if (lvlevelnum == 103 || (unsigned int)(i - 24) >= 12) {
			sprintf(cursortex_filenames[i], guiCursorTextureFormat, i + 1);
			preloadAddTexName(cursortex_filenames[i], 0);
		}
	}
}

/**
 * Looks up the loaded button textures.
 */
void guiRestart(void)
{
	int i;
	for (i = 4; i >= 0; i--) {
		texnum_text_gfx[i] = *(int *)(preloadGetTexName(buttontex_filenames[i]) + 20);
	}
	for (i = 0; i < 37; i++) {
		if (lvlevelnum == 103 || (unsigned int)(i - 24) >= 12) {
			cursortexnum[i] = *(int *)(preloadGetTexName(cursortex_filenames[i]) + 20);
		}
	}
}

/**
 * Resets the gui, which is the same work as a restart.
 */
void guiReset(void)
{
	guiRestart();
}

/**
 * Draws a button icon.
 *
 * @param x Left edge in pixels.
 * @param y Top edge in pixels.
 * @param idx Button image index.
 * @param lit Non zero to draw it lit.
 */
void guiDrawButton(int x, int y, int idx, int lit)
{
	int tex = texnum_text_gfx[idx];
	int w = thistexbuf->texinfos[tex * 20];
	int h = thistexbuf->texinfos[tex * 20 + 1];
	dlSelectTextureKick(tex);
	dlTextureRectangle(x, y, x + 24, y + 11, 0, 0, w << 4, h << 4, lit ? 0x7f7f7f7f : 0x5f5f5f3f);
}

/**
 * Gets the width of a gui image.
 *
 * @param idx Image index.
 * @return Width in pixels.
 */
int guiGetImageWidth(int idx)
{
	return thistexbuf->texinfos[cursortexnum[idx] * 20];
}

/**
 * Gets the height of a gui image.
 *
 * @param idx Image index.
 * @return Height in pixels.
 */
int guiGetImageHeight(int idx)
{
	return thistexbuf->texinfos[cursortexnum[idx] * 20 + 1];
}

/**
 * Draws a gui image at a position.
 *
 * @param idx Image index.
 * @param x Left edge in pixels.
 * @param y Top edge in pixels.
 * @param col Packed color.
 */
void guiDrawImage(int idx, float x, float y, unsigned int col)
{
	int tex = cursortexnum[idx];
	int w = thistexbuf->texinfos[tex * 20];
	int h = thistexbuf->texinfos[tex * 20 + 1];
	dlSelectTextureKick(tex);
	dlTextureRectangleFloat(0, 0, (w - 1) << 4, (h - 1) << 4, col, x, y, x + (float)w, y + (float)h * 0.5f);
}

/**
 * Converts a hue, saturation and value to a packed color.
 *
 * @param h Hue.
 * @param s Saturation.
 * @param v Value.
 * @return Packed color.
 */
unsigned int hsv2col(float h, float s, float v)
{
	int i;
	float fl;
	float f;
	int a, b, c, d;
	while (h >= 360.0f) {
		h -= 360.0f;
	}
	h /= 60.0f;
	fl = (float)floor((double)h);
	i = (int)fl;
	f = h - fl;
	a = (int)((v * (1.0f - s)) * 127.0f) & 0xff;
	d = (int)(v * 127.0f) & 0xff;
	b = (int)((v * (1.0f - (s * f))) * 127.0f) & 0xff;
	c = (int)((v * (1.0f - (s * (1.0f - f)))) * 127.0f) & 0xff;
	switch (i) {
	case 0:
		return (d << 24) | (c << 16) | (a << 8) | 0x80;
	case 1:
		return (b << 24) | (d << 16) | (a << 8) | 0x80;
	case 2:
		return (a << 24) | (d << 16) | (c << 8) | 0x80;
	case 3:
		return (a << 24) | (b << 16) | (d << 8) | 0x80;
	case 4:
		return (c << 24) | (a << 16) | (d << 8) | 0x80;
	case 5:
		return (d << 24) | (a << 16) | (b << 8) | 0x80;
	default:
		return 0;
	}
}

/**
 * Fills a rectangle with a horizontal alpha gradient.
 *
 * @param x1 Left edge.
 * @param y1 Top edge.
 * @param x2 Right edge.
 * @param y2 Bottom edge.
 * @param col Packed color, its alpha byte is ignored.
 * @param alphaA Alpha at the left edge.
 * @param alphaB Alpha at the right edge.
 */
void guiHGradient(int x1, int y1, int x2, int y2, unsigned int col, int alphaA, int alphaB)
{
	GuiVtx v[4];
	unsigned int c2;
	unsigned int c1;
	col &= ~0xffU;
	c2 = col | (alphaB & 0xff);
	c1 = col | (alphaA & 0xff);
	v[0].col = c1;
	v[0].x = x1;
	v[0].y = y1;
	v[1].col = c2;
	v[1].x = x2;
	v[1].y = y1;
	v[2].col = c1;
	v[2].x = x1;
	v[2].y = y2;
	v[3].col = c2;
	v[3].x = x2;
	v[3].y = y2;
	dlDrawTriangleStrip(v, 4, 0);
}

/**
 * Fills a rectangle with a vertical alpha gradient.
 *
 * @param x1 Left edge.
 * @param y1 Top edge.
 * @param x2 Right edge.
 * @param y2 Bottom edge.
 * @param col Packed color, its alpha byte is ignored.
 * @param alphaA Alpha at the top edge.
 * @param alphaB Alpha at the bottom edge.
 */
void guiVGradient(int x1, int y1, int x2, int y2, unsigned int col, int alphaA, int alphaB)
{
	GuiVtx v[4];
	unsigned int c2;
	unsigned int c1;
	col &= ~0xffU;
	c2 = col | (alphaB & 0xff);
	c1 = col | (alphaA & 0xff);
	v[0].col = c1;
	v[0].x = x1;
	v[0].y = y1;
	v[1].col = c1;
	v[1].x = x2;
	v[1].y = y1;
	v[2].col = c2;
	v[2].x = x1;
	v[2].y = y2;
	v[3].col = c2;
	v[3].x = x2;
	v[3].y = y2;
	dlDrawTriangleStrip(v, 4, 0);
}

/**
 * Fills a rectangle with a diagonal alpha gradient.
 *
 * @param x1 Left edge.
 * @param y1 Top edge.
 * @param x2 Right edge.
 * @param y2 Bottom edge.
 * @param col Packed color, its alpha byte is ignored.
 * @param alphaA Alpha at the first corner.
 * @param alphaB Alpha at the opposite corner.
 */
void guiTriGradient(int x1, int y1, int x2, int y2, unsigned int col, int alphaA, int alphaB)
{
	GuiVtx v[4];
	unsigned int c2;
	unsigned int c1;
	col &= ~0xffU;
	c2 = col | (alphaB & 0xff);
	c1 = col | (alphaA & 0xff);
	v[0].col = c1;
	v[0].x = x1;
	v[0].y = y1;
	v[1].col = c2;
	v[1].x = x2;
	v[1].y = y1;
	v[2].col = c2;
	v[2].x = x1;
	v[2].y = y2;
	v[3].col = 0;
	v[3].x = x2;
	v[3].y = y2;
	dlDrawTriangleStrip(v, 4, 0);
}

#ifdef VERSION_US_1_1
__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.asciz \"CAPS OFF\"\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
);
#endif
/**
 * Prints text lines with control codes for color and centering.
 *
 * @param text Text with control codes.
 * @param unused Unused.
 * @param y Top edge in pixels.
 * @param font Font index.
 * @param col1 First packed color.
 * @param col2 Second packed color.
 */
void guiDrawFormattedText(unsigned char *text, int unused, int y, int font, unsigned int col1, unsigned int col2)
{
	int old = textSelect(font);
	unsigned int i = 0;
	do {
		unsigned char *s = text + i;
		unsigned int c1 = col1;
		unsigned int c2 = col2;
		unsigned char *nl = (unsigned char *)strchr((char *)s, '\n');
		if (nl) {
			*nl = 0;
		}
		if (*s == '~') {
			c1 = 0x40787880;
			c2 = 0x5080;
			i++;
		} else if (*s == '`') {
			y += ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) / 2;
			i++;
		}
		s = text + i;
		if (*s) {
			textOutline(window.cx - textWidth((char *)s) / 2, y, (char *)s, c1, c2);
		}
		i += strlen((char *)s) + 1;
		y += (fontflags & 1) ? (curfont->h >> 1) : curfont->h;
		if (nl) {
			*nl = '\n';
		}
	} while (i < strlen((char *)text));
	textSelect(old);
}

/**
 * Draws a one pixel frame with an optional fill.
 *
 * @param x1 Left edge.
 * @param y1 Top edge.
 * @param x2 Right edge.
 * @param y2 Bottom edge.
 * @param col Packed color of the frame.
 * @param fillcol Packed fill color, or 0 for none.
 */
void guiDrawBox(int x1, int y1, int x2, int y2, unsigned int col, unsigned int fillcol)
{
	if (fillcol) {
		dlFillRectangle(x1, y1, x2, y2, fillcol);
	}
	dlFillRectangle(x1, y1, x1 + 1, y2, col);
	dlFillRectangle(x2 - 1, y1, x2, y2, col);
	dlFillRectangle(x1 + 1, y1, x2 - 1, y1, col);
	dlFillRectangle(x1 + 1, y2, x2 - 1, y2, col);
}

/**
 * Draws the loading indicator.
 */
void guiLoadingGfx(void)
{
#ifdef VERSION_US_1_1
	int oldblend = dlSetBlend(2);
#else
	int oldblend = dlSetBlend(1);
#endif
	int olddither = dlSetDitherMatrix(2);
	int oldzb = dlSetZB(0);
#ifdef VERSION_US_1_1
	const char *msg = gui_loading_str;
#else
	const char *msg = languages[cur_language][364];
#endif
	int oldfont = textSelect(4);
	int w, h;
	int x, y;
	textSize(&w, &h, msg);
	x = (640 - w) / 2;
#ifdef VERSION_EU
	y = (256 - h) / 2;
	dlFillRectangle(0, 0, 639, 255, 0x2850);
#else
	y = (224 - h) / 2;
	dlFillRectangle(0, 0, 639, 223, 0x2850);
#endif
	textOutline(x, y, msg, 0x40787880, 0x5080);
	textSelect(oldfont);
	dlSetDitherMatrix(olddither);
	dlSetBlend(oldblend);
	dlSetZB(oldzb);
}

__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection");
