#ifndef MM_MENUS_LAYOUT_H
#define MM_MENUS_LAYOUT_H

#include "types.h"

/**
 * View of one animated zoom box of the front end, giving the current frame rectangle and the frames left in its opening
 * animation.
 * @behavior Overlays the static zoomboxes array owned by zoombox.c (same records as ZoomboxState). mmStartMessage
 * starts box 0 with zoomboxInit; mm_menus.c only reads it, to place the message text and to limit the mouse to the box
 * while the message page is open.
 */
typedef struct {
    /** Target rectangle and fill colour of the animation; not accessed through this view. */
    u8 pad0[20];
    /**
     * x: Current left edge in screen pixels, updated by zoomboxTick. y: Current top edge in screen pixels. w: Current
     * width in pixels. h: Current height in pixels. closing: Frames left in the opening animation (the timer of
     * ZoomboxState); despite the name, 0 means fully open and the message text is drawn only then.
     */
    int x, y, w, h, closing;
} ZoomBox;

/**
 * One item of a static map editor menu: its label and position, focus id, behaviour flags, linked data and the focus
 * targets for the four directions.
 * @behavior Defined in the module's static data and laid out directly after a menu or list header; never allocated or
 * freed. The same 32 byte records are read as IIt when boxes are built and as front end menu items by menuitem. Tick
 * functions change itemflags to enable or disable items.
 */
typedef struct {
    /**
     * Low half of the label word (a string table index, or a string address as read through IIt); mm_menus.c does not
     * read it through this type.
     */
    u16 text;
    /** High half of the label word; not accessed through this type. */
    u16 kind;
    /** Horizontal offset of the item from the menu origin (ox of IIt); not accessed through this type. */
    u16 flags;
    /** Vertical offset of the item (oy of IIt); not accessed through this type. */
    u16 pad6;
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
     * Not owned.
     */
    void *data;
    /** Id of the item to focus on up, down, left and right; 0 means no move. */
    u16 dir[4];
    /** Not accessed through this type; keeps the record 32 bytes. */
    u32 arg;
    /**
     * Not accessed through this type; keeps the record 32 bytes, which the item index arithmetic in menutick relies on.
     */
    u32 unk1c;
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
    /** Pending page, pending slot and pointer position of FrontDef; not accessed through this view. */
    int pad18[4];
    /** Overlay callback run after all pages are drawn; mmExitMenu sets it to mmDrawCursor when the last page closes. */
    void (*cursor_fn)(void);
} EditorFrontCtl;

/**
 * View of the global screen window giving the origin and centre used to place editor menu graphics.
 * @behavior Overlays the window global of the front end; mm_menus.c only reads it, adding the origin to box coordinates
 * before drawing and centring message boxes and scroll arrows. One further read at byte offset 20 is made through the
 * window_w macro, which is y_or_pad and not a width.
 */
typedef struct {
    /** Left edge of the window in screen pixels. */
    int x;
    /**
     * pad4: Right edge of the window; not read through this name. center_x: Horizontal centre of the window. padc:
     * Width and half width of the window; not read through this type.
     */
    int pad4, center_x, padc[2];
    /** Top edge of the window in screen pixels. */
    int y_or_pad;
    /** pad18: Bottom edge of the window; not read through this type. center_y: Vertical centre of the window. */
    int pad18, center_y;
    /**
     * pad20: Height, half height and following words of the window; not read through this type. shift: Horizontal scale
     * shift of the window; the back arrow offset is (36 >> shift) - 6.
     */
    int pad20[14], shift;
} EditorWinGeom;

/**
 * View of the current on-screen keyboard state giving its result flags and title.
 * @behavior Reached through the textbox pointer that stringeditSet points at one of textbox.c's static records. The map
 * editor sets the title after stringeditStart and polls the two result flags each tick.
 */
typedef struct {
    /** Position, size and buffer fields of the keyboard; not accessed through this view. */
    u8 pad0[32];
    /** Non zero once the player confirms a non empty text. */
    int accepted;
    /** Non zero once the player backs out, or confirms an empty text. */
    int cancelled;
    /** Other keyboard state; not accessed through this view. */
    unsigned char pad28[16];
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
     * width in pixels; not read through this type. h: Box height in pixels; not read through this type.
     */
    u16 x, y, w, h;
    /** Box id, flags and draw callback; not accessed through this type. */
    int pad[2];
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
    /** Change callback and format argument of the variable; not accessed through this type. */
    int pad[2];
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

/**
 * A menu item definition as the box builder reads it: label, position offsets, id, flags and linked data.
 * @behavior The same static 32 byte records as EditorMenuEntry, following a menu or list header. The test map page
 * rewrites text with the game mode names each tick.
 */
typedef struct {
    /** Label string, or outside US 1.1 a string table index when below 1246; null gives an empty box size. */
    char *text;
    /**
     * ox: Horizontal offset from the menu origin. oy: Vertical offset from the menu origin, or extra gap added under
     * the previous item when fl bit 0x20 is set.
     */
    u16 ox, oy;
    /**
     * id: Focus id given to the box. fl: Item flags: 2 entry is a list, 4 value item of fixed width, 0x20 relative y,
     * 0x100 big font, 0x8000 narrow value box.
     */
    u16 id, fl;
    /** List block for list entries; on the test map page the game mode bit tested against mmCheckGameModes. */
    void *data;
    /** Focus targets and trailing words of EditorMenuEntry; not read through this type. */
    int pad[4];
} IIt;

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
 * Header of a static map editor menu: item count and origin, followed by the item definitions.
 * @behavior menumake expands the items into boxes each frame, and rollmenumake walks them to enable only the focused
 * one (used for the pad action menu).
 */
typedef struct {
    /** Number of item definitions after the header. */
    int count;
    /** x: Horizontal origin of the menu. y: Vertical origin of the menu. */
    u16 x, y;
    /**
     * entryCount: Not read by the map editor menu code. unkc: Not read by the map editor menu code; the header is 16
     * bytes.
     */
    int entryCount, unkc;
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
 * Header of the load and save file list menu, giving its item count and screen origin.
 * @behavior The static mapfile_menu block, followed by room for FileItem entries. mapfilePageTick rebuilds the entries
 * and count when the list changes; the draw code places its frame and arrows from x and y.
 */
typedef struct {
    /** Number of items currently in the menu (card title, new or file rows, and the back rows). */
    int count;
    /** x: Left origin of the list; the frame runs from x - 20 to x + 510. y: Top origin of the list. */
    short x, y;
    /** Remaining header words of the menu; not accessed through this type. */
    int pad[2];
} MapFileMenu;

/**
 * View of a front end box used to place file list highlights and time stamps.
 * @behavior mapfilePageDraw gets the box with id 1 and steps through consecutive boxes, one per shown file, relying on
 * the 24 byte stride of the box pool.
 */
typedef struct {
    /**
     * x: Left edge of the box; not read through this type. y: Top edge relative to the window origin. w: Width; not
     * read through this type. h: Height in pixels, used for the highlight bar.
     */
    u16 x, y, w, h;
    /** Id, flags, callback, item and label of the box; not accessed, but it keeps the stride at 24 bytes. */
    int pad[4];
} FileBox;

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
     * pad: Pad slot within the tile (the slot of MMItem); not read through this type. type: Item type, an index into
     * itemdefs: 0 to 4 player start, 5 to 8 weapon drop, 9 to 13 gun, 14 and 15 single entries, 16 and 17 health, 18
     * and 19 armour.
     */
    u16 pad, type;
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

/**
 * Game parameter block used to leave the map editor through a deferred game reset.
 * @behavior A zeroed stack local of exitmapmaker with only the level set, passed to gameDeferedReset.
 */
typedef struct {
    /** The first 16 parameter words, left zero. */
    int pad0[16];
    /** Level number to load (parameter word 16); exitmapmaker uses 102. */
    int level;
    /** The remaining parameter words, left zero. */
    int pad44[11];
} MapResetParms;

#endif
