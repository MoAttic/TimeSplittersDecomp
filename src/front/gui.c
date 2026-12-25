#include "../../include/gui.h"
#include "../../include/gui_globals.h"
#include "../../include/preload.h"
#include "../../include/dl.h"
#include "../../include/libm_math.h"
#include "../../include/boss.h"
#include "../../include/game_libc.h"
/**
 * One vertex of a gradient triangle strip.
 *
 * @behavior The gradient drawers fill four of these and pass them to `dlDrawTriangleStrip`.
 */
typedef struct {
	/** Packed RGBA color, with the alpha in the low byte. */
	unsigned int col;
	/** `x`, `y`: vertex position in screen pixels. */
	int x, y;
} GuiVtxLocal;
#include "../../include/lv.h"
#include "../../include/mm_files.h"
#include "../../include/sprintf.h"
#include "../../include/text.h"










#ifdef VERSION_US_1_1

/* One zero word precedes the loading text in small data. The type stays incomplete at the first
   declaration, which keeps the text out of gp-relative addressing. */
struct GuiLoadingData;
extern const struct GuiLoadingData gui_loading;
struct GuiLoadingData {
	int gap;
	char text[8];
};
const struct GuiLoadingData gui_loading __attribute__((section(".sdata"))) = { 0, "LOADING" };
#endif
unsigned char flashalpha __attribute__((section(".sdata"))) = 0;
unsigned char quickflash __attribute__((section(".sdata"))) = 0;



char buttontex_filenames[5][38] __attribute__((section(".bss")));
char cursortex_filenames[37][38] __attribute__((section(".bss")));
int cursortexnum[38] __attribute__((section(".bss")));

/**
 * Drives the shared pulse that makes selected menu items glow and blink.
 *
 * @behavior From `tickframenum` it sets `flashalpha` to a triangle wave between 64 and 128 with a
 *     period of 128 ticks, and `quickflash` to 128 or 64, switching every 32 ticks.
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


#else
#define guiButtonTextureFormat "host0:textures/misc/mm_button0%d.qpm"
#define guiCursorTextureFormat "host0:textures/misc/mm_cursor%d.qpm"
#endif
/**
 * Makes the button icons and menu images part of the level preload.
 *
 * @behavior Builds the file names of 5 button textures and of the numbered cursor images and
 *     queues them. Images 25 to 36, counted from 1, are queued only on the map maker level 103.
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
 * Binds the queued gui images to their loaded texture slots.
 *
 * @behavior Fills `texnum_text_gfx` entries 0 to 4 with the button texture slots and
 *     `cursortexnum` with the image slots, skipping the map maker only images on other levels.
 * @hazard The lookups are not checked. `guiPreload` and the preload pass MUST have run for the
 *     same level.
 */
void guiRestart(void)
{
	int i;
	for (i = 4; i >= 0; i--) {
		texnum_text_gfx[i] = preloadGetTexName((void *)buttontex_filenames[i])->loaded;
	}
	for (i = 0; i < 37; i++) {
		if (lvlevelnum == 103 || (unsigned int)(i - 24) >= 12) {
			cursortexnum[i] = preloadGetTexName((void *)cursortex_filenames[i])->loaded;
		}
	}
}

/**
 * Gives the level reset path the same texture binding as a restart.
 *
 * @behavior Calls `guiRestart`.
 */
void guiReset(void)
{
	guiRestart();
}

/**
 * Draws a controller button icon next to a prompt.
 *
 * @behavior Selects the button texture and draws it 24 pixels wide and 11 tall, at full brightness
 *     when lit and dim and translucent otherwise.
 * @param x Left edge in screen pixels.
 * @param y Top edge in screen pixels.
 * @param idx Button image index, 0 to 4.
 * @param lit Non zero to draw it lit.
 */
void guiDrawButton(int x, int y, int idx, int lit)
{
	int tex = texnum_text_gfx[idx];
	int w = ((GuiTexBuf *)thistexbuf)->texinfos[tex * 20];
	int h = ((GuiTexBuf *)thistexbuf)->texinfos[tex * 20 + 1];
	dlSelectTextureKick(tex);
	dlTextureRectangle(x, y, x + 24, y + 11, 0, 0, w << 4, h << 4, lit ? 0x7f7f7f7f : 0x5f5f5f3f);
}

/**
 * Reports how wide a gui image is, for layout.
 *
 * @behavior Reads the width from the current texture buffer. It has no side effects.
 * @param idx Image index, 0 to 36. Indices 24 to 35 are loaded only on level 103.
 * @return Texture width in pixels.
 */
int guiGetImageWidth(int idx)
{
	return ((GuiTexBuf *)thistexbuf)->texinfos[cursortexnum[idx] * 20];
}

/**
 * Reports how tall a gui image is, for layout.
 *
 * @behavior Reads the height from the current texture buffer. It has no side effects.
 * @param idx Image index, 0 to 36. Indices 24 to 35 are loaded only on level 103.
 * @return Texture height in pixels. `guiDrawImage` draws it at half this height.
 */
int guiGetImageHeight(int idx)
{
	return ((GuiTexBuf *)thistexbuf)->texinfos[cursortexnum[idx] * 20 + 1];
}

/**
 * Draws one of the menu images, such as an arrow, marker or cursor.
 *
 * @behavior Selects the image texture and queues it at the texture width and half the texture
 *     height.
 * @param idx Image index, 0 to 36, loaded on the current level.
 * @param x Left edge in screen pixels.
 * @param y Top edge in screen pixels.
 * @param col Packed color that modulates the texture.
 * @hazard Some callers declare this with `col` ahead of `x` and `y`. It works only because floats
 *     and integers travel in separate registers.
 */
void guiDrawImage(int idx, float x, float y, unsigned int col)
{
	int tex = cursortexnum[idx];
	int w = ((GuiTexBuf *)thistexbuf)->texinfos[tex * 20];
	int h = ((GuiTexBuf *)thistexbuf)->texinfos[tex * 20 + 1];
	dlSelectTextureKick(tex);
	dlTextureRectangleFloat(x, y, x + (float)w, y + (float)h * 0.5f, 0, 0, (w - 1) << 4, (h - 1) << 4, col);
}

/**
 * Turns a hue, saturation and value triple into a color that the drawing calls accept.
 *
 * @behavior Wraps hues of 360 or more into range and converts to RGB with each channel scaled to 0
 *     to 127. It has no side effects.
 * @param h Hue in degrees. It SHOULD NOT be negative.
 * @param s Saturation, 0.0 to 1.0.
 * @param v Value, 0.0 to 1.0.
 * @return RGBA with red in the top byte and alpha 0x80, or 0 when a negative hue falls outside the
 *     six sectors.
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
 * Draws a highlight bar that fades from side to side.
 *
 * @behavior Queues a four vertex triangle strip in one color, with the alpha interpolated from the
 *     left edge to the right edge.
 * @param x1 Left edge in screen pixels.
 * @param y1 Top edge in screen pixels.
 * @param x2 Right edge in screen pixels.
 * @param y2 Bottom edge in screen pixels.
 * @param col RGBA color. Its alpha byte is replaced.
 * @param alphaA Alpha at the `x1` edge, 0 to 255 with 128 opaque.
 * @param alphaB Alpha at the `x2` edge, 0 to 255 with 128 opaque.
 */
void guiHGradient(int x1, int y1, int x2, int y2, unsigned int col, int alphaA, int alphaB)
{
	GuiVtxLocal v[4];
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
 * Draws a panel that fades from top to bottom.
 *
 * @behavior Queues a four vertex triangle strip in one color, with the alpha interpolated from the
 *     top edge to the bottom edge.
 * @param x1 Left edge in screen pixels.
 * @param y1 Top edge in screen pixels.
 * @param x2 Right edge in screen pixels.
 * @param y2 Bottom edge in screen pixels.
 * @param col RGBA color. Its alpha byte is replaced.
 * @param alphaA Alpha at the `y1` edge, 0 to 255 with 128 opaque.
 * @param alphaB Alpha at the `y2` edge, 0 to 255 with 128 opaque.
 */
void guiVGradient(int x1, int y1, int x2, int y2, unsigned int col, int alphaA, int alphaB)
{
	GuiVtxLocal v[4];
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
 * Draws a wedge shaped glow that fades out from one corner.
 *
 * @behavior Queues a four vertex triangle strip. Corner (`x1`, `y1`) takes `alphaA`, the two
 *     adjacent corners take `alphaB`, and the opposite corner is transparent black.
 * @param x1 X of the bright corner. It MAY be greater than `x2` to mirror the shape.
 * @param y1 Y of the bright corner. It MAY be greater than `y2` to mirror the shape.
 * @param x2 X of the far corner.
 * @param y2 Y of the far corner.
 * @param col RGBA color. Its alpha byte is replaced.
 * @param alphaA Alpha at the bright corner, 0 to 255 with 128 opaque.
 * @param alphaB Alpha at the two adjacent corners, 0 to 255 with 128 opaque.
 */
void guiTriGradient(int x1, int y1, int x2, int y2, unsigned int col, int alphaA, int alphaB)
{
	GuiVtxLocal v[4];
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
/* US 1.1 keeps this label in rodata although no code reads it. */
static const char gui_caps_off[] __attribute__((section(".rodata"))) = "CAPS OFF";
#endif
/**
 * Lays out a multi line message centered on the window.
 *
 * @behavior Selects `font`, prints each newline separated line outlined and centered on
 *     `window.cx`, then restores the old font. A leading `~` switches that line to a fixed teal
 *     style. A leading backquote adds half a line of space above it.
 * @param text Message text. It MUST be writable, because each newline is overwritten while its
 *     line prints and then restored.
 * @param unused Not read.
 * @param y Top of the first line in screen pixels.
 * @param font Font index for `textSelect`.
 * @param col1 RGBA fill color of normal lines.
 * @param col2 RGBA outline color of normal lines.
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
 * Draws a thin frame, optionally over a solid background.
 *
 * @behavior Fills the rectangle when `fillcol` is non zero, then queues the four sides in `col`.
 *     The left and right sides are 2 pixels wide and the top and bottom are 1 pixel tall.
 * @param x1 Left edge in screen pixels.
 * @param y1 Top edge in screen pixels.
 * @param x2 Right edge, inclusive.
 * @param y2 Bottom edge, inclusive.
 * @param col RGBA color of the frame.
 * @param fillcol RGBA color of the background, or 0 for none.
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
 * Dims the screen and announces that loading is under way.
 *
 * @behavior Covers the whole screen with a translucent rectangle and prints the loading word in
 *     its center, fixed on US 1.1 and localized text 364 elsewhere. The blend, dither, depth and
 *     font settings are restored afterwards.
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
	const char *msg = gui_loading.text;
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
