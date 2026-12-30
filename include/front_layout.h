#ifndef FRONT_LAYOUT_H
#define FRONT_LAYOUT_H

/**
 * One entry of a table that gives display text for particular values of a game variable.
 * @behavior Static tables such as disp_onoff are searched by gvGetStringValue and gvDispIndex.
 * @invariant A table ends with an entry whose disp_val is 0.
 */
typedef struct {
	/** Variable value this entry describes. */
	int val;
	/**
	 * Text to show: a string table index when below 1246 (outside US 1.1), otherwise a string address; 0 ends the table.
	 */
	int disp_val;
} GVDisp;

/**
 * An adjustable setting with range, display rule and change callback, shown as a menu value or slider.
 * @behavior Variables are defined by the menu modules. gvSetValue applies the range rule and calls onchange;
 * gvGetStringValue formats the value.
 */
typedef struct {
	/** Current value. */
	int value;
	/** Lowest value. */
	int min;
	/** Highest value. */
	int max;
	/** Bit 0 (1) clamps out-of-range values instead of wrapping; bit 1 (2) formats the value as 16.16 fixed point. */
	int flags;
	/** Display table, or null to print the number. */
	GVDisp *disp;
	/** Called after a set with the variable and the old value; may be null. */
	void (*onchange)(void *, int);
	/** Optional extra argument for the number format; non-zero selects the named format. */
	int fmtArg;
} FrontGameVar;

/**
 * One rectangle on a front end page: a selectable and drawable menu element.
 * @behavior Page tick functions rebuild the boxes each frame in the player's box pool; frontFocusTick hit-tests them
 * and frontGfx calls gfx.
 */
typedef struct {
	/** Left edge in pixels. */
	unsigned short x;
	/** Top edge in pixels. */
	unsigned short y;
	/** Width in pixels. */
	unsigned short w;
	/** Height in pixels. */
	unsigned short h;
	/** Box id matched against the page's curbox. */
	unsigned short id;
	/** Bit 0 (1) excludes the box from pointer focus. */
	unsigned short flags;
	/** Draw callback, or null. */
	void (*gfx)(void *);
	/** Address of the menu item the box was made from, as an integer. */
	int item;
	/** Address of the label string, as an integer, or 0. */
	int text;
} Box;

/**
 * The static description of a front end page: its callbacks and initially focused box.
 * @behavior frontPageSet queues a definition; frontTick installs it in a page slot and runs tick, and frontGfx runs the
 * draw callbacks.
 */
typedef struct {
	/** Called each frame to build the page boxes and handle input; may be null. */
	void (*tick)(void *);
	/** Called by frontGfx before the boxes are drawn; may be null. */
	void (*init)(void *);
	/** Box id focused when the page is installed. */
	unsigned short firstbox;
	/** Called by frontGfx after the boxes are drawn; may be null. */
	void (*draw)(void *);
} PageDef;

/**
 * An open page in a player's page stack.
 * @behavior Each player owns four slots of the pages array. frontTick rebuilds numboxes and boxes each frame.
 * @hazard Boxes of all pages share the player's pool of 128 and nothing checks the total.
 */
typedef struct {
	/** Page definition. */
	PageDef *def;
	/** Id of the focused box; 0xffff when the pointer is over none. */
	unsigned short curbox;
	/** Not read or written by the front end core through this type. */
	short selected;
	/** First box of this page inside the player's box pool. */
	Box *boxes;
	/** Number of boxes built this frame. */
	int numboxes;
} Page;

/**
 * The complete front end state of one player: page stack, box pool, input flags and pointer.
 * @behavior Four instances in frontdefs, cleared and linked to storage by frontReset. frontSet makes one current
 * through the front pointer.
 */
typedef struct {
	/** Player number. */
	int index;
	/** The player's four page slots. */
	Page *pages;
	/** The player's pool of 128 boxes. */
	Box *boxes;
	/**
	 * Bit 0 pointer focus; bit 1 stick moves the pointer instead of navigating; bits 2 to 5 repeat pulses up, down, left,
	 * right; bits 6 to 9 the same directions held.
	 */
	int flags;
	/** Signed count of how long a direction is held (up and left negative); reset when the controls are released. */
	int repeat_timer;
	/** Number of pages open. */
	int numpages;
	/** Page definition waiting to be installed, or null. */
	PageDef *nextpage;
	/** Page slot for nextpage. */
	int nextpage_idx;
	/** Pointer position across, 16.16 fixed point. */
	int mouse_x;
	/** Pointer position down, 16.16 fixed point. */
	int mouse_y;
	/** Called after all pages with the focused box of the top page, or null. */
	void (*onDraw)(Box *);
} FrontDef;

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

#endif
