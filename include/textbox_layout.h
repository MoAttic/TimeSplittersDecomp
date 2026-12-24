#ifndef TEXTBOX_LAYOUT_H
#define TEXTBOX_LAYOUT_H

#include "front_layout.h"
#include "text_layout.h"

extern FrontDef *front;
extern textFont *curfont;

/**
 * View of the global window used to position the on-screen keyboard.
 * @behavior Overlays window and only reads it.
 */
typedef struct {
	/** x0: Left edge. xc: Horizontal centre, used to centre a box started with x 0. */
	int x0, x1, xc, w, hw;
	/** y0: Top edge. yc: Vertical centre, used to centre a box started with y 0. */
	int y0, y1, yc, h, hh;
} textboxWindow2;

#endif
