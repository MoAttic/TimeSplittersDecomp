#ifndef TEXTBOX_LAYOUT_H
#define TEXTBOX_LAYOUT_H

/**
 * View of the current front end state exposing its input flags to the on-screen keyboard.
 * @behavior The front pointer is declared with this type for textbox.c; stringeditTick only reads it.
 */
struct TextboxFrontState {
    /** Index, page and box pointers of FrontDef, not accessed. */
    int pad[3];
    /** FrontDef flags; bits 2 to 5 are the up, down, left and right repeat pulses that move the key cursor. */
    int flags;
};

/**
 * View of the current font giving its height for text layout.
 * @behavior Reached through curfont and only read.
 */
struct EditFont {
    /**
     * pad: Font header words not accessed; height declared after them is the line height in pixels. height: Line height
     * in pixels, halved when bit 0 of fontflags is set.
     */
    int pad[3], height;
};

extern struct TextboxFrontState *front;
extern struct EditFont *curfont;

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
