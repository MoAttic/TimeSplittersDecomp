#ifndef INGAME_LAYOUT_H
#define INGAME_LAYOUT_H

#include "types.h"

/**
 * Partial view of a front end page as the in game menu sees it, exposing only the focused item id.
 * @behavior The pages belong to the front end; the in game code receives them in page tick and draw callbacks and never
 * allocates them. Some ticks also reach the box array and box count behind this view through an int pointer.
 */
typedef struct {
    /** Page definition pointer of the underlying page; not accessed through this type. */
    u8 pad0[4];
    /** Id of the focused menu item, not a title string. 0 means no focus; changing it moves the highlight. */
    u16 title;
    /** Following halfword of the page; not accessed through this type. */
    u16 pad6;
} MenuPage;

/**
 * Definition of one in game menu page as stored under a tab: its tick callback and the item focused on entry.
 * @behavior Instances are static data (pause_page, setup_page and others) referenced by IgmParms items and pending and
 * by the link items of control menus. mainPageTick calls them; nothing allocates or frees them.
 * @note ingamemenuReset also addresses mainsetupmenu_items through this type, where the halfword at padA is the menu
 * item flags and not page data.
 */
typedef struct {
    /** Called once per frame for the player while the page is shown; may be null. */
    void (*tick)(MenuPage *);
    /** Draw callback slot; main_pageGfx reaches it through IgmDrawableItem, not through this type. */
    u8 pad4[4];
    /** Id of the item focused when the page is entered. */
    u16 title;
    /**
     * Padding in a page definition. ingamemenuReset sets bits 0x240 (hidden and disabled) here on the first entry of
     * mainsetupmenu_items.
     */
    u16 padA;
} IgmItem;

/**
 * View of a player record as used by the in game menus: control profile, live button bindings and death state.
 * @behavior Overlays the 1820 byte entries of the players array, usually through currentplayer. The record and the
 * profile it points to are owned elsewhere.
 * @invariant The size is 1820 bytes, so indexing the players array through this type is valid.
 */
typedef struct {
    /** Leading player record bytes, including the player index at offset 0; not accessed through this type. */
    u8 pad0[24];
    /**
     * Pointer to the player's control profile, or null. Halfword 0 is the preset (0 means custom), halfword 1 holds
     * option bits (0x01 invert look, 0x02 aim mode, 0x04 crouch mode, 0x08 look ahead, 0x10 vibration, 0x60 vibration
     * mode, 0x80 auto aim), custom bindings start at byte 4 and word 22 is the weapon change option.
     */
    u16 *controls;
    /**
     * Live button bindings indexed by control number: entries 0 to 9 hold button masks, 10 to 17 hold analog stick axis
     * choices.
     */
    int bindings[18];
    /** Rest of the record up to the state; SavedControls copies also write the first word here. */
    u8 pad64[296 - 100];
    /** Death state; 4 marks a player who is out, which ends the story level once all local players reach it. */
    int state;
    /** Remainder of the player record; not accessed through this type. */
    u8 pad1[1820 - 300];
} IgmPlayer;

/**
 * View of the global match setup (curgameparms) with the challenge number, game type and result flags the in game menu
 * uses.
 * @behavior Overlays the statically allocated curgameparms filled during game setup. The menu reads it and sets result
 * bits in flags when the match is ended.
 */
typedef struct {
    /** Player counts, teams and level number; not accessed through this type. */
    u8 pad0[68];
    /** Challenge number, used to index challenge records and to decide which tabs a challenge hides. */
    int challenge;
    /**
     * Game type: 1 bag tag (scores shown as times), 2 selects the alternative statistics lines, 4 escort, 6 last stand,
     * 7 story, 0 opens the setup tab.
     */
    int mode;
    /** Difficulty; drawStoryCompleted reads it through an int pointer at word 19, not through this field. */
    int pad4c;
    /**
     * Bit 0x1 team game; 0x20 challenge; 0x40000 playing from the map maker; 0x10000000 objective completed; 0x20000000
     * match over handled; 0x40000000 and 0x80000000 new best for player 0 and 1 (0x40000000 also marks a new challenge
     * best).
     */
    u32 flags;
} IngameGameParms;

/**
 * Editable option value of an in game menu, with its range, value labels, change callback and slider placement.
 * @behavior Static instances in data plus the gv_controls array, which the custom controls page clears and rebuilds.
 * The menu code changes value through gvSetValue. The display table is borrowed static data.
 */
typedef struct GameVar {
    /** Current value. */
    int value;
    /** Lowest allowed value. */
    int min;
    /** Highest allowed value. */
    int max;
    /**
     * Bit 0x1 clamps at the ends of the range instead of wrapping; bit 0x2 multiplies the held direction step by 655.
     */
    int flags;
    /** Table of value and label pairs used to print the value. */
    void *display;
    /** Called after the value is set; may be null. */
    void (*onChange)(struct GameVar *);
    /**
     * Suffix string, right edge and left arrow x offset of the menu variable; setupcontrols_pageGfx writes the last two
     * through an int pointer.
     */
    u8 pad18[12];
    /**
     * Despite the name, the x offset of the right arrow from the value's right edge; the setup and preferences ticks
     * shrink it in split screen.
     */
    int step;
} GameVar;

/**
 * View of the active screen window used to lay out in game menu text in pixels.
 * @behavior Overlays the single static window that windowSet and windowRestart maintain. The menu code only reads it.
 */
typedef struct {
    /**
     * x0: Left edge in pixels. x1: Right edge in pixels. xc: Horizontal center. width: Width in pixels. halfWidth: Half
     * the width.
     */
    int x0, x1, xc, width, halfWidth;
    /** y0: Top edge in pixels. y1: Bottom edge in pixels. yc: Vertical center. */
    int y0, y1, yc;
    /** Height, half height, full screen bounds and scale factors; not accessed through this type. */
    u8 pad20[56];
    /** Right shift applied to horizontal layout values; 1 when two or more local players share the screen. */
    int scaleShift;
    /**
     * Right shift applied to vertical layout values and selector of the compact layout; 1 with two or more local
     * players.
     */
    int ywide;
} IgmWindow;

/**
 * View of a player's front end state as the in game menu uses it: navigation input bits, repeat amount and page stack
 * depth.
 * @behavior Overlays a FrontDef of the front end, reached through the front pointer or frontGet. ingamemenuStart and
 * ingamemenuClear reset fields in it; the storage is static and owned by the front end.
 */
typedef struct {
    /** Player index and page and box pointers; not accessed through this type. */
    u8 pad0[12];
    /**
     * Front end flag bits: 0x1 focus, 0x4 up, 0x8 down, 0x10 left, 0x20 right. The menu clears direction bits it has
     * consumed.
     */
    int joyflags;
    /** Repeat amount of a held left or right direction; scaled and shifted right by 5 to give the value change. */
    int joyhold;
    /** Depth of the front end page stack; set to 0 when the menu opens or closes. */
    int numpages;
    /** Pending page and pointer position fields of the front end; not accessed through this type. */
    u8 pad18[16];
    /**
     * Cleared by ingamemenuStart. In FrontDef this offset is the onDraw callback, so the write removes that callback.
     */
    int closing;
} IgmFront;

/**
 * View of the current font exposing the line height used to space menu text.
 * @behavior Reached through curfont, which the text module points at one of its static fonts. Read only in the menu
 * code.
 */
typedef struct {
    /** Leading font words; not accessed through this type. */
    int pad[3];
    /** Line height in pixels; halved when fontflags bit 0 is set. */
    int height;
} IgmFont;

/**
 * One item of an in game control menu: its label, focus id, behaviour flags, linked variable or page and the neighbours
 * for navigation.
 * @behavior Entries of static menu data such as controlsmenu_items. customcontrols_makemenu (inline setupControlItems
 * on US 1.1) fills flags and var of the custom control entries each time it runs. Nothing is freed.
 * @invariant An id of 0x8000 marks the back item, which also terminates the walk over controlsmenu_items.
 * @hazard var is a GameVar pointer or a page pointer depending on flags; callers MUST check flags and the item kind
 * before using it.
 */
typedef struct {
    /**
     * Text to show: a string table index when below 1246 on builds with a language table, otherwise a string pointer.
     */
    int label;
    /** Position halfwords of the menu item; not accessed through this type. */
    int pad4;
    /** Item id, matched against the page focus id. 0 marks an entry without a binding. */
    u16 title;
    /**
     * Bit 0x1 selecting opens the linked page; 0x4 edits the linked variable with left and right; 0x40 disabled and
     * skipped during navigation.
     */
    u16 flags;
    /** Edited GameVar for flag 0x4 items; for link and back items it holds the target page. */
    GameVar *var;
    /** Id of the item focused by up, down, left and right in that order; 0 means no move. */
    u16 dir[4];
    /** Extra words of the menu item; not accessed through this type. */
    u8 pad18[8];
} ControlItem;

/**
 * Scrolling list block inside an in game menu: item count, visible row count, per player scroll position and the items.
 * @behavior Static menu data, located by isinlist. ingameMenutick updates the scroll position; the custom controls page
 * adjusts the visible row count and layout halfwords through the raw controls_list array.
 */
typedef struct {
    /** count: Total number of items in the list. height: Number of rows visible at once. */
    u16 count, height;
    /**
     * List position, mode and selection halfwords; setupcontrols_pageGfx reads the y position through controls_list and
     * the front end menu code uses the others through MenuList.
     */
    u8 pad4[8];
    /** Index of the first visible item, one byte per player. */
    u8 cursor[4];
    /** The items, count of them laid out inline; declared with one element. */
    ControlItem items[1];
} ControlList;

/**
 * View of a character record holding the name, colour, team and per opponent score counts shown in the rankings table.
 * @behavior Overlays the 4624 byte entries of the chrinfo array, and is reached from a player's prop. The records are
 * owned by the character system; the rankings code only reads them.
 * @invariant The size is 4624 bytes and drawRankingsTable uses it as the chrinfo stride.
 */
typedef struct {
    /** Character id, used to highlight the viewing player's own row. */
    int id;
    /** Not read or written through this type; keeps name at offset 16. */
    int pad[3];
    /** Character name shown in the table; borrowed string. */
    const char *name;
    /** Row background colour. */
    u32 colour;
    /**
     * team: Team number, used to group rows and look up the team name. unused: Not read or written through this type.
     */
    int team, unused;
    /**
     * Counts indexed by character. Tab 1 sorts character i by its entry for the viewing player index; tab 2 sorts by
     * the viewer's entry for i.
     */
    s16 scores[108];
    /** Remainder of the character record. */
    u8 padEnd[4624 - 248];
} RankChr;

/**
 * View of a player's prop used only to reach its character record for the rankings table.
 * @behavior Obtained from the current player record; the prop and record are owned elsewhere.
 */
typedef struct {
    /** Prop fields ahead of the character pointer; not accessed through this type. */
    u8 pad0[352];
    /** Character record of the viewing player; borrowed. */
    RankChr *chr;
} RankProp;

/**
 * Header of a standard menu (item count and layout origin) used for the in game setup and preferences menus.
 * @behavior Static data (setup_menu, prefs_menu) with the menu items following at byte 16, consumed by ingameMenutick
 * and stdMenumake. The page ticks rewrite the x origin each frame.
 */
typedef struct {
    /** Number of menu items following the header. */
    int count;
    /**
     * Despite the name, the x origin of the menu: 128 or 24 pixels shifted left by the window x shift so that layout
     * shifts it back.
     */
    u16 scale;
    /** Y origin halfword and the remaining header words; read by the menu layout code, not through this type. */
    u8 pad6[10];
} SetupMenu;

/**
 * View of a challenge definition exposing its title and description texts for the in game challenge page.
 * @behavior Returned by challengeGetSetup and owned by the challenge tables; read only.
 */
typedef struct {
#ifdef VERSION_US_1_1
    /** (US 1.1) title string; (other builds) string table index of the title. */
    const char *title;
    /** (US 1.1) definition fields between title and description; not accessed through this type. */
    u8 pad4[56];
    /** (US 1.1) description string; (other builds) string table index of the description. */
    const char *description;
#else
    /** (US 1.1) title string; (other builds) string table index of the title. */
    s16 title;
    /** (other builds) definition fields between title and description; not accessed through this type. */
    u8 pad2[58];
    /** (US 1.1) description string; (other builds) string table index of the description. */
    s16 description;
#endif
} IgmChallenge;

/**
 * View of a player's saved statistics used to show the best result of the current challenge.
 * @behavior Returned by statsGetPlayer and owned by the statistics module; the menu only reads it.
 */
typedef struct {
    /** Character usage and level records ahead of the challenge records. */
    u8 pad[1400];
    /**
     * Challenge records indexed by challenge number; declared with no elements, the storage is part of the statistics
     * block.
     */
    /**
     * Saved record of one challenge: whether it has a result and the best score.
     * @behavior Lives inside the player statistics; gameplay code outside the menu updates it when a challenge is
     * completed.
     */
    struct {
        /**
         * valid: Number of times the challenge has been completed; 0 means there is no score to show. score: Best
         * score, formatted by challengeFormatScore.
         */
        int valid, score;
    } results[0];
} IgmStats;

/**
 * Best completion times of one story level as laid out inside the save data.
 * @behavior Elements of DscStats levels; the game end code writes the times and the story completed screen reads them.
 * @invariant The stride is 36 bytes.
 */
typedef struct {
    /** Best single player time in frames per difficulty; 0 means none. */
    int solo[3];
    /** Best time with two local players in frames per difficulty. */
    int coop[3];
    /**
     * Arcade play count of this level and the first two words of the next level record; not accessed through this type.
     */
    int pad[3];
} DscLevel;

/**
 * View of the save statistics exposing the story level best times.
 * @behavior Returned by statsGet and owned by the statistics module; read only here.
 */
typedef struct {
    /** Statistics ahead of the first level time record. */
    u8 pad0[328];
    /** Time records indexed by level number; declared with one element but indexed further into the block. */
    DscLevel levels[1];
} DscStats;

/**
 * View of the escorted character's prop exposing the value that reaches zero when the escort dies.
 * @behavior The prop is owned by the prop system; the menu reads it when drawing a failed escort result.
 */
typedef struct {
    /** Prop fields ahead of the health value. */
    u8 pad0[520];
    /** Despite the name, the escort's health (ChallengeProp health); 0 or less means the escort died. */
    float timer;
} EscortState;

/**
 * View of the global escort pointer table, whose first entry is the escorted prop.
 * @behavior Overlays the static escort array that the enemy code clears as five words. The pointed prop is not owned.
 * @hazard drawEscortCompleted dereferences state without a null check when the objective was not completed.
 */
typedef struct {
    /** Escorted prop, or null when there is none. */
    EscortState *state;
    /** The other four words of the escort table; not accessed through this type. */
    int pad4[4];
} EscortInfo;

/**
 * View of a character record exposing the kill count shown as the last stand score.
 * @behavior Reached from the current player's prop; owned by the character system and read only here.
 */
typedef struct {
    /** Character fields ahead of the kill count. */
    u8 pad0[248];
    /** Kill count, printed as the player's score. */
    int kills;
} DlsChr;

/**
 * View of a player's prop used by the last stand screen to reach the character record.
 * @behavior Borrowed from the current player record.
 */
typedef struct {
    /** Prop fields ahead of the character pointer. */
    u8 pad0[352];
    /** Character record of the player; borrowed. */
    DlsChr *chr;
} DlsProp;

/**
 * View of the current player record used by the last stand screen to reach the player's prop.
 * @behavior Overlays the record behind currentplayer; nothing is owned.
 */
typedef struct {
    /** Player fields ahead of the prop pointer. */
    u8 pad0[384];
    /** The player's prop; borrowed. */
    DlsProp *prop;
} DlsPlayer;

#endif
