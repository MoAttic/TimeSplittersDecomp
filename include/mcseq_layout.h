#ifndef MCSEQ_LAYOUT_H
#define MCSEQ_LAYOUT_H

/**
 * A menu item handled as eight words, so that the memory card screens can copy a template and set its label.
 * @behavior mcseq_pageTick copies mi_msg or mi_card into mi_msgs, edits the copy and passes it to stdMenuitemmake.
 */
typedef struct {
	/**
	 * Word 0 is the label (string index or address); halfword 4 is the item id and halfword 5 its flags; the other words
	 * come from the template.
	 */
	int labels[8];
} MenuItem;

/**
 * View of the global window used by the memory card screens to size their clip area and boxes.
 * @behavior Overlays window and only reads it.
 */
typedef struct {
	/** x0: Left edge. x1: Right edge. w: Width. */
	int x0, x1, xc, w, hw;
	/** y0: Top edge. y1: Bottom edge. h: Height. */
	int y0, y1, yc, h, hh;
} McseqWindow;

/**
 * View of the current front end state used to push and pop the memory card page.
 * @behavior Overlays front. Only numpages is used: it is the slot for frontPageSet and is decremented when the window
 * closes.
 * @note The names nextpage_idx and nextpage are exchanged with respect to the offsets of FrontDef.
 */
typedef struct {
	/** Player number. */
	int index;
	/** Page slots. */
	void *pages;
	/** Box pool. */
	void *boxes;
	/** Front end flags. */
	unsigned int flags;
	/** Direction hold counter. */
	int repeat_timer;
	/** Number of open pages. */
	int numpages;
	/** Word at the offset of FrontDef nextpage; not accessed. */
	int nextpage_idx;
	/** Word at the offset of FrontDef nextpage_idx; not accessed. */
	void *nextpage;
} McseqFrontDef;

/**
 * Page definition of the memory card screen, laid over the front end's PageDef.
 * @behavior The single instance mcseq_page is pushed by mcseqLoad and mcseqSave.
 * @note The member draw sits where PageDef has init, so it runs before the page boxes are drawn.
 */
typedef struct {
	/** Page tick, mcseq_pageTick. */
	void (*tick)(void *);
	/** Draw callback, mcseq_pageDraw. */
	void (*draw)(void *);
	/** Word at the offset of PageDef firstbox; 0. */
	int param;
	/** Word at the offset of PageDef draw; 0. */
	int unk0c;
} McseqPageDef;

/**
 * View of an animated zoom box as used to lay out the memory card dialog.
 * @behavior Entry 0 of zoomboxes, the same memory as ZoomboxState. mcseqWindowSet places it and mcseq_pageTick enlarges
 * it for long lists or messages.
 */
typedef struct {
	/** Target rectangle; not accessed through this type. */
	int rect[4];
	/** Fill colour; not accessed through this type. */
	int fill;
	/** x: Current left edge. y: Current top edge. w: Current width. h: Current height. */
	int x, y, w, h;
	/** Animation steps left; not accessed through this type. */
	int timer;
} McZoomBox;

#endif
