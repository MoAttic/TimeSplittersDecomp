#ifndef DEBUGMENU_LAYOUT_H
#define DEBUGMENU_LAYOUT_H

/**
 * GameGameParms-sized argument block for gameDeferedReset, of which the debug menu fills only the level number.
 * @behavior exitlevel builds it on the stack and passes it as a GameGameParms. gameDeferedReset copies all 112 bytes
 * into deferedgameparms before returning.
 * @bug exitlevel sets only mode, so every other member of the copied game parameters, including flags, is uninitialised
 * stack data when gameReset later reads them.
 */
typedef struct {
	/** GameGameParms members before the level number; left uninitialised. */
	int pad[16];
	/** GameGameParms.levelnum: 101 when lvgamenum is 1, otherwise 102. */
	int mode;
	/** GameGameParms members after the level number; left uninitialised. */
	int pad2[11];
} DeferedResetArg;

/**
 * Debug menu view of a player record, reaching the player's own prop and the camera's viewed prop.
 * @behavior currentplayer is cast to this by cyclepropview and getpropview. The player record is owned elsewhere.
 */
typedef struct {
	/** Not accessed through this type. */
	int pad[96];
	/** The player's own prop pointer (CamPlayer.prop), held as an int; cyclepropview copies it into viewprop. */
	int viewTarget;
	/** Not accessed through this type. */
	int pad2[129];
	/** Prop shown by the prop view camera (CamPlayer.target), held as an int; 0 makes getpropview report off. */
	int viewprop;
} Player;

/**
 * Static definition of one debug menu entry, laid out as the MenuMenuItem that the menu code runs.
 * @behavior Defined as initialised globals directly after their DebugmenuMenu header, which the menu code indexes as an
 * array. menuStart lays each item out and overwrites its position and alignment in place.
 * @invariant The member names differ from MenuMenuItem: 32-bit values here pack an alignment byte in the low byte and a
 * coordinate in the high half.
 */
typedef struct DebugmenuMenuItem {
	/** Label string, or a function returning one; istext tells them apart by address. */
	char *text;
	/** Despite the name, the horizontal alignment mode (low byte) and x coordinate (high 16 bits). */
	int enabled;
	/** Item that the x position is relative to (xref), or null. */
	void *onLeft;
	/** Vertical alignment mode (low byte) and y coordinate (high 16 bits). */
	int unk0c;
	/** Item that the y position is relative to (yref), or null. */
	void *onRight;
	/**
	 * 1 focusable, 2 value label highlighted while the item in func has focus, 4 call func on select, 0x40 open func as a
	 * submenu, 0x80 close the menu.
	 */
	int flags;
	/** Action function, submenu header or linked item, as selected by flags. */
	void *func;
	/** Always 0 here and not read by the menu code. */
	void *arg;
} DebugmenuMenuItem;

/**
 * Static header of one debug menu, laid out as the Menu that the menu code runs.
 * @behavior Defined as an initialised global and passed to menuStart, directly or through an item with flag 0x40. Its
 * items are the DebugmenuMenuItem globals that follow it in memory.
 * @invariant The numitems items MUST be contiguous immediately after the header.
 */
typedef struct DebugmenuMenu {
	/** Heading drawn above the menu. */
	char *title;
	/** Number of items following the header; the menu code reads only the low byte. */
	int numitems;
	/** Despite the name, the focused item (Menu.focus); initially null, so menuStart focuses the first focusable one. */
	void *parent;
	/** Always 0 and not read by the menu code. */
	void *unk0c;
} DebugmenuMenu;

#endif
