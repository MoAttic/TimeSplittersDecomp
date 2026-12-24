#ifndef MENU_LAYOUT_H
#define MENU_LAYOUT_H

/**
 * One row of an in-game or debug menu: its label, screen placement and action.
 * @behavior The items are static data stored directly after their Menu header. menuStart lays each one out once,
 * replacing the relative offsets with positions; menuTick runs the action of the focused item.
 * @hazard xref or yref MUST be set when the alignment mode uses the end of the reference range, since the reference
 * size is otherwise uninitialised.
 */
typedef struct MenuMenuItem {
	/**
	 * Label: a string, a function below textDataSplit that returns one, or outside US 1.1 a language string index under
	 * 1246.
	 */
	void *text;
	/** Horizontal alignment mode 0 to 9, relative to xref; cleared to 0 after layout. */
	unsigned char xalign;
	/** Not accessed; alignment padding. */
	unsigned char pad05;
	/** Offset before layout, then the computed position inside the menu. */
	unsigned short x;
	/**
	 * Item the horizontal position is measured from, or null; it SHOULD be earlier in the array so that it is already
	 * placed.
	 */
	struct MenuMenuItem *xref;
	/** Vertical alignment mode 0 to 9, relative to yref; cleared to 0 after layout. */
	unsigned char yalign;
	/** Not accessed; alignment padding. */
	unsigned char pad0d;
	/** Offset before layout, then the computed position inside the menu. */
	unsigned short y;
	/** Item the vertical position is measured from, or null. */
	struct MenuMenuItem *yref;
	/**
	 * 1 can take focus, 2 highlighted while the item in func has focus, 4 call func when chosen, 0x40 open func as a
	 * submenu, 0x80 close the menu.
	 */
	unsigned char flags;
	/** Not accessed; alignment padding. */
	unsigned char pad15[3];
	/** Action function, submenu pointer or linked item, as flags select. */
	void *func;
	/** Not accessed by the menu code. */
	void *arg;
} MenuMenuItem;

/**
 * Header of a menu page; its items follow it directly in memory.
 * @behavior Static data passed to menuStart, which pushes a pointer on a ten-entry stack without copying. The focus is
 * kept in the menu between openings.
 * @hazard menuStart does not check the stack depth, so at most ten menus MAY be open at once.
 */
typedef struct Menu {
	/** Title text drawn above the items. */
	char *title;
	/** Number of items following the header. */
	unsigned char numitems;
	/** Not accessed; alignment padding. */
	unsigned char pad05[3];
	/** Focused item; chosen by focusnext when null at opening. */
	MenuMenuItem *focus;
	/** Not accessed by the menu code. */
	void *unk0c;
} Menu;

/**
 * View of the current player with the controller number and aiming crosshair.
 * @behavior Reached through currentplayer by the menu code; read only there.
 */
typedef struct {
	/** Controller that drives the menu. */
	int joynum;
	/** Not accessed through this type. */
	int pad[199];
	/** Non-zero makes menuGfx draw the crosshair. */
	int crosshair;
	/** Not accessed through this type. */
	int pad204[2];
	/** Horizontal crosshair position from the window centre, scaled by 80 percent of the half width. */
	float crosshair_x;
	/** Vertical crosshair position from the window centre, scaled by 80 percent of the half height. */
	float crosshair_y;
} MenuPlayer;

/**
 * View of the screen window record used to place menus.
 * @behavior The window module owns the single global; the menu code only reads it.
 * @note The member names do not follow the window module: y is its right edge, yoff its top edge, xoff its half width
 * and w2 its half height.
 */
typedef struct {
	/** Left edge of the window. */
	int x;
	/** Not accessed by the menu code; the window right edge. */
	int y;
	/** Not accessed; horizontal centre. */
	int pad08;
	/** Window width. */
	int w;
	/** Half width, used to centre the crosshair. */
	int xoff;
	/** Top edge, added to item and box positions. */
	int yoff;
	/** Not accessed; bottom edge and vertical centre. */
	int pad18[2];
	/** Window height. */
	int h;
	/** Half height, used to centre the crosshair. */
	int w2;
} MenuWindow;

#endif
