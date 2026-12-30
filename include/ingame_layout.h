#ifndef INGAME_LAYOUT_H
#define INGAME_LAYOUT_H

#include "chr_layout.h"
#include "credits_layout.h"
#include "front_layout.h"
#include "game_layout.h"
#include "gui_layout.h"
#include "hud_layout.h"
#include "player_layout.h"
#include "prop_layout.h"
#include "signon_layout.h"
#include "types.h"

/**
 * A front end page as the in game menu sees it; curbox is the focused menu item id.
 * @behavior The pages belong to the front end; the in game code receives them in page tick and draw callbacks and never
 * allocates them. Some ticks also reach the box array and box count through an int pointer.
 */
typedef Page MenuPage;

/**
 * Definition of one in game menu page as stored under a tab: its callbacks and the item focused on entry.
 * @behavior Instances are static data (pause_page, setup_page and others) referenced by IgmParms items and pending and
 * by the link items of control menus. mainPageTick calls tick and mainPageGfx calls the two draw callbacks; nothing
 * allocates or frees them. The layout is that of a front end PageDef.
 */
typedef struct {
    /** Called once per frame for the player while the page is shown; may be null. */
    void (*tick)(MenuPage *);
    /** Draws the content of the page; may be null. */
    void (*draw)(MenuPage *);
    /** Id of the item focused when the page is entered. */
    u16 title;
    /** Draws on top after draw; may be null. */
    void (*drawAfter)(MenuPage *);
} IgmItem;

/**
 * A player record as used by the in game menus: control settings, live button mapping and movement state.
 * @behavior The entries of the players array, also reached through currentplayer. moveState 4 marks a player who is
 * out, which ends the story level once all local players reach it.
 */
typedef PlayerRecord IgmPlayer;

/**
 * The match setup (curgameparms) with the challenge number, game type and result flags the in game menu uses.
 * @behavior The statically allocated curgameparms filled during game setup. The menu reads it and sets result bits in
 * flags when the match is ended. flags bit 0x40000 marks play from the map maker and bits 0x40000000 and 0x80000000 a
 * new best for player 0 and 1.
 */
typedef GameGameParms IngameGameParms;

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
    /** Suffix string of the menu variable, drawn after the value, or null. */
    char *suffix;
    /**
     * right: Screen x of the right edge of the value text. leftOffset: Offset of the left arrow from the right edge.
     * setupControlsPageGfx writes both through an int pointer.
     */
    int right, leftOffset;
    /**
     * Despite the name, the x offset of the right arrow from the value's right edge; the setup and preferences ticks
     * shrink it in split screen.
     */
    int step;
} GameVar;

/**
 * The active screen window used to lay out in game menu text in pixels.
 * @behavior The single static window that windowSet and windowRestart maintain. The menu code only reads it.
 */
typedef Window IgmWindow;

/**
 * A player's front end state as the in game menu uses it: navigation input bits, repeat amount and page stack depth.
 * @behavior A FrontDef of the front end, reached through the front pointer or frontGet. ingamemenuStart and
 * ingamemenuClear reset fields in it; the storage is static and owned by the front end.
 */
typedef FrontDef IgmFront;

/**
 * The current font, whose line height h spaces menu text.
 * @behavior Reached through curfont, which the text module points at one of its static fonts. Read only in the menu
 * code; h is halved when fontflags bit 0 is set.
 */
typedef Font IgmFont;

/**
 * One item of an in game control menu: its label, focus id, behaviour flags, linked variable or page and the neighbours
 * for navigation.
 * @behavior Entries of static menu data such as controlsmenu_items. customControlsMakeMenu (inline setupControlItems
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
    /**
     * x: Horizontal offset of the item from the menu origin. y: Vertical position, or the step from the previous item
     * when flag 0x20 is set.
     */
    u16 x, y;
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
    /** The extra words of MenusMenuItem, which no code reads or writes; they keep the item at 32 bytes. */
    int extra[2];
} ControlItem;

/**
 * Scrolling list block inside an in game menu: item count, visible row count, per player scroll position and the items.
 * @behavior Static menu data, located by isinlist. ingameMenutick updates the scroll position; the custom controls page
 * adjusts the visible row count and layout halfwords through the raw controls_list array.
 */
typedef struct {
    /** count: Total number of items in the list. height: Number of rows visible at once. */
    u16 count, height;
    /** x: X origin of the list. y: Y origin of the list, read by setupControlsPageGfx through controls_list. */
    u16 x, y;
    /** selectable: Bit 0 makes confirm select an item. selected: Id of the selected item. */
    u16 selectable, selected;
    /** Index of the first visible item, one byte per player. */
    u8 cursor[4];
    /** The items, count of them laid out inline; declared with one element. */
    ControlItem items[1];
} ControlList;

/**
 * A character record with the name, colour, team and per opponent kill counts shown in the rankings table.
 * @behavior The entries of the chrinfo array, also reached from a player's prop. The records are owned by the character
 * system; the rankings code only reads them. Tab 1 sorts character i by its count for the viewing player, tab 2 by the
 * viewer's count for i.
 */
typedef CnChr RankChr;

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
    /** Y origin of the menu in pixels. */
    u16 y;
    /** The second and third words of the MenusMenu origin, which no code reads. */
    int pad8[2];
} SetupMenu;

/**
 * A challenge definition, from which the in game challenge page reads its title and description.
 * @behavior Returned by challengeGetSetup and owned by the challenge tables; read only.
 */
typedef struct {
    /** Title: a string pointer in US 1.1, otherwise a language string index in the low half. */
    int title;
    /** Level number the challenge is played on. */
    int level;
    /** Game mode copied into the game setup. */
    int gameType;
    /** Game flags copied into the setup. */
    int gameFlags;
    /** Static array of ChallengeCondition entries. */
    void *conditions;
    /** Number of entries in conditions. */
    int numconditions;
    /** Gun preset index, or -1 to use gunCombos. */
    int gunPreset;
    /** Custom gun combo numbers. */
    int gunCombos[5];
    /** Static character list of the challenge. */
    void *chrset;
    /** External reference of the player start pad, or -1. */
    int startPad;
    /** Gun combo number the player starts with, or 0. */
    int startGun;
    /** Description: a string pointer in US 1.1, otherwise a language string index in the low half. */
    int description;
} IgmChallenge;

/**
 * A player's saved statistics, from which the menu shows the best result of the current challenge.
 * @behavior Returned by statsGetPlayer and owned by the statistics module; the menu only reads it. challenges[n].played
 * counts completions and challenges[n].score holds the best score.
 */
typedef StatsData IgmStats;

/**
 * The save statistics, from which the story completed screen reads the best level times.
 * @behavior Returned by statsGet and owned by the statistics module; read only here.
 */
typedef StatsData DscStats;

#endif
