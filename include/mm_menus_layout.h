#ifndef MM_MENUS_LAYOUT_H
#define MM_MENUS_LAYOUT_H

#include "types.h"
#include "credits_layout.h"
#include "game_layout.h"
#include "zoombox_layout.h"

/**
 * The zoom box record of zoombox.c, of which mm_menus.c reads the current rectangle and timer.
 * @behavior mmStartMessage starts box 0 with zoomboxInit. The message text is drawn once timer is 0, and the mouse is
 * limited to the box while the message page is open.
 */
typedef ZoomboxState ZoomBox;

/**
 * One menu item of a static map editor menu: label, position offsets, focus id, behaviour flags, linked data and the
 * focus targets for the four directions.
 * @behavior Defined in static data after a menu or list header; never allocated or freed. Also read as IIt when boxes
 * are built and as front end menu items by menuitem. Tick functions change itemflags to enable or disable items.
 */
typedef struct {
    /** Label string, or outside US 1.1 a string table index when below 1246; null gives an empty box size. */
    char *text;
    /**
     * ox: Horizontal offset from the menu origin. oy: Vertical offset from the menu origin, or extra gap added under
     * the previous item when itemflags bit 0x20 is set.
     */
    u16 ox, oy;
    /**
     * Focus id matched against the page's focused box; 0x8000 marks the back item, which closes the page on confirm and
     * gets an arrow.
     */
    u16 id;
    /**
     * Bits: 1 confirm opens the page in data; 2 entry is a list; 4 has a value in data; 8 value drawn as slider; 0x20
     * stacked below the previous item; 0x40 disabled; 0x80 drawn in the marked colour; 0x100 big font; 0x4000 greyed;
     * 0x8000 narrow value box (252 instead of 332 pixels).
     */
    u16 itemflags;
    /**
     * Depends on itemflags: the page definition to open (1), the list block (2), or the GvVal / MenuValue variable (4).
     * On the test map page it is the game mode bit tested against mmCheckGameModes. Not owned.
     */
    void *data;
    /** Id of the item to focus on up, down, left and right; 0 means no move. */
    u16 dir[4];
    int pad[2];
} EditorMenuEntry;

/**
 * View of one open front end page slot as the map editor menu callbacks see it: definition, focused item and the boxes
 * built this frame.
 * @behavior The slot belongs to the player's front end page stack (Page in front_layout.h). frontTick rebuilds boxes
 * and boxCount before and during the tick callback; the editor's tick functions fill the boxes and set the count, and
 * the draw functions read it.
 */
typedef struct {
    /**
     * The static page definition, addressed as halfwords; halfword 4 is its initially focused id, which mmExitMenu and
     * menutick overwrite so reopening the page restores the cursor.
     */
    u16 *pageptr;
    /**
     * Id of the focused box or item; menutick does nothing while it is 0, and 666 is used by the file page when there
     * is nothing to focus.
     */
    u16 cur;
    /** Not accessed by the map editor menus. */
    u16 selected;
    /**
     * Address of the page's first box in the player's box pool, held as an integer and cast to IBx by the tick
     * functions.
     */
    int boxes;
    /** Number of boxes built this frame. */
    int boxCount;
} EditorPage;

/**
 * View of the current player's front end state (FrontDef) used by the map editor menus: page stack, input flags and the
 * overlay draw callback.
 * @behavior Reached through the global front pointer; the front end core owns and resets it. The editor reads input
 * pulses, closes pages by decrementing numpages and switches pointer mode through flags.
 */
typedef struct {
    /**
     * Player index of this front end (not a page index despite the name); indexes highlightitem and the per player list
     * scroll arrays.
     */
    int curpage_idx;
    /**
     * The player's page slots; page minus pages gives the stack position, and only position numpages - 1 is the top
     * page.
     */
    EditorPage *pages;
    /** The box pool pointer of FrontDef; not accessed here. */
    int cursor;
    /**
     * Bit 0 pointer focus, bit 1 stick moves the pointer; bits 2 to 5 (0x4 to 0x20) repeat pulses up, down, left,
     * right; bits 8 and 9 (0x100, 0x200) left and right held, used to light the value arrows.
     */
    u32 flags;
    /**
     * The repeat timer: signed count of how long a direction is held (negative for left and up). joyhold >> 5 is the
     * step added to a menu value.
     */
    int joyhold;
    /** Number of open pages; decremented to close the top page, and 0 closes the whole menu. */
    int numpages;
    /** Page definition waiting to be installed, or null; owned by the front end core. */
    void *nextpage;
    /** Page slot for nextpage. */
    int nextpage_idx;
    /** mouse_x: Pointer position across, 16.16 fixed point. mouse_y: Pointer position down, 16.16 fixed point. */
    int mouse_x, mouse_y;
    /** Overlay callback run after all pages are drawn; mmExitMenu sets it to mmDrawCursor when the last page closes. */
    void (*cursor_fn)(void);
} EditorFrontCtl;

/** The global screen window, whose active rectangle and xwide place the editor menu graphics. */
typedef Window EditorWinGeom;

/**
 * One on screen keyboard record, the one textbox.c declares as StringEdit.
 * @behavior Reached through the textbox pointer that stringeditSet points at one of textbox.c's static records. The map
 * editor sets the title after stringeditStart and polls the two result flags each tick.
 */
typedef struct {
    /** x: Left edge relative to the window. y: Top edge. w: Box width in pixels. h: Box height in pixels. */
    int x, y, w, h;
    /** rows: Maximum text lines. pixelWidth: Maximum width of a text line in pixels. len: Current text length. */
    int rows, pixelWidth, len;
    /** Key layout in use. */
    u8 *chartab;
    /** Non zero once the player confirms a non empty text. */
    int accepted;
    /** Non zero once the player backs out, or confirms an empty text. */
    int cancelled;
    /** cx: Key cursor column. cy: Key cursor row. */
    int cx, cy;
    /** Text being edited. */
    u8 *buf;
    /** Maximum text length. */
    int maxlen;
    /** Title string shown by the keyboard; stringeditStart clears it, so a caller sets it afterwards. Not owned. */
    char *text;
} MmTextBox;

/**
 * View of a front end box as built for a menu item, read by the item draw functions.
 * @behavior menuitemmake fills the box (through IBx) each frame in the page's box pool and frontGfx passes it to
 * drawMenuItem; it lives until the pool is rebuilt.
 */
typedef struct {
    /**
     * x: Left edge in pixels relative to the window origin. y: Top edge in pixels relative to the window origin. w: Box
     * width in pixels; not read through this type. h: Box height in pixels, used for the highlight bar.
     */
    u16 x, y, w, h;
    /** id: Focus id of the box. flags: Box flags. */
    u16 id, flags;
    /** Draw callback of the box. */
    void (*gfx)(void *);
    /** The menu item the box was made from; not owned. */
    EditorMenuEntry *item;
    /** Label string, or null to draw no label. */
    char *label;
} TextBox;

/**
 * One named value of a menu variable: the value and the text shown for it.
 * @behavior Entries of the static display tables hung from MenuValue.choices (the same records as GVDisp). drawMenuItem
 * scans the table to size the value field; an entry with a null label ends it.
 * @note Outside US 1.1 some labels are string table indices below 1246. gvGetStringValue translates them, but
 * drawMenuItem measures labels without translating when leftOffset is 0, so such a variable MUST use string addresses
 * or a non zero leftOffset.
 */
typedef struct {
    /** Variable value this entry names. */
    int value;
    /** Text for the value, or its string table index outside US 1.1; 0 ends the table. */
    char *label;
} MenuChoice;

/**
 * A menu variable as the item renderer sees it: current value, range, names and fixed layout of the value text and its
 * arrows.
 * @behavior Static records defined with the menus and pointed to by EditorMenuEntry.data for value items. They share
 * the leading words with GvVal and FrontGameVar; drawMenuItem only reads them.
 */
typedef struct {
    /**
     * value: Current value. min: Lowest value; the slider shows value - min. max: Highest value; the slider length is
     * max - min. flags: Range and format bits of the variable; not read through this type.
     */
    int value, min, max, flags;
    /** Table of value names ended by a null label, or null. */
    MenuChoice *choices;
    /** Called after a set with the variable and the old value; may be null. */
    void (*onchange)(void *, int);
    /** Optional extra argument for the number format. */
    int fmtArg;
    /**
     * right: Screen x of the right end of the value text, or 0 to compute it from the box position (box x + window x +
     * 252 for narrow items, else + 300). leftOffset: Offset of the left arrow from the right end of the text, or 0 to
     * place it from the width of the widest choice. rightOffset: Offset of the right arrow from the right end of the
     * text, or 0 for the default of 16.
     */
    int right, leftOffset, rightOffset;
} MenuValue;

/**
 * The rectangle of a front end box, as returned by frontGetBox to the editor draw functions.
 * @behavior A read only view of a box in the player's pool, valid only for the frame that built it; used to place
 * highlight bars, pointer icons and mode icons beside an item.
 */
typedef struct {
    /**
     * x: Left edge in pixels relative to the window origin. y: Top edge in pixels relative to the window origin. w:
     * Width in pixels. h: Height in pixels.
     */
    u16 x, y, w, h;
} FrontBox;

/**
 * View of the header of a scrolling menu list as menutick uses it to keep the focused item in view.
 * @behavior isinlist returns the static list block that holds the focused id; the item records follow the header. The
 * same header is read as EditorMenuBlock when its boxes are built.
 */
typedef struct {
    /** Number of items in the list. */
    u16 w;
    /** Number of rows shown at once. */
    u16 h;
    /** Horizontal position of the list (x of EditorMenuBlock); not read through this type. */
    u16 id;
    /** Vertical position of the list; not read through this type. */
    u16 flags;
    /** Entry count word of EditorMenuBlock; not read through this type. */
    u32 item;
    /** Index of the first shown item, one byte per player, updated by menutick. */
    u8 cur[4];
} MenuBox;

/**
 * The leading words of an adjustable menu variable: current value, range and behaviour bits.
 * @behavior Static records such as gv_tune and the pad action variables (FrontGameVar in full). menutick changes them
 * with gvSetValue on left and right; the pad action page and the tune functions read the value.
 */
typedef struct {
    /** Current value of the variable (not a step size, despite the name). */
    int step;
    /** Lowest value. */
    int min;
    /** Highest value. */
    int max;
    /**
     * Bit 0 clamps instead of wrapping; bit 1 means 16.16 fixed point, for which menutick multiplies the held step by
     * 655 (about 0.01).
     */
    u32 flags;
} GvVal;

/**
 * A front end box as the editor writes it: rectangle, focus id, draw callback and the item and label it shows.
 * @behavior Filled by makebox and menuitemmake into the player's box pool while a page tick runs, and rebuilt every
 * frame. Same 24 byte layout as Box in front_layout.h.
 */
typedef struct {
    /**
     * x: Left edge in pixels relative to the window origin. y: Top edge in pixels relative to the window origin. w:
     * Width in pixels: the label width, or 252 or 332 for value items. h: Height in pixels from the label size.
     */
    short x, y, w, h;
    /** id: Focus id copied from the item. flags: Box flags; menuitemmake passes 0, so the box takes pointer focus. */
    unsigned short id, flags;
    /** Draw callback; drawMenuItem for menu items. */
    void (*gfx)(void *);
    /** The item definition the box was made from; not owned. */
    void *item;
    /** Label string after string table lookup; not owned. */
    char *text;
} IBx;

/** The box builder's name of a menu item record. */
typedef EditorMenuEntry IIt;

/**
 * A pen position in pixels used while stacking menu item boxes.
 * @behavior A stack local of menumake, menulistmake and rollmenumake, set from the menu origin and item offsets and
 * passed to menuitemmake.
 */
typedef struct {
    /**
     * x: Left position relative to the window origin. y: Top position relative to the window origin; advanced 10 pixels
     * per row in lists and rolling menus.
     */
    short x, y;
} IPt;

/**
 * Header of a scrolling list inside a menu, followed by its item definitions.
 * @behavior Static data referenced by the data pointer of a list item. menulistmake builds boxes for the visible rows
 * starting at the player's scroll index; menutick updates that index through the MenuBox view.
 */
typedef struct {
    /** count: Number of item definitions after the header. visible: Maximum number of rows shown. */
    u16 count, visible;
    /** x: Left position of the rows. y: Top position of the first row; following rows are 10 pixels apart. */
    u16 x, y;
    /** Not read by the map editor menu code. */
    int entryCount;
    /** First shown item index, one byte per player. */
    u8 cur[4];
} EditorMenuBlock;

/**
 * The 16 byte header of a static map editor menu: item count and origin, followed by the item definitions.
 * @behavior menumake expands the items into boxes each frame, and rollmenumake walks them to enable only the focused
 * one (used for the pad action menu).
 */
typedef struct {
    /** Number of item definitions after the header. */
    int count;
    /** x: Horizontal origin of the menu. y: Vertical origin of the menu. */
    u16 x, y;
    int pad[2];
} MenuLayout;

/**
 * A 12 byte block used to copy the default map name by structure assignment.
 * @behavior Used once: mmenterdescPageTick copies mmUnnamedMap over mapname when the map has no name.
 */
typedef struct {
    /**
     * Raw characters, including the terminator; all 12 bytes are copied, so source and destination MUST each hold 12
     * bytes.
     */
    char c[12];
} MmStr12;

/**
 * The header of the load and save file list menu, followed by room for FileItem entries.
 * @behavior mapfilePageTick rebuilds the entries and count when the list changes; the draw code reads x and y as
 * signed to place the frame, which runs from x - 20 to x + 510, and the arrows.
 */
typedef MenuLayout MapFileMenu;

/**
 * A file list box, read to place highlights and time stamps; mapfilePageDraw steps through consecutive boxes, one per
 * shown file.
 */
typedef TextBox FileBox;

/**
 * View of a placed map object that exposes only its item list and list link.
 * @behavior Overlays the 60 byte MMObj records of the object pool, reached through mapobjects and zoomtileobj. The pad
 * action page walks all objects to count items per group and adds or removes items on the zoomed tile; mm_objs.c owns
 * the records.
 */
typedef struct PadObject {
    /** Kind, position and tile data of the object; not accessed through this view. */
    int fields[13];
    /** Head of the object's item list (MMItem records), owned by the object. */
    void *items;
    /** Next placed object, null at the end. */
    struct PadObject *next;
} PadObject;

/**
 * View of one item placed on a tile pad: which pad it is on and its item type.
 * @behavior Returned by objFindItem and mmNewItem (MMItem records from the fixed item pool); mm_objs.c allocates and
 * frees them. The pad action page reads the type to preselect the menu.
 */
typedef struct {
    /**
     * slot: Pad slot within the tile (the slot of MMItem); not read through this type. type: Item type, an index into
     * itemdefs: 0 to 4 player start, 5 to 8 weapon drop, 9 to 13 gun, 14 and 15 single entries, 16 and 17 health, 18
     * and 19 armour.
     */
    u16 slot, type;
} PadItem;

/**
 * View of the tile pad the player is aiming at, giving access to its pad record.
 * @behavior aimpadinfo points at an entry of the static padinfo table of the zoomed tile view, or is null; mm_dialogs.c
 * sets it each frame and owns the table and the record.
 * @hazard aimpadinfo is null when nothing is aimed at; padactPageTick checks it on the load path but dereferences it on
 * the set and remove paths without a check.
 */
typedef struct {
    /**
     * Points at the pad record in the loaded tile pad file; its first word is the pad slot number matched against item
     * slots.
     */
    int *id;
} EditorPadSlot;

/**
 * Static description of one placeable pad item type: name, limit group, map colour and prop.
 * @behavior Entries of the constant itemdefs table, indexed by item type. mm_menus.c reads only group, to enforce
 * itemgrouplimits; other modules read the same records as ObjItemRec, ZtItemDef and LvItemDef.
 * @bug padactPageTick starts the previous type at -1 and subtracts it from the group counts when it is non zero, so
 * placing on an empty pad reads itemdefs[-1] and decrements counts outside its 10 entries, while replacing item type 0
 * is not subtracted.
 */
typedef struct {
    /**
     * id: Item name: a string table index, or a string address in US 1.1. group: Limit group 0 to 9, indexing
     * itemgrouplimits and the group counters. flags: Packed colour of the item's dot on the editor map (read by
     * mm_draw.c). cost: Not a cost: the prop number read by lvsetup.c as LvItemDef.prop, where negative values are
     * special codes.
     */
    int id, group, flags, cost;
} ItemDef;

/** The game parameters exitmapmaker zeroes, sets levelnum in and passes to gameDeferedReset. */
typedef GameGameParms MapResetParms;

#endif
