#include "../../include/zoombox.h" /* TimeSplitters (USA) v2.00, front/zoombox.c. */
typedef struct {
	int x0, y0, x1, y1;
} Rect;

typedef struct {
	Rect rect;
	int fill;
	int x, y, w, h;
	int timer;
} ZoomBox;

#include "../../include/zoombox_layout.h"

extern void preloadAddTexName(char *name, int flags);
extern ZoomboxTexName *preloadGetTexName(char *name);
extern void dlFillRectangle(int x0, int y0, int x1, int y1);
extern void dlSelectTextureKick(int tex);
extern void dlTextureRectangle(int x0, int y0, int x1, int y1, int texU0, int texV0, int texU1, int texV1, int col);

char texturefile[] = "host0:textures/misc/mm_edge.qpm";
ZoomBox zoomboxes[4] = {{{0}}};
static int texturenum;

/**
 * Queues the zoom box texture.
 */
void zoomboxPreload(void)
{
	preloadAddTexName(texturefile, 0);
}

/**
 * Looks up the loaded zoom box texture.
 */
void zoomboxReset(void)
{
	texturenum = preloadGetTexName(texturefile)->tex;
}

/**
 * Draws the frame of a zoom box.
 *
 * @param x0 Left edge.
 * @param y0 Top edge.
 * @param x1 Right edge.
 * @param y1 Bottom edge.
 * @param fill Packed fill color.
 * @param col Packed frame color.
 * @note The frame is drawn 8 pixels wider and 4 pixels taller on each side.
 */
void zoomboxDraw(int x0, int y0, int x1, int y1, int fill, int col)
{
	x0 -= 8;
	y0 -= 4;
	x1 += 8;
	y1 += 4;
	if (fill) {
		dlFillRectangle(x0 + 8, y0 + 4, x1 - 8, y1 - 4);
	}
	dlSelectTextureKick(texturenum);
	dlTextureRectangle(x0, y0, x0 + 8, y0 + 4, 0, 0, 128, 128, col);
	dlTextureRectangle(x1 - 8, y0, x1, y0 + 4, 256, 0, 384, 128, col);
	dlTextureRectangle(x0, y1 - 4, x0 + 8, y1, 0, 256, 128, 384, col);
	dlTextureRectangle(x1 - 8, y1 - 4, x1, y1, 256, 256, 384, 384, col);
	dlTextureRectangle(x0 + 8, y0, x1 - 8, y0 + 4, 128, 0, 256, 128, col);
	dlTextureRectangle(x0 + 8, y1 - 4, x1 - 8, y1, 128, 256, 256, 384, col);
	dlTextureRectangle(x0, y0 + 4, x0 + 8, y1 - 4, 0, 128, 128, 256, col);
	dlTextureRectangle(x1 - 8, y0 + 4, x1, y1 - 4, 256, 128, 384, 256, col);
}

/**
 * Starts a zoom box animation toward a rectangle.
 *
 * @param idx Zoom box index.
 * @param rect Target rectangle.
 * @param fill Packed fill color.
 */
void zoomboxInit(int idx, Rect *rect, int fill)
{
	ZoomBox *z = &zoomboxes[idx];
	z->rect = *rect;
	z->timer = 10;
	z->fill = fill;
}

/**
 * Places a zoom box at its final rectangle at once.
 *
 * @param idx Zoom box index.
 * @param rect Target rectangle.
 * @param fill Packed fill color.
 */
void zoomboxSet(int idx, Rect *rect, int fill)
{
	ZoomBox *z = &zoomboxes[idx];
	z->rect = *rect;
	z->x = rect->x0;
	z->y = rect->y0;
	z->w = rect->x1 - rect->x0 + 1;
	z->h = rect->y1 - rect->y0 + 1;
	z->fill = fill;
	z->timer = 0;
}

/**
 * Advances the zoom animation of a box.
 *
 * @param idx Zoom box index.
 */
void zoomboxTick(int idx)
{
	ZoomBox *z = &zoomboxes[idx];
	int w = z->rect.x1 - z->rect.x0;
	int h = z->rect.y1 - z->rect.y0;
	int cx = z->rect.x0 + w / 2;
	int cy = z->rect.y0 + h / 2;
	if (z->timer) {
		w = (w * (11 - z->timer)) / 10;
		h = (h * (11 - z->timer)) / 10;
	}
	z->x = cx - w / 2;
	z->y = cy - h / 2;
	z->w = w;
	z->h = h;
	if (z->timer) {
		z->timer--;
	}
}

/**
 * Draws a zoom box at its current size.
 *
 * @param n Zoom box index.
 */
void zoomboxGfx(int n)
{
	ZoomBox *z = &zoomboxes[n];

	zoomboxDraw(z->x, z->y, z->x + z->w - 1, z->y + z->h - 1, z->fill, 0x7f7f7f7f);
}
