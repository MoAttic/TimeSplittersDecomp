#include "../../include/zoombox.h" /* TimeSplitters (USA) v2.00, front/zoombox.c. */











#include "../../include/zoombox_layout.h"
void dlTextureRectangle(int x0, int y0, int x1, int y1, int texU0, int texV0, int texU1, int texV1, int col);
void dlSelectTextureKick(int tex);
void dlFillRectangle(int x0, int y0, int x1, int y1);
ZoomboxTexName *preloadGetTexName(char *name);
void preloadAddTexName(char *name, int flags);


char texturefile[] = "host0:textures/misc/mm_edge.qpm";
ZoomboxState zoomboxes[4] = {{{0}}};
static int texturenum;

/**
 * Makes the frame art of the zoom boxes part of the level preload.
 *
 * @behavior Queues the texture `mm_edge.qpm` with the preload system.
 */
void zoomboxPreload(void)
{
	preloadAddTexName(texturefile, 0);
}

/**
 * Binds the zoom box frame to the texture slot it was loaded into.
 *
 * @behavior Looks up the preloaded frame texture by name and stores its slot for `zoomboxDraw`.
 * @hazard The lookup result is not checked. `zoomboxPreload` and the preload pass MUST have run
 *     first.
 */
void zoomboxReset(void)
{
	texturenum = preloadGetTexName(texturefile)->loaded.texture;
}

/**
 * Draws the rounded window frame used behind menus and message boxes.
 *
 * @behavior Grows the rectangle by 8 pixels left and right and 4 pixels top and bottom. It fills
 *     the original rectangle when `fill` is non zero, then queues eight textured corner and edge
 *     pieces in `col`.
 * @param x0 Left edge of the content area in screen pixels.
 * @param y0 Top edge of the content area in screen pixels.
 * @param x1 Right edge of the content area in screen pixels.
 * @param y1 Bottom edge of the content area in screen pixels.
 * @param fill RGBA color of the interior, red in the top byte, or 0 to leave it unfilled.
 * @param col RGBA color that modulates the frame texture.
 * @note The frame extends outside the given rectangle, so callers SHOULD leave that margin free.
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
 * Begins the grow-from-center animation of a zoom box.
 *
 * @behavior Stores the target rectangle and fill color in the box and arms a 10 step timer. The
 *     drawn position and size are not updated until `zoomboxTick` runs.
 * @param idx Zoom box slot, 0 to 3.
 * @param rect Target rectangle in screen pixels. It is copied, so the caller keeps ownership.
 * @param fill RGBA fill color passed to `zoomboxDraw`, or 0 for none.
 * @note The caller SHOULD call `zoomboxTick` before the first `zoomboxGfx`.
 */
void zoomboxInit(int idx, Rect *rect, int fill)
{
	ZoomboxState *z = &zoomboxes[idx];
	z->rect = *rect;
	z->timer = 10;
	z->fill = fill;
}

/**
 * Shows a zoom box at full size without any animation.
 *
 * @behavior Stores the rectangle and fill color, sets the drawn position and the inclusive width
 *     and height, and clears the timer.
 * @param idx Zoom box slot, 0 to 3.
 * @param rect Rectangle in screen pixels, with inclusive right and bottom edges. It is copied.
 * @param fill RGBA fill color passed to `zoomboxDraw`, or 0 for none.
 */
void zoomboxSet(int idx, Rect *rect, int fill)
{
	ZoomboxState *z = &zoomboxes[idx];
	z->rect = *rect;
	z->x = rect->x0;
	z->y = rect->y0;
	z->w = rect->x1 - rect->x0 + 1;
	z->h = rect->y1 - rect->y0 + 1;
	z->fill = fill;
	z->timer = 0;
}

/**
 * Advances a zoom box one frame toward its target rectangle.
 *
 * @behavior Centers the box on the target rectangle and scales it by 10 percent steps while the
 *     timer runs, from one tenth of the target size up to the full size, then counts the timer
 *     down.
 * @param idx Zoom box slot, 0 to 3. The box MUST have been set up by `zoomboxInit` or
 *     `zoomboxSet`.
 * @note The width and height computed here are one pixel smaller than the ones `zoomboxSet`
 *     stores, so a box set at once shrinks by a pixel if it is later ticked.
 */
void zoomboxTick(int idx)
{
	ZoomboxState *z = &zoomboxes[idx];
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
 * Draws a zoom box as its animation currently stands.
 *
 * @behavior Calls `zoomboxDraw` with the current position, size and fill color of the slot and an
 *     untinted frame color.
 * @param n Zoom box slot, 0 to 3.
 */
void zoomboxGfx(int n)
{
	ZoomboxState *z = &zoomboxes[n];

	zoomboxDraw(z->x, z->y, z->x + z->w - 1, z->y + z->h - 1, z->fill, 0x7f7f7f7f);
}
