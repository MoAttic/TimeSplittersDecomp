#ifndef MENU_LAYOUT_H
#define MENU_LAYOUT_H

#include "credits_layout.h"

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
	/** Offset before layout, then the computed position inside the menu. */
	unsigned short x;
	/**
	 * Item the horizontal position is measured from, or null; it SHOULD be earlier in the array so that it is already
	 * placed.
	 */
	struct MenuMenuItem *xref;
	/** Vertical alignment mode 0 to 9, relative to yref; cleared to 0 after layout. */
	unsigned char yalign;
	/** Offset before layout, then the computed position inside the menu. */
	unsigned short y;
	/** Item the vertical position is measured from, or null. */
	struct MenuMenuItem *yref;
	/**
	 * 1 can take focus, 2 highlighted while the item in func has focus, 4 call func when chosen, 0x40 open func as a
	 * submenu, 0x80 close the menu.
	 */
	unsigned char flags;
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
	/** Focused item; chosen by focusnext when null at opening. */
	MenuMenuItem *focus;
	void *pad;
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

/** The global screen window record, whose active rectangle places menus. */
typedef Window MenuWindow;

#endif
