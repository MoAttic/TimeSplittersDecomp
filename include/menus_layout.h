#ifndef MENUS_LAYOUT_H
#define MENUS_LAYOUT_H

/**
 * One entry of a standard front end menu: caption, position, behaviour flags, attached data and focus neighbours.
 * @behavior Items form the arrays inside MenusMenu and MenuList tables, which the code never allocates. stdMenuitemmake
 * turns an item into a MenusBox that points back to it; menus.c changes only the selected flag.
 * @hazard stdMenutick does not check the item found for a dir id; every nonzero id in dir MUST name an item of the same
 * menu.
 */
typedef struct MenusMenuItem {
	/**
	 * The first two halves form one word holding the caption (a string pointer, or outside US 1.1 a language string number
	 * below 1246; 0 for none); rect[2] is the x offset and rect[3] the y position or step.
	 */
	unsigned short rect[4];
	/**
	 * Identifier used for focus and lookup; 0x8000 is the back item, drawn with a pad glyph and used by the cancel button.
	 */
	unsigned short id;
	/**
	 * Bits: 1 opens the page in data, 2 data is a MenuList, 4 data is a MenuVariable, 8 slider, 0x10 centred, 0x20 y is a
	 * step from the previous item, 0x40 disabled, 0x80 selected, 0x100 big font, 0x200 not drawn.
	 */
	unsigned short flags;
	/** Page definition, MenuList or MenuVariable according to flags; not owned. */
	void *data;
	/** Ids that receive the focus on up, down, left and right; 0 keeps the direction free. */
	unsigned short dir[4];
	/** Not read or written by menus.c; keeps the item at 32 bytes. */
	int extra[2];
} MenusMenuItem;

/**
 * Scrolling sub-list of a menu: a fixed header followed by its items.
 * @behavior Referenced by a menu item with flag 2 and expanded into boxes by stdMenulistmake. The table is not
 * allocated by the code; scrolling and selection state are written back into its header.
 * @hazard stdMenutick stores numitems minus the visible row count into an unsigned byte at the last item; a list SHOULD
 * have at least as many items as visible rows.
 */
typedef struct {
	/** Number of entries in items. */
	unsigned short numitems;
	/**
	 * [0] visible rows, [1] x origin, [2] y origin, [3] bit 0 makes confirm select an item, [4] id of the selected item,
	 * [5] and [6] the first visible row as one byte per player.
	 */
	unsigned short params[7];
	/** The list entries; declared with one element, actually numitems long. */
	MenusMenuItem items[1];
} MenuList;

/**
 * Header of a static menu: item count and screen origin. The items follow it directly in memory.
 * @behavior stdMenumake and menutick read it as the head of a MenusMenu, whose first origin word packs x and y. Page
 * ticks of the front end and of the pause menus change the origin or the count.
 */
typedef struct {
	/** Number of items behind the header. */
	int count;
	/** x: Horizontal origin in pixels. y: Vertical origin in pixels. */
	unsigned short x, y;
	/** The other two origin words of MenusMenu. The static menus leave them zero and no code reads them. */
	int pad[2];
} MenuHeader;

/**
 * Top level table of a standard menu: item count, origin and items.
 * @behavior Input of stdMenumake, stdMenutick and the item search functions. The tables are not allocated by the code,
 * and no C source in src/ calls stdMenumake or stdMenutick.
 */
typedef struct {
	/** Number of entries in items; a list item counts as one. */
	int numitems;
	/**
	 * The first word packs the origin as two shorts, x in the low half and y in the high half; the other two words are not
	 * read.
	 */
	int origin[3];
	/** The menu entries; declared with one element, actually numitems long. */
	MenusMenuItem items[1];
} MenusMenu;

/**
 * The start of a textFont record, down to the line height that menu layout needs.
 * @behavior The type of the global curfont in menus.c, which the text module points at one of its textFont entries;
 * menu layout advances rows by h.
 */
typedef struct {
	/** textFont::entries, the glyph table; not read through this type. */
	void *entries;
	/** textFont::extra, the per character kerning records; not read through this type. */
	void *extra;
	/** textFont::grid, the kerning table; not read through this type. */
	void *grid;
	/** Line height in pixels (textFont::height); halved when fontflags bit 0 is set. */
	int h;
} MenusMenuFont;

/**
 * The global screen window as menu code names it: the Window record with xshift and yshift for xwide and ywide.
 * @behavior The type menus.h gives the global window, which window.c defines and fills. Menu code only reads it.
 */
typedef struct {
	/**
	 * x0: Left edge in pixels; added to box x when drawing. x1: Right edge; not used by menus. xc: Horizontal centre; not
	 * used by menus. w: Width in pixels; sizes sliders, centres items and picks the value column. hw: Half width; not used
	 * by menus.
	 */
	int x0, x1, xc, w, hw;
	/**
	 * y0: Top edge in pixels; added to box y when drawing. y1: Bottom edge; not used by menus. yc: Vertical centre; not
	 * used by menus. h: Height in pixels; sizes sliders. hh: Half height; not used by menus.
	 */
	int y0, y1, yc, h, hh;
	/** Full screen left, right, centre, width and half width; not used by menus. */
	int sx0, sx1, sxc, sw, shw;
	/** Full screen top, bottom, centre, height and half height; not used by menus. */
	int sy0, sy1, syc, sh, shh;
	/** Active width and height as fractions of the full screen; not used by menus. */
	float xscale, yscale;
	/** Right shift applied to menu x coordinates: 1 with two or more local players, else 0. */
	int xshift;
	/** Right shift applied to menu y coordinates, set like xshift. */
	int yshift;
} MenusWindow;

/**
 * Laid out rectangle of one front end element with its focus id and draw callback.
 * @behavior makebox clears and fills a box in storage supplied by the caller (the front end's box pool, rebuilt as
 * pages tick). The front end uses the same records through its own Box type. Pointers inside are not owned.
 */
typedef struct {
	/**
	 * x: Left edge relative to the window. y: Top edge relative to the window. w: Width in pixels. h: Height in pixels.
	 */
	short x, y, w, h;
	/** Identifier matched against MenusPage::curbox. */
	unsigned short id;
	/** Box option bits; bit 0 keeps the pointer from focusing the box. */
	unsigned short flags;
	/** Draw function, called with the box. */
	void (*gfx)(void *);
	/** For a menu box, the address of its MenusMenuItem. */
	int item;
	/** For a menu box, the address of the caption string, or 0. */
	int text;
} MenusBox;

/**
 * One open page on a player's front end stack as the standard menu code sees it.
 * @behavior A view of the front end's Page record, owned by the front end; stdMenutick moves curbox and
 * menuitemHighlight reads it.
 */
typedef struct {
	/** Page definition; not read by menus.c. */
	void *def;
	/** Id of the focused box; 0 makes stdMenutick do nothing. */
	unsigned short curbox;
	/** Not read or written by menus.c. */
	short selected;
	/** Boxes built for this page. */
	MenusBox *boxes;
	/** Number of entries in boxes. */
	int numboxes;
} MenusPage;

/**
 * Per player front end state as the standard menu code sees it: player index and input flags.
 * @behavior The type of the global front in menus.c, which frontSet points at one of four front end records. menus.c
 * reads it and clears the direction bits after using them.
 */
typedef struct {
	/** Player number; indexes highlightitem and the per player scroll bytes of a list. */
	int index;
	/** Page stack; not used by menus.c. */
	void *pages;
	/** Box pool; not used by menus.c. */
	MenusBox *boxes;
	/**
	 * flags: Bits 0x04 to 0x20 are up, down, left and right step pulses; 0x100 and 0x200 mean left and right are held and
	 * light the value arrows. repeat: Signed hold counter of the direction input; scaled down to the step added to a
	 * variable.
	 */
	int flags, repeat;
} MenusFrontDef;

/**
 * One value to caption pair of a menu variable's choice table.
 * @behavior Elements of MenuVariable::choices; a zero label ends the table. drawMenuitem reads it to size the value
 * column.
 * @note Outside US 1.1, drawMenuitem measures the current value's text for every entry instead of each label.
 */
typedef struct {
	/**
	 * value: Variable value this caption stands for. label: Caption string pointer, or outside US 1.1 a language string
	 * number below 1246; 0 ends the table.
	 */
	int value, label;
} menusMenuChoice;
/**
 * An adjustable integer setting shown by a menu item, with its range, captions, change hook and drawing offsets.
 * @behavior Referenced by items with flag 4. drawMenuitem reads it and stdMenutick changes it through gvSetValue, which
 * clamps or wraps and calls onchange. The front end uses the same records as FrontGameVar; the code does not allocate
 * them.
 */
typedef struct {
	/**
	 * value: Current value. min: Smallest value. max: Largest value. flags: Bit 0 clamps at the limits instead of
	 * wrapping; bit 1 marks a 16.16 fixed point value.
	 */
	int value, min, max, flags;
	/** Caption table ended by a zero label, or null to show the number. */
	menusMenuChoice *choices;
	/** Called by gvSetValue with the variable and the previous value; may be null. */
	void (*onchange)(void *, int);
	/** Extra string passed to the number format, or null. */
	char *suffix;
	/**
	 * right: Screen x of the right edge of the value text; 0 derives it from the box and window. leftOffset: Offset of the
	 * left arrow from the right edge; 0 places it from the caption widths. rightOffset: Offset of the right arrow from the
	 * right edge; 0 means 16 pixels.
	 */
	int right, leftOffset, rightOffset;
} MenuVariable;

#endif
