#ifndef ZOOMBOX_LAYOUT_H
#define ZOOMBOX_LAYOUT_H

/**
 * A screen rectangle given by its two corners.
 * @behavior Passed to zoomboxInit and zoomboxSet, which copy it into the box state.
 */
typedef struct {
	/** x0: Left edge. y0: Top edge. x1: Right edge, inclusive. y1: Bottom edge, inclusive. */
	int x0, y0, x1, y1;
} Rect;

/**
 * One animated menu frame that grows from its centre to a target rectangle.
 * @behavior Four instances in zoomboxes. zoomboxInit starts the growth, zoomboxTick advances it, zoomboxSet places it
 * at once and zoomboxGfx draws it.
 */
typedef struct {
	/** Target rectangle. */
	Rect rect;
	/** Non-zero draws the interior. */
	int fill;
	/** x: Current left edge. y: Current top edge. w: Current width. h: Current height. */
	int x, y, w, h;
	/** Animation steps left, from 10 down to 0. */
	int timer;
} ZoomboxState;

/**
 * View of a preloaded texture entry giving its texture number.
 * @behavior preloadGetTexName returns the entry and zoomboxReset reads tex once.
 */
typedef struct {
	/** Entry fields before the texture number. */
	int pad0[5];
	/** Texture number passed to dlSelectTextureKick. */
	int tex;
} ZoomboxTexName;

#endif
