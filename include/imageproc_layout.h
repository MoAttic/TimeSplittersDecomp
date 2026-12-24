#ifndef IMAGEPROC_LAYOUT_H
#define IMAGEPROC_LAYOUT_H

#include "dmatag.h"

/**
 * The active screen window as the full screen effects read it: pixel bounds, width and half sizes.
 * @behavior The type imageproc.h gives the global window, which window.c defines and fills (windowRestart, windowSet).
 * Screen effects only read it. Several member names do not match what window.c stores in them.
 * @bug ipFishEye centres its vertical warp on cy (half the height) and ignores y1, so the effect is misplaced in a
 * window whose top edge is not 0.
 */
typedef struct {
	/** Left edge in pixels. */
	int x1;
	/** Right edge in pixels, inclusive. */
	int x2;
	/** Horizontal centre of the window as stored by window.c, not a buffer pitch; not read through this type. */
	int pitch;
	/** Width in pixels; not read through this type. */
	int unk0c;
	/** Half of the width. */
	int cx;
	/** Top edge in pixels. */
	int y1;
	/** Bottom edge in pixels, inclusive. */
	int y2;
	/** Vertical centre of the window; not read through this type. */
	int unk1c;
	/** Height in pixels, despite the name. */
	int w;
	/** Half of the height. */
	int cy;
} ImageRect;

#endif
