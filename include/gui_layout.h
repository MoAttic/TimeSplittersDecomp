#ifndef GUI_LAYOUT_H
#define GUI_LAYOUT_H

#include "types.h"

/**
 * GUI-side view of the current text font, used only to reach the line height at byte offset 12.
 * @behavior The curfont global is declared with this type by gui_globals.h, while text.c defines the object it points
 * to as an entry of its fonts table (textFont) and switches it with textSelect. Nothing allocates or frees a record
 * through this type.
 * @note The first three member names do not match the textFont record actually pointed to, which holds pointers to the
 * glyph entries, extra data and grid there.
 */
typedef struct {
	/** First word of the font record (the glyph entry pointer in textFont). Not read through this type. */
	int texture;
	/** Second word of the font record (the extra data pointer in textFont). Not read through this type. */
	int charSet;
	/** Third word of the font record (the grid pointer in textFont). Not read through this type. */
	int w;
	/** Line height in pixels; gui.c halves it when fontflags bit 0 is set. */
	int h;
} Font;

/**
 * View of the current texture buffer that reaches the table of texture sizes.
 * @behavior gui.c casts thistexbuf to this type to look up image width and height. The buffer and its table are owned
 * by the texture system; this view only reads them.
 */
typedef struct {
	/** The buffer's packet memory pointer (TexCache.entries); not read through this type. */
	void *entries;
	/**
	 * Texture information table read as 16 bit values: 20 entries (40 bytes) per texture, with width at index 0 and height
	 * at index 1.
	 */
	unsigned short *texinfos;
} GuiTexBuf;

/**
 * GUI-side view of the current view rectangle that menus and HUD code lay themselves out in.
 * @behavior gui_globals.h declares the window global with this type; gui.c reads only the horizontal centre through it.
 * Other modules view the same object through their own window structs with the same word layout.
 * @note The horizontal centre is named cx here; the other views of the same window call it xc.
 */
typedef struct {
	/** Left edge in screen pixels. Not read through this type. */
	int x0;
	/** Right edge in screen pixels. Not read through this type. */
	int x1;
	/** Horizontal centre in screen pixels; gui.c centres formatted text on it. */
	int cx;
	/** Width in pixels. Not read through this type. */
	int w;
	/** Half the width. Not read through this type. */
	int hw;
	/** Top edge in screen pixels. Not read through this type. */
	int y0;
	/** Bottom edge in screen pixels. Not read through this type. */
	int y1;
	/** Vertical centre in screen pixels. Not read through this type. */
	int yc;
	/** Height in pixels. Not read through this type. */
	int h;
	/** Half the height. Not read through this type. */
	int hh;
} GuiWindow;

#endif
