/* TimeSplitters (USA) v2.00, menu/ingame.c. */
#include "../../include/types.h"
#include "../../include/boss.h"
#include "../../include/enemy.h"
#include "../../include/ingame.h"
#include "../../include/lv.h"
#include "../../include/ingame_layout.h"
#include "../../include/ingame.h"











int textSelect(int font);
int textWidth(const char *text);
void textOutline(int x, int y, const char *text, u32 colour, u32 outline);













IgmFront *frontGet(int player);
void guiRestart(void);
int soundStart(int sound, int *pos);
int ilinkGetNumLocalPlayers(void);
void *memset(void *dst, int c, unsigned int n);
void ingamemenuRoot(int player);
void ingamemenuStart(int player);
void frontSet(int player);
void timePause(int pause);
void joyClearAll(int player);
void frontPageSet(int page, void *def);









void setup_vars(void);
void prefs_vars(void);
void drawPause(void);
void guiPreload(void);
void ingamemenuRestart(void);

void tickRetryQuit(void);
void gameLevelCompleted(void);
int joyNewBut(int pad);
void gameLevelRestart(void);
void gameLevelQuit(void);
void topmenuTick(MenuPage *page);
void playerSetControls(IgmPlayer *p);
void drawEscortCompleted(void);
void drawEscortNotCompleted(void);
void drawLastStand(void);
void drawRankingsTable(int cur);
void ingameMenutick(MenuPage *page, void *menu);
int stdMenumake(int boxes, void *menu);
void drawStoryCompleted(void);
void drawStoryNotCompleted(void);
void ingamemenuExit(int);
void challenge_pageGfx(void);
void story_pageGfx(void);
void main_pageGfx(MenuPage *page);

static void challengePageTick(void);
static void storyPageTick(void);
static void mainPageTick(MenuPage *page);
void setupcontrols_pageTick(MenuPage *page);
void setupcontrols_pageGfx(MenuPage *page);
void setup_pageTick(MenuPage *page);
void setup_pageGfx(void);
void prefs_pageTick(MenuPage *page);
void prefs_pageGfx(void);
void confirmendgame_pageTick(MenuPage *page);
void endgame_pageTick(MenuPage *page);
static void mainsetup_pageTick(MenuPage *page);
void pause_pageTick(void);
void pause_pageGfx(void);
static void scores_pageTick(void);
void scores_pageGfx(void);
void aimmode_onchange(int *val);
void crouchmode_onchange(int *val);
void lookahead_onchange(int *val);
void invlook_onchange(int *val);
void config_onchange(u16 *val);
void autoaim_onchange(int *val);
void wpchange_onchange(int *val);
void vibration_onchange(int *val);
void vibmode_onchange(int *val);

/* The y offset of a menu row below the first one: EU spaces those rows two lines apart. */
#ifdef VERSION_EU
#define MENU_ITEM_GAP_Y 2
#else
#define MENU_ITEM_GAP_Y 0
#endif

#ifdef VERSION_US_1_1
static const char igmFmtOneTime[];
static const char igmFmtPercentExact[];
static const char igmFmtPercent[];
static const char igmNone[];
static const char igmFmtAward[];
static const char igmUnarmed[];
static const char igmFailed[];
static const char igmNoTime[];
#else
static const char igmFmtTimes[];
static const char igmFmtPercentExact[];
static const char igmFmtPercent[];
static const char igmFmtAward[];
#endif

/* A menu label is a string table id, or the text itself in us-1.1, which has no language table. */
#ifdef VERSION_US_1_1
#define MENU_TEXT(id, text) ((int)(text))
#else
#define MENU_TEXT(id, text) (id)
#endif

#ifdef VERSION_US_1_1
/** Titles of the ten pause menu tabs. */
char *topmenus[10] __attribute__((section(".data"))) = {
    "STATISTICS", "P# LOSSES", "P# KILLS", "SCORES", "STORY",
    "CHALLENGE", "PAUSE", "SETUP", "END GAME", "AWARDS"
};
#else
/** String ids of the titles of the ten pause menu tabs. */
s16 topmenus[10] __attribute__((section(".data"))) = {
    1034, 1035, 1036, 1037, 1038,
    1039, 1040, 1041, 1042, 1043
};
#endif

#ifdef VERSION_US_1_1
/** Title prompt of a finished results menu. */
const char igmPressStart[] = "PRESS START";
/** Submenu hint of the custom controls page. */
const char igmCancel[] = "^3 Cancel";
/** Submenu hint of the control setup page with the custom layout. */
const char igmBackEdit[] = "^3 Back  ^2 Edit";
/** Submenu hint of the other pages. */
const char igmBack[] = "^3 Back";
/** Prints a number. */
const char igmFmtD[] = "%d";
#endif

GVDisp disp_analogstick[3] __attribute__((section(".data"))) = {
    { 0, MENU_TEXT(0x419, "Left Analog Stick") },
    { 1, MENU_TEXT(0x41a, "Right Analog Stick") },
    { 0, 0 }
};
/**
 * Value names of the bindable buttons.
 *
 * @invariant Entry values index gc_buttons.
 */
GVDisp disp_buttons[15] __attribute__((section(".data"))) = {
    { 0, MENU_TEXT(0x41b, "Up directional button") },
    { 1, MENU_TEXT(0x41c, "Down directional button") },
    { 2, MENU_TEXT(0x41d, "Left directional button") },
    { 3, MENU_TEXT(0x41e, "Right directional button") },
    { 4, MENU_TEXT(0x4d4, "^3") },
    { 5, MENU_TEXT(0x4d5, "^2") },
    { 6, MENU_TEXT(0x4d6, "^4") },
    { 7, MENU_TEXT(0x4d7, "^1") },
    { 8, MENU_TEXT(0x4d8, "L1") },
    { 9, MENU_TEXT(0x4d9, "L2") },
    { 0xa, MENU_TEXT(0x4da, "R1") },
    { 0xb, MENU_TEXT(0x4db, "R2") },
    { 0xc, MENU_TEXT(0x4dc, "L3") },
    { 0xd, MENU_TEXT(0x4dd, "R3") },
    { 0, 0 }
};
/** Pad button mask of each disp_buttons value, ending with -1. */
int gc_buttons[15] __attribute__((section(".data"))) = {
    0x1000, 0x4000, 0x8000, 0x2000,
    0x10, 0x40, 0x80, 0x20,
    4, 1, 8, 2,
    0x200, 0x400, -1
};
/** Raw ControlList header of the custom controls page: counts, origin and scroll state. */
u16 controls_list[8] __attribute__((section(".data"))) = {
    0x13, 3, 0xfd66, 0x44, 0, 0, 0, 0
};
/**
 * Rows of the custom controls page, ending with the accept item.
 *
 * @invariant controlOnChange relies on controlsorder matching this row order.
 */
ControlItem controlsmenu_items[19] __attribute__((section(".data"))) = {
    { MENU_TEXT(0x41f, "Run"), 0, 0, 0xf, 0, 0, { 0x8000, 0x10, 0, 0 } },
    { MENU_TEXT(0x420, "Turn"), 0, 0, 0x10, 0, 0, { 0xf, 0x11, 0, 0 } },
    { MENU_TEXT(0x421, "Side step"), 0, 0, 0x11, 0, 0, { 0x10, 0x12, 0, 0 } },
    { MENU_TEXT(0x422, "Look"), 0, 0, 0x12, 0, 0, { 0x11, 1, 0, 0 } },
    { MENU_TEXT(0x423, "Run (Aiming)"), 0, 0, 1, 0, 0, { 0x12, 2, 0, 0 } },
    { MENU_TEXT(0x424, "Turn (Aiming)"), 0, 0, 2, 0, 0, { 1, 3, 0, 0 } },
    { MENU_TEXT(0x425, "Side step (Aiming)"), 0, 0, 3, 0, 0, { 2, 4, 0, 0 } },
    { MENU_TEXT(0x426, "Look (Aiming)"), 0, 0, 4, 0, 0, { 3, 9, 0, 0 } },
    { MENU_TEXT(0x427, "Aim"), 0, 0, 9, 0, 0, { 4, 0xa, 0, 0 } },
    { MENU_TEXT(0x428, "Zoom In"), 0, 0, 0xa, 0, 0, { 9, 0xb, 0, 0 } },
    { MENU_TEXT(0x429, "Zoom Out"), 0, 0, 0xb, 0, 0, { 0xa, 5, 0, 0 } },
    { MENU_TEXT(0x42a, "Fire"), 0, 0, 5, 0, 0, { 0xb, 6, 0, 0 } },
    { MENU_TEXT(0x42b, "Alternate Fire"), 0, 0, 6, 0, 0, { 5, 7, 0, 0 } },
    { MENU_TEXT(0x42c, "Manual Reload"), 0, 0, 7, 0, 0, { 6, 8, 0, 0 } },
    { MENU_TEXT(0x42d, "Crouch"), 0, 0, 8, 0, 0, { 7, 0xc, 0, 0 } },
    { MENU_TEXT(0x42e, "Activate"), 0, 0, 0xc, 0, 0, { 8, 0xd, 0, 0 } },
    { MENU_TEXT(0x42f, "Prev. Weapon"), 0, 0, 0xd, 0, 0, { 0xc, 0xe, 0, 0 } },
    { MENU_TEXT(0x430, "Next Weapon"), 0, 0, 0xe, 0, 0, { 0xd, 0x8000, 0, 0 } },
    { MENU_TEXT(0x431, "Accept Changes"), 0, 0, 0x8000, 1, (GameVar *)setup_page, { 0xe, 0xf, 0, 0 } }
};
/** Binding index in PscControls of each custom control variable. */
int controlsorder[18] __attribute__((section(".data"))) = {
    0xa, 0xd, 0xb, 0xc,
    0xe, 0x11, 0xf, 0x10,
    4, 5, 6, 0,
    1, 3, 7, 2,
    9, 8
};
/** Menu header of the custom controls page, passed to the menu builder. */
int controls_menu[4] __attribute__((section(".data"))) = {
    1, 0, 0, 0
};
/** List block of the custom controls menu, pointing at controls_list. */
ControlItem i0200[1] __attribute__((section(".data"))) = {
    { 0, 0, 0, 0, 2, (GameVar *)controls_list, { 0, 0, 0, 0 } }
};
/** Custom controls page. */
IgmItem setupcontrols_page[1] __attribute__((section(".data"))) = {
    { (void (*)(MenuPage *))setupcontrols_pageTick, (void (*)(MenuPage *))setupcontrols_pageGfx, 0xf, 0 }
};

/* Player whose pause menu is open. */
int pauseplayer __attribute__((section(".sbss"))) = 0;
/* Menu state of each player. */
IgmParms igmparms[4] __attribute__((section(".bss"))) = { { 0 } };
/* Bindings saved when each player opens the custom controls page. */
SavedControls savecustomcontrols[4] __attribute__((section(".bss"))) = { { { 0 } } };
/* One menu variable per entry of the custom controls page. */
GameVar gv_controls[18] __attribute__((section(".bss"))) = { { 0 } };


/**
 * Switches tabs of the pause menu from the pad.
 *
 * @behavior Buttons 0x8000 and 0x2000 step left and right over the 10 tabs, skipping hidden ones,
 *   and play sound 140 on a change. Also advances the tab timer.
 * @param page Menu page being ticked, unused.
 */
void topmenuTick(MenuPage *page) {
    IgmParms *menu = &igmparms[*currentplayer];
    int tab = menu->cur;
    int previous;

    menu->tabTimer += (u16)tickframesi;
    if (joyNewBut(*currentplayer) & 0x8000) {
        menu->tabTimer = 0;
        previous = menu->cur;
        do {
            if (--tab < 0) {
                tab = 9;
            }
        } while (((int)menu->tabMask >> tab) & 1);
        ((IgmFront *)front)->flags &= ~0x10;
    } else if (joyNewBut(*currentplayer) & 0x2000) {
        menu->tabTimer = 0;
        previous = menu->cur;
        do {
            if (++tab >= 10) {
                tab = 0;
            }
        } while (((int)menu->tabMask >> tab) & 1);
        ((IgmFront *)front)->flags &= ~0x20;
    } else {
        previous = menu->cur;
    }
    if (previous != tab) {
        soundStart(140, 0);
        menu->cur = tab;
    }
}


void guiDrawImage(int image, float x, float y, u32 colour);
void menuitemHighlight(MenuPage *page);
#ifdef VERSION_US_1_1

#define TAB_TITLE topmenus[cur]
#define START_MASK 0x800008
#else
#define TAB_TITLE languages[cur_language][topmenus[cur]]
#define START_MASK 0x400008
#endif

/**
 * Draws the title bar of the pause menu for the current player.
 *
 * @behavior Prints the tab title with the player number filled in, or a press start prompt, then
 *   either a back hint inside a submenu or arrows to the other tabs.
 * @param page Menu page whose selected item is highlighted.
 */
void topmenuGfx(MenuPage *page) {
    IgmParms *menu = &igmparms[*currentplayer];
    int font = textSelect(ilinkGetNumLocalPlayers() >= 2);
    const char *title;
    int y, width;
    int cur = menu->cur;
    if (cur == 1 || cur == 2) {
#ifdef VERSION_US_1_1
        TAB_TITLE[1] = '1' + *currentplayer;
#else
        int i;
        for (i = 0; TAB_TITLE[i]; i++) {
            if (TAB_TITLE[i] == '#') {
                TAB_TITLE[i] = '1' + *currentplayer;
                break;
            }
        }
#endif
    }
    title = TAB_TITLE;
    if (!menu->pauseDelay && (*(u32 *)&menu->flags & START_MASK) == START_MASK) {
#ifdef VERSION_US_1_1
        title = igmPressStart;
#else
        title = languages[cur_language][1044];
#endif
    }
    width = textWidth(title);
    y = window.y0 + (window.ywide ? 8 : 26);
    textOutline(window.x0 + (window.w - width) / 2, y, title, 0x7f0080, 0x180080);
    if (menu->pauseDelay > 0) {
        y += (fontflags & 1) ? curfont->h >> 1 : curfont->h;
        if (menu->items[menu->cur] == setupcontrols_page) {
#ifdef VERSION_US_1_1
            title = igmCancel;
#else
            title = languages[cur_language][1045];
#endif
        } else if (menu->items[menu->cur] == setup_page && !((IgmPlayer *)currentplayer)->prefs->preset) {
#ifdef VERSION_US_1_1
            title = igmBackEdit;
#else
            title = languages[cur_language][1046];
#endif
        } else {
#ifdef VERSION_US_1_1
            title = igmBack;
#else
            title = languages[cur_language][1047];
#endif
        }
        textSelect(1);
        width = textWidth(title);
        textOutline(window.x0 + (window.w - width) / 2, y, title, 0x50505080, 100);
    } else {
        u32 colour = (tickframenum & 0x20) ? 0x7f0080 : 0x7f0040;
        int tab;
        y += (((fontflags & 1) ? curfont->h >> 1 : curfont->h) - 8) / 2;
        tab = menu->cur;
        do {
            if (--tab < 0) tab = 9;
        } while (((int)menu->tabMask >> tab) & 1);
        if (tab != menu->cur) {
            {
#ifdef VERSION_US_1_1
                int x = window.xc - window.w / 3 - 16;
                guiDrawImage(20, x, y, colour);
                x = window.xc + window.w / 3;
#else
                int x = window.xc - window.w / 3 - 28;
                guiDrawImage(20, x, y, colour);
                x = window.xc + window.w / 3 + 12;
#endif
                guiDrawImage(21, x, y, colour);
            }
        }
    }
    textSelect(font);
    menuitemHighlight(page);
}
#undef TAB_TITLE
#undef START_MASK

/**
 * Queues a submenu under a player's current tab.
 *
 * @behavior Sets it pending, plays sound 140 and raises the menu depth.
 * @param player Player index, 0 through 3.
 * @param item Page to show.
 */
void inPage(int player, IgmItem *item) {
    IgmParms *p = &igmparms[player];
    p->pending[p->cur] = item;
    soundStart(140, 0);
    p->pauseDelay++;
}

/**
 * Queues the page to go back to under a player's current tab.
 *
 * @behavior Sets it pending, plays sound 142 and lowers the menu depth.
 * @param player Player index, 0 through 3.
 * @param item Page to return to.
 */
void outPage(int player, IgmItem *item) {
    IgmParms *p = &igmparms[player];
    p->pending[p->cur] = item;
    soundStart(142, 0);
    p->pauseDelay--;
}


ControlItem *menuitem(void *menu, u16 id);
ControlList *isinlist(void *menu, u16 id);
void gvSetValue(GameVar *var, int value);

/**
 * Handles the pad on a list of menu items.
 *
 * @behavior Moves the cursor past disabled items, scrolls the list, changes the value of a slider
 *   with the pad, and on buttons 0x40 and 0x10 opens a submenu or goes back.
 * @param page Page holding the id of the selected item. Nothing happens when it is 0.
 * @param menu Menu that owns the items.
 */
void ingameMenutick(MenuPage *page, void *menu) {
    ControlItem *item;
    ControlList *list;
    int dir;
    if (!page->curbox) return;
    item = menuitem(menu, page->curbox);
    if (!item) return;
    for (dir = 0; dir < 4; dir++) {
        if ((((IgmFront *)front)->flags & (4 << dir)) && item->dir[dir]) {
            do {
                page->curbox = item->dir[dir];
                item = menuitem(menu, page->curbox);
            } while ((item->flags & 0x40) && item->dir[dir]);
            soundStart(140, 0);
            ((IgmFront *)front)->flags &= ~0x3c;
            break;
        }
    }
    list = isinlist(menu, page->curbox);
    if (list) {
        u8 *cursor = list->cursor;
        ControlItem *items = list->items;
        int idx = item - items;
        int diff = idx - cursor[*front];
        if (diff < 0) {
            cursor[*front] = idx >= 0 ? idx : 0;
        } else if (diff >= list->height) {
            cursor[*front] = idx - (u8)list->height + 1;
        }
        if (idx >= list->count - 1) {
            cursor[*front] = (u8)list->count - (u8)list->height;
        }
    }
    if ((((IgmFront *)front)->flags & 0x30) && (item->flags & 4)) {
        if (!(item->flags & 0x40)) {
            int step = ((IgmFront *)front)->repeat_timer;
            if (item->var->flags & 2) step *= 655;
            step >>= 5;
            if (step) {
                soundStart(141, 0);
                gvSetValue(item->var, item->var->value + step);
                return;
            }
        } else {
            soundStart(142, 0);
        }
        ((IgmFront *)front)->flags &= ~0x3c;
        joyClearAll(*currentplayer);
    }
    if ((joyNewBut(*currentplayer) & 0x40) && (item->flags & 1)) {
        if (item->title == 0x8000) outPage(*currentplayer, (IgmItem *)item->var);
        else inPage(*currentplayer, (IgmItem *)item->var);
        joyClearAll(*currentplayer);
        return;
    }
    if (!(joyNewBut(*currentplayer) & 0x10)) return;
    {
        ControlItem *back = menuitem(menu, 0x8000);
        if (!back) return;
        outPage(*currentplayer, (IgmItem *)back->var);
        joyClearAll(*currentplayer);
    }
}


/**
 * One row of the in game scoreboard.
 *
 * @behavior drawRankingsTable fills one per character or team and bubbleSort orders pointers to
 *   them from the highest score down.
 * @invariant `score` is the sort key: a kill count on tabs 1 and 2, or the team score on tab 3.
 * @invariant `chr` is the character shown, on tab 3 the first one found on the team. It MUST NOT be
 *   null in a drawn row.
 */
typedef struct {
    /** Points shown in the row. */
    int score;
    /** Character shown in the row. */
    RankChr *chr;
} IgmRankEntry;



char *vafmt(const char *, ...);
int teamGetScore(int team);
void bubbleSort(IgmRankEntry *, IgmRankEntry **, int);
void guiHGradient(int, int, int, int, u32, int, int);
const char *gameGetTeamName(int);
char *gameFormatBagTagTime(int);
#define RANK_HEIGHT ((fontflags & 1) ? curfont->h >> 1 : curfont->h)

/**
 * Draws a scoreboard of characters or teams, best first.
 *
 * @behavior Tab 1 counts each character's kills of this player, tab 2 this player's kills of each,
 *   both skipping zeros, and tab 3 ranks scores. Shows at most 8 rows, 10 in eu, fewer with
 *   several players, keeping this player's tab 3 row in view. Tab 3 has one row for each team that
 *   chrinfo names. Versions other than us-1.1 give equal scores the same rank number. Selects a
 *   font by player count and restores the previous one.
 * @param cur Tab being shown, 1 through 3.
 * @note Quirk: register pins and inline statements remain in the two fill loops. Plain C changes
 *   the order of the pointer add and score store of the tab 3 loop, and merges the two kill lookups
 *   of the other loop into one load.
 */
void drawRankingsTable(int cur) {
    IgmRankEntry entries[108];
    IgmRankEntry *order[18];
    u8 seen[109];
    int limit, font;
    RankChr *me = (RankChr *)((Prop *)currentplayer[96])->door;
    int mine, left, right;
    RankChr *chr;
    int cell, i, rank, remaining, y;
#ifdef VERSION_US_1_1
    register int count asm("$19");
#else
    register int count asm("$21");
#endif
    int width;
    const char *text;
    u32 fg, bg;

    if (cur == 3) {
        memset(seen, 0, sizeof(seen));
        i = 0;
        count = 0;
        if (lvnumplayers + numactivechars > 0) do {
            int team = chrinfo[i].team;
            if (!seen[team]) {
                int points;
                int offset;
                RankChr *players;
                register IgmRankEntry *row asm("$4");
                RankChr **slot;
                seen[team] = 1;
                points = teamGetScore(team);
                offset = count * sizeof(IgmRankEntry);
                players = chrinfo;
                __asm__("addu %0,%2,%3\n\taddiu %1,%2,4" : "=&r"(row), "=r"(slot) : "r"(entries), "r"(offset), "r"(players));
                __asm__("" : : "r"(slot));
                row->score = points;
                slot = (RankChr **)((u8 *)slot + offset);
                __asm__("sw %1,0(%2)" : "=m"(entries) : "r"(&players[i]), "r"(slot));
                count++;
            }
        } while (++i < lvnumplayers + numactivechars);
    } else {
        i = 0;
        if (lvnumplayers + numactivechars > 0) for (;;) {
            int stride = sizeof(RankChr);
            int offset;
            RankChr *player;
            int mode;
            offset = i * stride;
            player = (RankChr *)(offset + (u8 *)chrinfo);
            mode = cur;
            if (mode != 1) {
                int side = cur;
                if (side == 2) count = me->kills[i];
                else count = 0;
            } else {
                count = player->kills[*currentplayer];
                __asm__("" : : "r"(count));
            }
            entries[i].chr = player;
            entries[i].score = count;
            { register int end asm("$4") = lvnumplayers + numactivechars;  if (++i >= end) break; }
        }
        count = i;
    }
    if (count > 18) count = 18;
    bubbleSort(entries, order, count);
#ifdef VERSION_EU
    limit = 10;
    mine = -1;
    if (lvnumplayers >= 2) limit = 7;
#else
    limit = 8;
    mine = -1;
    if (lvnumplayers >= 2) limit = 6;
#endif
    if (count < limit) limit = count;
    if (cur == 3) {
        for (i = 0; i < count; i++) {
            if (order[i]->chr == me) mine = i;
        }
    }
    font = textSelect(ilinkGetNumLocalPlayers() >= 2);
    width = ilinkGetNumLocalPlayers() <= 2 ? 320 : 246;
    left = window.xc - ((u32)width >> 1);
    right = left + width + 8;
    y = window.y0 + (window.ywide ? 20 : 38) + (10 >> window.ywide);
    for (i = 0, remaining = limit; remaining && i < count; i++) {
        chr = order[i]->chr;
        if ((cur == 1 || cur == 2) && order[i]->score == 0) continue;
        if (i < mine && remaining == 1) continue;
        if (remaining == 1 && i > limit - 1) y += 4 >> window.ywide;
        guiHGradient(left, y, right, y + RANK_HEIGHT, chr->colour, 80, 16);
        if (chr->chrnum == me->chrnum) {
            if (cur == 1 || cur == 2 || order[i]->score < 0 || (remaining == 1 && i > limit - 1)) {
                fg = 0x7f1e1e80;
                bg = 80;
            } else {
                fg = 0x40787880;
                bg = 0x5080;
            }
        } else {
            fg = 0x7f7f7f80;
            bg = 80;
        }
        rank = i;
#ifndef VERSION_US_1_1
        while (rank > 0 && order[rank - 1]->score == order[i]->score) rank--;
#endif
        text = vafmt(igmFmtD, rank + 1);
        textOutline(left - textWidth(text) - 8, y, text, fg, bg);
        if ((curgameparms.flags & 1) && cur == 3) text = gameGetTeamName(chr->team);
        else text = chr->name;
        textOutline(left + 4, y, text, fg, bg);
        if (curgameparms.gametype == 1 && cur != 2 && cur != 1) text = gameFormatBagTagTime(order[i]->score);
        else text = vafmt(igmFmtD, order[i]->score);
        fontflags |= 2;
        cell = textWidth(text) + 4;
        textOutline(right - cell, y, text, fg, bg);
        fontflags &= ~2;
        y += RANK_HEIGHT + (2 >> window.ywide);
        remaining--;
    }
    textSelect(font);
}
#undef RANK_HEIGHT





/**
 * Applies a changed custom control option to the player's bindings.
 *
 * @behavior Turns the option value into a stick axis or a button mask and stores it, also in the
 *   saved profile controls while the custom layout is chosen.
 * @param var Changed variable, an entry of gv_controls.
 */
void controlOnChange(GameVar *var) {
    int control = controlsorder[var - gv_controls];
    int button;

    switch (control) {
    case 10:
    case 12:
    case 14:
    case 16:
        button = var->value ? 3 : 1;
        break;
    case 11:
    case 13:
    case 15:
    case 17:
        button = var->value ? 2 : 0;
        break;
    default:
        button = gc_buttons[var->value];
        break;
    }
    ((IgmPlayer *)currentplayer)->controls.values[control] = button;
    if (gv_config.value == 0) {
        PscConfig *config = ((IgmPlayer *)currentplayer)->prefs;
        config->controls.values[control] = button;
    }
}
/** Value names of the aim and crouch button modes. */
GVDisp disp_buttonmode[3] __attribute__((section(".data"))) = {
    { 0, MENU_TEXT(0x432, "Toggle") },
    { 1, MENU_TEXT(0x433, "Hold") },
    { 0, 0 }
};
/** Value names of the control layouts. */
GVDisp disp_config[5] __attribute__((section(".data"))) = {
    { 0, MENU_TEXT(0x434, "Custom") },
    { 1, MENU_TEXT(0x435, "Preset A") },
    { 2, MENU_TEXT(0x436, "Preset B") },
    { 3, MENU_TEXT(0x437, "Preset C") },
    { 0, 0 }
};
/** Control layout option, 0 being the custom layout. */
GameVar gv_config __attribute__((section(".data"))) = {
    0, 0, 3, 0, disp_config, (void (*)(GameVar *))config_onchange
};
/** Inverse look option. */
GameVar gv_invlook __attribute__((section(".data"))) = {
    0, 0, 1, 0, disp_yesno, (void (*)(GameVar *))invlook_onchange
};
/** Aim button mode option. */
GameVar gv_aimmode __attribute__((section(".data"))) = {
    0, 0, 1, 0, disp_buttonmode, (void (*)(GameVar *))aimmode_onchange
};
/** Crouch button mode option. */
GameVar gv_crouchmode __attribute__((section(".data"))) = {
    0, 0, 1, 0, disp_buttonmode, (void (*)(GameVar *))crouchmode_onchange
};
/** Auto lookahead option. */
GameVar gv_lookahead __attribute__((section(".data"))) = {
    0, 0, 1, 0, disp_yesno, (void (*)(GameVar *))lookahead_onchange
};
/* us-1.1 starts this menu higher. */
#ifdef VERSION_US_1_1
#define SETUP_MENU_Y 0x44
#else
#define SETUP_MENU_Y 0x58
#endif

/** Header of the control setup menu. */
SetupMenu setup_menu __attribute__((section(".data"))) = {
    6, 0xfd66, SETUP_MENU_Y
};
/** Rows of the control setup menu and its back item. */
ControlItem setupmenu_items[6] __attribute__((section(".data"))) = {
    { MENU_TEXT(0x438, "Configuration"), 0, 0, 1, 4, (GameVar *)&gv_config, { 5, 2, 0, 0 } },
    { MENU_TEXT(0x439, "Inverse Look"), 0, MENU_ITEM_GAP_Y, 2, 0x24, (GameVar *)&gv_invlook, { 1, 3, 0, 0 } },
    { MENU_TEXT(0x43a, "Aim Mode"), 0, MENU_ITEM_GAP_Y, 3, 0x24, (GameVar *)&gv_aimmode, { 2, 4, 0, 0 } },
    { MENU_TEXT(0x43b, "Crouch Mode"), 0, MENU_ITEM_GAP_Y, 4, 0x24, (GameVar *)&gv_crouchmode, { 3, 5, 0, 0 } },
    { MENU_TEXT(0x43c, "Auto Lookahead"), 0, MENU_ITEM_GAP_Y, 5, 0x24, (GameVar *)&gv_lookahead, { 4, 1, 0, 0 } },
    { 0, 0, 0, 0x8000, 1, (GameVar *)mainsetup_page, { 0, 0, 0, 0 } }
};
/** Control setup page. */
IgmItem setup_page[1] __attribute__((section(".data"))) = {
    { (void (*)(MenuPage *))setup_pageTick, (void (*)(MenuPage *))setup_pageGfx, 1, 0 }
};
/** Auto aim option. */
GameVar gv_autoaim __attribute__((section(".data"))) = {
    0, 0, 1, 0, disp_onoff, (void (*)(GameVar *))autoaim_onchange
};
/** Value names of the weapon change option. */
GVDisp disp_wpchange[4] __attribute__((section(".data"))) = {
    { 0, MENU_TEXT(0x43d, "Always") },
    { 1, MENU_TEXT(0x43e, "Never") },
    { 2, MENU_TEXT(0x43f, "Best") },
    { 0, 0 }
};
/** Weapon change option. */
GameVar gv_wpchange __attribute__((section(".data"))) = {
    0, 0, 2, 0, disp_wpchange, (void (*)(GameVar *))wpchange_onchange
};
/** Vibration option. */
GameVar gv_vibration __attribute__((section(".data"))) = {
    0, 0, 1, 0, disp_onoff, (void (*)(GameVar *))vibration_onchange
};
/** Value names of the vibration mode option. */
GVDisp disp_vibmode[5] __attribute__((section(".data"))) = {
    { 0, MENU_TEXT(0x440, "Off") },
    { 1, MENU_TEXT(0x441, "Fire") },
    { 2, MENU_TEXT(0x442, "Hit") },
    { 3, MENU_TEXT(0x443, "Fire&Hit") },
    { 0, 0 }
};
/** Vibration mode option. */
GameVar gv_vibmode __attribute__((section(".data"))) = {
    0, 1, 3, 0, disp_vibmode, (void (*)(GameVar *))vibmode_onchange
};
/** Header of the preferences menu. */
SetupMenu prefs_menu __attribute__((section(".data"))) = {
    5, 0xfd66, 0x58
};
/** Rows of the preferences menu and its back item. */
ControlItem prefsmenu_items[5] __attribute__((section(".data"))) = {
    { MENU_TEXT(0x444, "Auto Aim"), 0, 0, 1, 4, (GameVar *)&gv_autoaim, { 4, 2, 0, 0 } },
    { MENU_TEXT(0x445, "Weapon Change"), 0, MENU_ITEM_GAP_Y, 2, 0x24, (GameVar *)&gv_wpchange, { 1, 3, 0, 0 } },
    { MENU_TEXT(0x446, "Vibration"), 0, MENU_ITEM_GAP_Y, 3, 0x24, (GameVar *)&gv_vibration, { 2, 4, 0, 0 } },
    { MENU_TEXT(0x447, "Vibration mode"), 0, MENU_ITEM_GAP_Y, 4, 0x24, (GameVar *)&gv_vibmode, { 3, 1, 0, 0 } },
    { 0, 0, 0, 0x8000, 1, (GameVar *)mainsetup_page, { 0, 0, 0, 0 } }
};
/** Preferences page. */
IgmItem prefs_page[1] __attribute__((section(".data"))) = {
    { (void (*)(MenuPage *))prefs_pageTick, (void (*)(MenuPage *))prefs_pageGfx, 1, 0 }
};
/** Menu header of the end game confirmation. */
int confirmendgame_menu[4] __attribute__((section(".data"))) = {
    3, 0x6c0000, 0, 0
};
/** Cancel and confirm rows of the end game confirmation and its link to the end game page. */
ControlItem confirmendgamemenu_items[3] __attribute__((section(".data"))) = {
    { MENU_TEXT(0x448, "Cancel"), 0xff74, 0, 1, 0x10, 0, { 0, 0, 0, 2 } },
    { MENU_TEXT(0x449, "Confirm"), 0x8c, 0, 2, 0x10, 0, { 0, 0, 1, 0 } },
    { 0, 0, 0, 0x8000, 1, (GameVar *)endgame_page, { 0, 0, 0, 0 } }
};
/** End game confirmation page. */
IgmItem confirmendgame_page[1] __attribute__((section(".data"))) = {
    { (void (*)(MenuPage *))confirmendgame_pageTick, 0, 1, 0 }
};
/** Menu header of the end game page. */
int endgame_menu[4] __attribute__((section(".data"))) = {
    1, 0x6c0000, 0, 0
};
/** The single unlabelled item of the end game page. */
ControlItem endgamemenu_items[1] __attribute__((section(".data"))) = {
    { 0, 0, 0, 1, 0x10, 0, { 0, 0, 0, 0 } }
};
/** Page that ends the game. */
IgmItem endgame_page[1] __attribute__((section(".data"))) = {
    { (void (*)(MenuPage *))endgame_pageTick, 0, 0, 0 }
};

#ifdef VERSION_US_1_1
/** End game prompt when playing from the map maker. */
const char igmReturnToMapMakerText[] = "Press ^2 to return to MapMaker";
/** End game prompt. */
const char igmEndGameText[] = "Press ^2 to end game";
/** Label of the bag score statistic. */
const char igmStat1099[] = "Bag scored:";
/** Prints a count of several times. */
const char igmStatTimes[] = "%d times";
/** Label of the bag grab statistic. */
const char igmStat1102[] = "Bag grabbed:";
/** Label of the bag secure statistic. */
const char igmStat1105[] = "Bag secured:";
/** Label of the longest life statistic. */
const char igmStat1108[] = "Most kills without dying:";
/** Short label of the burst kill statistic. */
const char igmStat1109[] = "Most kills within 3 secs:";
/** Label of the burst kill statistic. */
const char igmStat1110[] = "Most kills within 3 seconds:";
/** Label of the killing spree statistic. */
const char igmStat1111[] = "Longest killing spree:";
/** Label of the accuracy statistic. */
const char igmStat1112[] = "Accuracy:";
/** Value shown when no shot was fired. */
const char igmStat1113[] = "Not available";
/** Label of the head shot statistic. */
const char igmStat1114[] = "Head shots:";
/** Heading of the awards list. */
const char igmAwardsEarned[] = "Awards Earned";
/** Heading of the most used weapon. */
const char igmFavoriteWeapon[] = "Favorite weapon";
/** Restart prompt. */
const char igmRestartText[] = "^2 Restart";
/** Challenge completed message. */
const char igmComplete[] = "Completed";
/** Message for a beaten challenge score. */
const char igmNewScore[] = "New Best Score!";
/** Label of the score just reached. */
const char igmYourScore[] = "Your Score:";
/** Label of the saved best score. */
const char igmBestScore[] = "Best Score:";
#endif
/** Challenge results page. */
static IgmItem challenge_page __attribute__((section(".data"))) = {
    (void (*)(MenuPage *))challengePageTick, (void (*)(MenuPage *))challenge_pageGfx, 1, 0
};
/** Menu header of the setup tab. */
int mainsetup_menu[4] __attribute__((section(".data"))) = {
    3, 0x440000, 0, 0
};
/** Rows of the setup tab, linking the setup and preferences pages. */
ControlItem mainsetupmenu_items[3] __attribute__((section(".data"))) = {
    { MENU_TEXT(0x45e, "Debug Menu..."), 0, 0, 1, 0x10, 0, { 3, 2, 0, 0 } },
    { MENU_TEXT(0x45f, "Setup Controls..."), 0, MENU_ITEM_GAP_Y, 2, 0x31, (GameVar *)setup_page, { 1, 3, 0, 0 } },
    { MENU_TEXT(0x460, "Preferences..."), 0, MENU_ITEM_GAP_Y, 3, 0x31, (GameVar *)prefs_page, { 2, 1, 0, 0 } }
};
/** Setup tab page. */
IgmItem mainsetup_page[1] __attribute__((section(".data"))) = {
    { (void (*)(MenuPage *))mainsetup_pageTick, 0, 2, 0 }
};
/** Pause tab page. */
IgmItem pause_page[1] __attribute__((section(".data"))) = {
    { (void (*)(MenuPage *))pause_pageTick, (void (*)(MenuPage *))pause_pageGfx, 1, 0 }
};
/** Story tab page. */
static IgmItem story_page __attribute__((section(".data"))) = {
    (void (*)(MenuPage *))storyPageTick, (void (*)(MenuPage *))story_pageGfx, 1, 0
};
/** Scores tab page. */
IgmItem scores_page[1] __attribute__((section(".data"))) = {
    { (void (*)(MenuPage *))scores_pageTick, (void (*)(MenuPage *))scores_pageGfx, 1, 0 }
};
/** Front end page that hosts the in game menu. */
static IgmItem main_page __attribute__((section(".data"))) = {
    mainPageTick, main_pageGfx, 0, 0
};
#ifdef VERSION_US_1_1
/** Pause tab message. */
const char igmPauseText[] = "Game Paused";
/** Story level completed heading. */
const char igmLevelCompleted[] = "Level Completed";
/** Message for a beaten level time. */
const char igmNewBestTime[] = "New Best Time!";
/** Label of the time just reached. */
const char igmYourTime[] = "Your Time:";
/** Label of the saved best time. */
const char igmBestTime[] = "Best Time:";
/** Story briefing of the ankh level. */
const char igmBriefingAnkh[] = "Find the Cultist's ankh\nand return it to the shrine.";
/** Story briefing of the gang files level. */
const char igmBriefingGangFiles[] = "Seize the gang's files as evidence\nand get back to the alley.";
/** Story briefing of the cyborg plans level. */
const char igmBriefingCyborgPlans[] = "Get the cyborg's plans and\nreturn to the ventilation ducts.";
/** Story briefing of the cursed artifact level. */
const char igmBriefingCursedArtifact[] = "Find the cursed artifact and\nbring it back for deeper research.";
/** Story briefing of the jewels level. */
const char igmBriefingJewels[] = "Reclaim the case of stolen jewels\nand get back out of the plant.";
/** Story briefing of the cyberbrain level. */
const char igmBriefingCyberbrain[] = "Recover the hostage cyberbrain and\nproceed to the beam up coodinates.";
/** Story briefing of the remains level. */
const char igmBriefingRemains[] = "Return the murderer's remains to the\ngallows to end the mansion's curse.";
/** Story briefing of the ransom level. */
const char igmBriefingRansom[] = "Make the ransom pickup and proceed\nto the waterside rendezvous point.";
/** Story briefing of the duty free level. */
const char igmBriefingDutyFree[] = "Grab your duty free goods\nand board the Yareel Express!";
#endif









/**
 * A menu draw box built on the stack for one row of the custom controls page.
 *
 * @behavior setupcontrols_pageGfx fills it with makebox, sets the item and passes it to
 *   drawMenuitem.
 * @invariant `fields` is the 16 byte box header that makebox writes: position, size, id, flags and
 *   draw function.
 * @invariant `item` is the menu item drawn. It MUST NOT be null.
 * @invariant `flags` is the text slot of the box despite its name. It is set to 0 so drawMenuitem
 *   draws no label of its own.
 */
typedef struct {
    /** Box header written by makebox. */
    int fields[4];
    /** Menu item to draw. */
    ControlItem *item;
    /** Text slot of the box, set to 0. */
    int flags;
} ControlBox;
void guiDrawBox(int x0, int y0, int x1, int y1, u32 colour, int flag);
void makebox(ControlBox *box, s16 x, s16 y, s16 w, s16 h, u16 id, u8 flags, void (*gfx)(void *));
void drawMenuitem(void *box);
void dlFillRectangle(int x0, int y0, int x1, int y1, u32 colour);

#ifdef VERSION_US_1_1
/**
 * Binds the custom control menu items to the player's current bindings.
 *
 * @behavior Rebuilds one variable per control item with its value, range, display and change
 *   handler.
 */
static inline void setupControlItems(void) {
#else
/**
 * Binds the custom control menu items to the player's current bindings.
 *
 * @behavior Rebuilds one variable per control item with its value, range, display and change
 *   handler, then sets the visible row count from the screen mode.
 */
void customcontrols_makemenu(void) {
#endif
    ControlItem *item;
    int i = 0;
    for (item = controlsmenu_items; item->title != 0x8000; item++) {
        if (item->title) {
            int control, button, j;
            item->flags = 4;
            item->var = &gv_controls[i];
            memset(&gv_controls[i], 0, sizeof(GameVar));
            control = controlsorder[i];
            button = ((IgmPlayer *)currentplayer)->controls.values[control];
            switch (control) {
            case 10: case 11: case 12: case 13:
            case 14: case 15: case 16: case 17:
                if ((unsigned int)button < 2) gv_controls[i].value = 0;
                else gv_controls[i].value = 1;
                gv_controls[i].display = disp_analogstick;
                gv_controls[i].max = 1;
                break;
            default: {
                int *buttons = gc_buttons;
                for (j = 0; buttons[j] >= 0 && buttons[j] != button; j++) {
                }
                gv_controls[i].value = j;
                gv_controls[i].display = disp_buttons;
                gv_controls[i].max = 13;
            }
            }
            gv_controls[i].onChange = controlOnChange;
            i++;
        }
    }
#ifndef VERSION_US_1_1
#ifdef VERSION_EU
    controls_list[1] = window.ywide ? 3 : 6;
#else
    controls_list[1] = window.ywide ? 3 : 5;
#endif
#endif
}

/**
 * Draws the visible rows of the custom controls page.
 *
 * @behavior Draws each row with its label and value and highlights the selected one. Versions
 *   other than us-1.1 rebind the items first.
 * @param page Page holding the id of the selected item.
 */
void setupcontrols_pageGfx(MenuPage *page) {
    int font = textSelect(1);
    ControlBox box;
    ControlItem *item;
    int x, y, width, height, i;
#ifndef VERSION_US_1_1
    customcontrols_makemenu();
#endif
    item = &controlsmenu_items[((ControlList *)controls_list)->cursor[*front]];
    x = window.x0 + ((window.w >= 500 ? 128 : 24) >> window.xwide);
    y = window.y0 + ((s16)controls_list[3] >> window.ywide);
    width = window.w - 2 * ((window.w >= 500 ? 128 : 24) >> window.xwide);
    height = 2 * ((fontflags & 1) ? curfont->h >> 1 : curfont->h);
    for (i = 0; i < controls_list[1]; i++, item++) {
#ifdef VERSION_US_1_1
        int fg, bg, label;
#else
        int fg, label;
#endif
        int colour = item->title == page->curbox ? 0x5040 : 0x2840;
        dlFillRectangle(x, y, x + width - 1, y + height - 1, colour);
        if (item->title == page->curbox) {
            guiDrawBox(x, y, x + width - 1, y + height - 1, ((u32)flashalpha << 24) | 0x808080, 0);
            highlightitem[*front] = item;
        } else {
            highlightitem[*front] = 0;
        }
#ifdef VERSION_US_1_1
        bg = menuitem_bgcol;
        fg = item->title == page->curbox ? 0x40787880 : menuitem_fgcol;
        colour = 0x5080;
        if (item->title == page->curbox) bg = colour;
#else
        fg = item->title == page->curbox ? 0x40787880 : menuitem_fgcol;
        colour = item->title == page->curbox ? 0x5080 : menuitem_bgcol;
#endif
        label = item->label;
#ifndef VERSION_US_1_1
        if (label < 1246) {
            textOutline(x + 4, y + 1, languages[cur_language][label], fg, colour);
        } else {
            textOutline(x + 4, y + 1, (const char *)label, fg, colour);
        }
#else
        textOutline(x + 4, y + 1, (const char *)label, fg, bg);
#endif
        if (item->flags & 4) {
            int *var = (int *)item->var;
            var[7] = x + width - 32;
            var[8] = -width + 36;
            var[9] = 12;
        }
        makebox(&box, x - window.x0, y - window.y0 + ((fontflags & 1) ? curfont->h >> 1 : curfont->h) - 1, 0, 0, 0, 0, 0);
        box.item = item;
        box.flags = 0;
        drawMenuitem(&box);
        y += height + 1;
    }
    textSelect(font);
}

/**
 * Handles input on the custom controls page.
 *
 * @behavior Rebinds the items, blocks value changes unless the custom layout is chosen, restores
 *   the saved bindings on button 0x10 in the custom layout, and ticks the menu.
 * @param page Page being ticked.
 */
void setupcontrols_pageTick(MenuPage *page) {
#ifdef VERSION_US_1_1
    setupControlItems();
#else
    customcontrols_makemenu();
#endif
    if (((IgmPlayer *)currentplayer)->prefs->preset != 0) {
        ((IgmFront *)front)->flags &= ~0x30;
    } else if (joyNewBut(*currentplayer) & 0x10) {
        *(SavedControls *)&((IgmPlayer *)currentplayer)->controls = savecustomcontrols[*currentplayer];
        *(SavedControls *)&((IgmPlayer *)currentplayer)->prefs->controls = savecustomcontrols[*currentplayer];
    }
#ifdef VERSION_US_1_1
    controls_list[1] = window.ywide ? 3 : 5;
#endif
    ingameMenutick(page, controls_menu);
}
/**
 * Applies the aim mode option.
 *
 * @behavior Sets bit 0x2 of the player's control flags when the value is 0, else clears it.
 * @param val New option value, 0 or 1.
 */
void aimmode_onchange(int *val) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    p->prefs->flags &= ~2;
    if (*val == 0) {
        p->prefs->flags |= 2;
    }
}

/**
 * Applies the crouch mode option.
 *
 * @behavior Sets bit 0x4 of the player's control flags when the value is 0, else clears it.
 * @param val New option value, 0 or 1.
 */
void crouchmode_onchange(int *val) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    p->prefs->flags &= ~4;
    if (*val == 0) {
        p->prefs->flags |= 4;
    }
}

/**
 * Applies the look ahead option.
 *
 * @behavior Sets bit 0x8 of the player's control flags when the value is nonzero, else clears it.
 * @param val New option value.
 */
void lookahead_onchange(int *val) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    p->prefs->flags &= ~8;
    if (*val != 0) {
        p->prefs->flags |= 8;
    }
}

/**
 * Applies the inverted look option.
 *
 * @behavior Sets bit 0x1 of the player's control flags when the value is nonzero, else clears it.
 * @param val New option value.
 */
void invlook_onchange(int *val) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    p->prefs->flags &= ~1;
    if (*val != 0) {
        p->prefs->flags |= 1;
    }
}
/**
 * Applies a new control layout choice.
 *
 * @behavior Stores it in the player's controls and calls playerSetControls.
 * @param val Layout number.
 */
void config_onchange(u16 *val) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    p->prefs->preset = *val;
    playerSetControls(p);
}
/**
 * Loads the control option variables from the current player.
 *
 * @behavior Sets the aim, crouch, look ahead, inverted look and layout variables.
 */
void setup_vars(void) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    int c1 = p->prefs->flags;
    u16 c0 = p->prefs->preset;
    gv_aimmode.value = (((u16)c1 >> 1) ^ 1) & 1;
    gv_crouchmode.value = (((u16)c1 >> 2) ^ 1) & 1;
    gv_lookahead.value = ((u16)c1 >> 3) & 1;
    gv_invlook.value = c1 & 1;
    gv_config.value = c0;
}
/**
 * Keeps the control options current while the page draws.
 *
 * @behavior Calls setup_vars.
 */
void setup_pageGfx(void) {
    setup_vars();
}




/**
 * Handles input on the control setup page.
 *
 * @behavior Reloads the variables, opens the custom controls page on button 0x40 when the custom
 *   layout is chosen, sizes the sliders for split screen and ticks the menu.
 * @param page Page being ticked.
 */
void setup_pageTick(MenuPage *page) {
    int *fields = (int *)page;
    int step;

    setup_vars();
    if ((joyNewBut(*currentplayer) & 0x40) && page->curbox == 1 && gv_config.value == 0) {
        inPage(*currentplayer, setupcontrols_page);
        savecustomcontrols[*currentplayer] = *(SavedControls *)&((IgmPlayer *)currentplayer)->prefs->controls;
    }
    setup_menu.scale = (window.w >= 500 ? 128 : 24) << window.xwide;
    if (ilinkGetNumLocalPlayers() >= 3) {
        step = 16 >> window.xwide;
        gv_config.step = step;
        gv_invlook.step = step;
        gv_aimmode.step = step;
        gv_crouchmode.step = step;
        gv_lookahead.step = step;
    }
    ingameMenutick(page, &setup_menu);
    fields[3] += stdMenumake(fields[2], &setup_menu);
}
/**
 * Applies the auto aim option.
 *
 * @behavior Sets bit 0x80 of the player's control flags when the value is nonzero, else clears
 *   it.
 * @param val New option value.
 */
void autoaim_onchange(int *val) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    p->prefs->flags &= ~0x80;
    if (*val != 0) {
        p->prefs->flags |= 0x80;
    }
}

/**
 * Applies the weapon change option.
 *
 * @behavior Stores the value in the player's controls.
 * @param val New option value.
 */
void wpchange_onchange(int *val) {
    ((int *)((IgmPlayer *)currentplayer)->prefs)[22] = *val;
}

/**
 * Applies the vibration option.
 *
 * @behavior Sets bit 0x10 of the player's control flags when the value is nonzero, else clears
 *   it.
 * @param val New option value.
 */
void vibration_onchange(int *val) {
    if (*val != 0) {
        ((IgmPlayer *)currentplayer)->prefs->flags |= 0x10;
    } else {
        ((IgmPlayer *)currentplayer)->prefs->flags &= ~0x10;
    }
}
/**
 * Applies the vibration mode option.
 *
 * @behavior Encodes 0 through 3 as none, 0x40, 0x20 or 0x60 in the player's control flags. Other
 *   values store none.
 * @param val New option value, 0 through 3.
 */
void vibmode_onchange(int *val) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    u16 c = p->prefs->flags & ~0x60;
    p->prefs->flags = c;
    {
        u16 bits = c;
        switch (*val) {
        case 0:
            break;
        case 1:
            bits |= 0x40;
            break;
        case 2:
            bits |= 0x20;
            break;
        case 3:
            bits |= 0x60;
            break;
        }
        ((IgmPlayer *)currentplayer)->prefs->flags = bits;
    }
}
/**
 * Loads the preference variables from the current player.
 *
 * @behavior Sets the auto aim, weapon change, vibration and vibration mode variables.
 */
void prefs_vars(void) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    int c1 = p->prefs->flags;
    gv_autoaim.value = (c1 >> 7) & 1;
    gv_wpchange.value = ((int *)p->prefs)[22];
    gv_vibration.value = (c1 >> 4) & 1;
    switch (c1 & 0x60) {
    case 0x40:
        gv_vibmode.value = 1;
        break;
    case 0x20:
        gv_vibmode.value = 2;
        break;
    case 0x60:
        gv_vibmode.value = 3;
        break;
    default:
        gv_vibmode.value = 0;
        break;
    }
}
/**
 * Keeps the preferences current while the page draws.
 *
 * @behavior Calls prefs_vars.
 */
void prefs_pageGfx(void) {
    prefs_vars();
}



/**
 * Handles input on the preferences page.
 *
 * @behavior Reloads the variables, disables the vibration mode item while vibration is off, sizes
 *   the sliders for split screen and ticks the menu.
 * @param page Page being ticked.
 */
void prefs_pageTick(MenuPage *page) {
    int *fields = (int *)page;
    int step;

    prefs_vars();
    prefs_menu.scale = (window.w >= 500 ? 128 : 24) << window.xwide;
    prefsmenu_items[3].flags = (prefsmenu_items[3].flags & 0xffbf) | ((((IgmPlayer *)currentplayer)->prefs->flags & 0x10) ? 0 : 0x40);
    if (window.xwide != 0) {
        step = 16 >> window.xwide;
        gv_autoaim.step = step;
        gv_wpchange.step = step;
        gv_vibration.step = step;
        gv_vibmode.step = step;
    }
    ingameMenutick(page, &prefs_menu);
    fields[3] = stdMenumake(fields[2], &prefs_menu);
}


/**
 * Handles the end game confirmation page.
 *
 * @behavior On button 0x40, item 1 closes this player's menu and item 2 closes every menu, marks
 *   the level failed and completes it. Without it, ticks the menu.
 * @param page Page being ticked.
 */
void confirmendgame_pageTick(MenuPage *page) {
    int *fields = (int *)page;

    if (joyNewBut(*currentplayer) & 0x40) {
        if (page->curbox == 1) {
            ingamemenuExit(*front);
            return;
        }
        if (page->curbox == 2) {
            int player;

            pauseplayer = -1;
            for (player = 0; player < lvnumplayers; player++) {
                ingamemenuExit(player);
            }
            curgameparms.flags |= 0x20000000;
            gameLevelCompleted();
            return;
        }
    } else {
        int *menu = confirmendgame_menu;

        ingameMenutick(page, menu);
        fields[3] += stdMenumake(fields[2], menu);
    }
}





/**
 * Handles the end game page.
 *
 * @behavior Titles the item for a normal or map maker game. Button 0x40 returns a map maker test
 *   by ending the level, else opens the confirmation page.
 * @param page Page being ticked.
 */
void endgame_pageTick(MenuPage *page) {
    int *fields = (int *)page;
    const char **label = (const char **)&endgamemenu_items[0].label;
    const char *title;

    if (curgameparms.flags & 0x40000) {
#ifdef VERSION_US_1_1
        title = igmReturnToMapMakerText;
#else
        title = languages[cur_language][447];
#endif
    } else {
#ifdef VERSION_US_1_1
        title = igmEndGameText;
#else
        title = languages[cur_language][446];
#endif
    }
    *label = title;

    if (joyNewBut(*currentplayer) & 0x40) {
        if (curgameparms.flags & 0x40000) {
            pauseplayer = -1;
            gamestate = 4;
            igmparms[0].flags |= 6;
        } else {
            inPage(*currentplayer, confirmendgame_page);
        }
    } else {
        int *menu = endgame_menu;

        ingameMenutick(page, menu);
        fields[3] += stdMenumake(fields[2], menu);
    }
}
int statsGetNumAwards(int player);
int statsGetAward(int player, int index);
float statsGetStat(int stat, int player);
char *vafmt(const char *fmt, ...);

void statsCalc(void);
#ifdef VERSION_US_1_1











#define STAT_TEXT(index) igmStat##index
#define STAT_TIMES(stat, label, fmt) vafmt(fmt, (int)statsGetStat(stat, *currentplayer))
#define STAT_PERCENT igmFmtPercent
#define STAT_NONE igmNone
#else
#define STAT_TEXT(index) languages[cur_language][index]
#define STAT_TIMES(stat, label, fmt) vafmt(igmFmtTimes, (int)statsGetStat(stat, *currentplayer), languages[cur_language][label])
#define STAT_PERCENT igmFmtPercent
#define STAT_NONE languages[cur_language][1115]
#endif
#define STAT_PERCENT_EXACT igmFmtPercentExact

/**
 * Draws the current player's match statistics.
 *
 * @behavior Calls statsCalc, then lists three counts that depend on game type 2 or not, the
 *   accuracy (stat 10) and the head shot share (stat 18), each as a whole percentage. An accuracy
 *   that truncates to 0 is printed with STAT_PERCENT_EXACT. Either line reads as unavailable while
 *   its gating stat (8 or 13) is below 1. Selects a font by player count and restores the previous
 *   one.
 */
void drawStats(void) {
    int font = textSelect(ilinkGetNumLocalPlayers() >= 2);
    int left = window.x0 + (ilinkGetNumLocalPlayers() >= 3 ? 14 : 120);
    int right = window.x1 - (ilinkGetNumLocalPlayers() >= 3 ? 10 : 120);
    int gap = 12;
    int y;
    const char *text;
    float percent;
    int accuracy;
    int headShots;
    if (!window.ywide) gap = 18;
    y = window.y0 + (window.ywide ? 20 : 38);
    y += window.ywide ? 3 : gap;
    statsCalc();
    if (curgameparms.gametype == 2) {
        y += gap;
        textOutline(left, y, STAT_TEXT(1099), 0x7f7f7f80, 80);
        if ((int)statsGetStat(39, *currentplayer) == 1)
            text = STAT_TIMES(39, 1100, igmFmtOneTime);
        else
            text = STAT_TIMES(39, 1101, igmStatTimes);
        textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
        y += gap;
        textOutline(left, y, STAT_TEXT(1102), 0x7f7f7f80, 80);
        if ((int)statsGetStat(37, *currentplayer) == 1)
            text = STAT_TIMES(37, 1103, igmFmtOneTime);
        else
            text = STAT_TIMES(37, 1104, igmStatTimes);
        textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
        y += gap;
        textOutline(left, y, STAT_TEXT(1105), 0x7f7f7f80, 80);
        if ((int)statsGetStat(38, *currentplayer) == 1)
            text = STAT_TIMES(38, 1106, igmFmtOneTime);
        else
            text = STAT_TIMES(38, 1107, igmStatTimes);
        textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
    } else {
        y += gap;
        textOutline(left, y, STAT_TEXT(1108), 0x7f7f7f80, 80);
        text = vafmt(igmFmtD, (int)statsGetStat(5, *currentplayer));
        textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
        y += gap;
        text = ilinkGetNumLocalPlayers() >= 3 ? STAT_TEXT(1109) : STAT_TEXT(1110);
        textOutline(left, y, text, 0x7f7f7f80, 80);
        text = vafmt(igmFmtD, (int)statsGetStat(6, *currentplayer));
        textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
        y += gap;
        textOutline(left, y, STAT_TEXT(1111), 0x7f7f7f80, 80);
        text = vafmt(igmFmtD, (int)statsGetStat(7, *currentplayer));
        textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
    }
    y += gap;
    percent = statsGetStat(10, *currentplayer) * 100.0f;
    textOutline(left, y, STAT_TEXT(1112), 0x7f7f7f80, 80);
    accuracy = (int)percent;
    if (statsGetStat(8, *currentplayer) >= 1.0f) {
        if (accuracy == 0)
            text = vafmt(STAT_PERCENT_EXACT, percent);
        else
            text = vafmt(STAT_PERCENT, accuracy);
    } else {
        text = STAT_TEXT(1113);
    }
    textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
    y += gap;
    headShots = (int)(statsGetStat(18, *currentplayer) * 100.0f);
    textOutline(left, y, STAT_TEXT(1114), 0x7f7f7f80, 80);
    if (statsGetStat(13, *currentplayer) >= 1.0f)
        text = vafmt(STAT_PERCENT, headShots);
    else
        text = STAT_NONE;
    textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
    textSelect(font);
}
#undef STAT_TEXT
#undef STAT_TIMES
#undef STAT_PERCENT
#undef STAT_NONE
#undef STAT_PERCENT_EXACT
#ifdef VERSION_US_1_1
#define AWARD_FORMAT igmFmtAward
/**
 * The gun combo table as the awards tab sees it, one entry per weapon combination.
 *
 * @behavior drawAwards indexes it with stat 43 and reads only the name.
 * @invariant `fields` holds the three values before the name, the rank and the left and right gun
 *   of the combo. They are not read here.
 * @invariant `name` is the weapon name string.
 */
extern struct { int fields[3]; const char *name; } guncombos[];
#else
#define AWARD_FORMAT igmFmtAward
/**
 * The gun combo table as the awards tab sees it, one entry per weapon combination.
 *
 * @behavior drawAwards indexes it with stat 43 and reads only the name.
 * @invariant `fields` holds the three values before the name, the rank and the left and right gun
 *   of the combo. They are not read here.
 * @invariant `name` is the language table index of the weapon name.
 */
extern struct { short fields[3]; short name; } guncombos[];
#endif

/**
 * Draws the current player's awards and most used weapon.
 *
 * @behavior Centers each award text and the weapon of stat 43, or a none line when that is 0.
 */
void drawAwards(void) {
    int gap, heading;
    int font = textSelect(ilinkGetNumLocalPlayers() >= 2);
    int x, y, offset, i;
    const char *text;
    x = window.x0 + window.w / 2;
    heading = window.ywide ? 10 : 18;
    gap = window.ywide ? 10 : 16;
    offset = window.ywide ? heading + 3 : heading * 2;
    y = window.y0 + (window.ywide ? 20 : 38);
    switch (statsGetNumAwards(*currentplayer)) {
    case 2: offset -= window.ywide ? 4 : 5; break;
    case 3: offset -= window.ywide ? 6 : 10; break;
    case 4: offset -= window.ywide ? 8 : 15; break;
    }
    y += offset;
#ifdef VERSION_US_1_1
    text = igmAwardsEarned;
#else
    text = languages[cur_language][1133];
#endif
    textOutline(x - textWidth(text) / 2, y, text, 0x40787880, 0x5080);
    y += heading;
    for (i = 0; i < 3; i++) {
        if (statsGetAward(*currentplayer, i)) {
            text = vafmt(AWARD_FORMAT, (const char *)statsGetAward(*currentplayer, i));
            textOutline(x - textWidth(text) / 2, y, text, 0x7f7f7f80, 0x50);
            y += gap;
        }
    }
    y += heading;
#ifdef VERSION_US_1_1
    text = igmFavoriteWeapon;
#else
    text = languages[cur_language][1116];
#endif
    textOutline(x - textWidth(text) / 2, y, text, 0x40787880, 0x5080);
    y += heading;
    if (statsGetStat(43, *currentplayer) != 0.0f) {
        if (statsGetStat(43, *currentplayer) == 33.0f) {
#ifdef VERSION_US_1_1
            text = fixedgunname;
#else
            text = languages[cur_language][fixedgunname];
#endif
        } else {
#ifdef VERSION_US_1_1
            text = vafmt(AWARD_FORMAT, guncombos[(int)statsGetStat(43, *currentplayer)].name);
#else
            text = vafmt(AWARD_FORMAT, languages[cur_language][guncombos[(int)statsGetStat(43, *currentplayer)].name]);
#endif
        }
    } else {
#ifdef VERSION_US_1_1
        text = igmUnarmed;
#else
        text = languages[cur_language][1117];
#endif
    }
    textOutline(x - textWidth(text) / 2, y, text, 0x7f7f7f80, 0x50);
    textSelect(font);
}

#undef AWARD_FORMAT

/**
 * Draws the quit and restart prompts.
 *
 * @behavior Prints the two lines centered in the menu colors.
 * @param y Top of the first line in pixels.
 */
void drawRetryQuit(int y) {
    int gap;
    int previousFont = textSelect(window.ywide ? 1 : 2);
    const char *message;
    int width;

#ifdef VERSION_US_1_1
    message = igmQuitText;
#else
    message = languages[cur_language][445];
#endif
    width = textWidth(message);
    textOutline(window.xc - width / 2, y, message, menuitem_fgcol, menuitem_bgcol);
    gap = 2 >> window.ywide;
    y += ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) + gap;
#ifdef VERSION_US_1_1
    message = igmRestartText;
#else
    message = languages[cur_language][444];
#endif
    width = textWidth(message);
    textOutline(window.xc - width / 2, y, message, menuitem_fgcol, menuitem_bgcol);
    textSelect(previousFont);
}
/**
 * Restarts or quits a finished level on player 1's input.
 *
 * @behavior While gamestate is 4, button 0x40 of pad 0 restarts and 0x10 quits.
 */
void tickRetryQuit(void) {
    if (gamestate == 4) {
        if (joyNewBut(0) & 0x40) {
            gameLevelRestart();
        } else if (joyNewBut(0) & 0x10) {
            gameLevelQuit();
        }
    }
}


IgmChallenge *challengeGetSetup(void);
int challengeGetScore(void);
const char *challengeFormatScore(int challenge, int score);
void challengeGetDisplayFailed(const char **label, const char **value, const char **message);
IgmStats *statsGetPlayer(int player);
void guiDrawFormattedText(const char *, int, int, int, u32, u32);

#ifdef VERSION_US_1_1

#define CHALLENGE_TEXT(field) ((const char *)setup->field)
#define IGM_TEXT(index, english) (english)
#else
#define CHALLENGE_TEXT(field) languages[cur_language][(s16)setup->field]
#define IGM_TEXT(index, english) languages[cur_language][index]
#endif
#define IGM_HEIGHT ((fontflags & 1) ? curfont->h >> 1 : curfont->h)

/**
 * Draws the challenge page of the pause menu.
 *
 * @behavior In play shows the title and description. Afterwards shows the result, the new or
 *   current score or the failure message, the best score and the retry prompts.
 */
void challenge_pageGfx(void) {
    const char *label, *value, *message;
    int font = textSelect(2);
    IgmChallenge *setup = challengeGetSetup();
    int base = window.y0;
    int heading, middle, best, y;
    const char *text;
    u32 colour, scoreColour;

    textSelect(2);
#ifdef VERSION_EU
    heading = base + 64;
    middle = base + 128;
#else
    heading = base + 56;
    middle = base + 112;
#endif
    if (gamestate == 3) {
        textOutline(window.xc - textWidth(CHALLENGE_TEXT(title)) / 2, middle - 30,
                    CHALLENGE_TEXT(title), 0x40787880, 0x5080);
        guiDrawFormattedText(CHALLENGE_TEXT(description), 0, middle, 1, menuitem_fgcol, menuitem_bgcol);
    } else {
        best = middle + 16;
        textOutline(window.xc - textWidth(CHALLENGE_TEXT(title)) / 2, heading,
                    CHALLENGE_TEXT(title), 0x40787880, 0x5080);
        colour = (curgameparms.flags & 0x10000000) ? 0x40787880 : 0x7f202080;
        text = (curgameparms.flags & 0x10000000) ? IGM_TEXT(461, igmComplete) : IGM_TEXT(462, igmFailed);
        textOutline(window.xc - textWidth(text) / 2, heading + IGM_HEIGHT, text, colour, 64);
        if (curgameparms.flags & 0x40000000) {
            textSelect(1);
            text = IGM_TEXT(465, igmNewScore);
            y = middle - IGM_HEIGHT + 5;
            colour = (tickframenum & 0x20) ? 0x7f7f7f80 : menuitem_fgcol;
            scoreColour = (tickframenum & 0x20) ? 0x7f7f7f80 : 0x40787880;
            textOutline(window.xc - textWidth(text) / 2, y, text, colour, menuitem_bgcol);
            y += 1 + IGM_HEIGHT;
            textSelect(2);
            text = challengeFormatScore(curgameparms.challenge, challengeGetScore());
            textOutline(window.xc - textWidth(text) / 2, y, text, scoreColour, 0x5080);
        } else {
            label = 0;
            value = 0;
            message = 0;
            if (curgameparms.flags & 0x10000000) {
                label = IGM_TEXT(463, igmYourScore);
                value = challengeFormatScore(curgameparms.challenge, challengeGetScore());
            } else {
                challengeGetDisplayFailed(&label, &value, &message);
            }
            if (message) {
                colour = menuitem_fgcol;
                textSelect(2);
                y = middle - 16;
                textOutline(window.xc - textWidth(message) / 2, y, message, colour, menuitem_bgcol);
            } else if (label && value) {
                y = middle - 16;
                textSelect(1);
                colour = menuitem_fgcol;
                textOutline(window.xc - textWidth(label) / 2, y, label, colour, menuitem_bgcol);
                y += 1 + IGM_HEIGHT;
                textSelect(2);
                textOutline(window.xc - textWidth(value) / 2, y, value, 0x40787880, 0x5080);
            }
        }
        if (!(curgameparms.flags & 0x40000000)) {
            y = best;
            textSelect(1);
            text = IGM_TEXT(464, igmBestScore);
            textOutline(window.xc - textWidth(text) / 2, y, text, menuitem_fgcol, menuitem_bgcol);
            y += 1 + IGM_HEIGHT;
            textSelect(2);
            if (!statsGetPlayer(0)->challenges[curgameparms.challenge].played)
                text = IGM_TEXT(440, igmNoTime);
            else
                text = challengeFormatScore(curgameparms.challenge, statsGetPlayer(0)->challenges[curgameparms.challenge].score);
            textOutline(window.xc - textWidth(text) / 2, y, text, 0x40787880, 0x5080);
        }
        drawRetryQuit(window.ywide ? window.y1 - 30 : window.y1 - 56);
    }
    textSelect(font);
}
#undef IGM_HEIGHT
#undef CHALLENGE_TEXT

/**
 * Handles input on the challenge page.
 *
 * @behavior Calls tickRetryQuit.
 */
static void challengePageTick(void) {
    tickRetryQuit();
}

/**
 * Handles input on the main setup page.
 *
 * @behavior Ticks the setup menu and scrolls it.
 * @param page Page being ticked.
 */
static void mainsetup_pageTick(MenuPage *page) {
    int *p = (int *)page;
    int *m = mainsetup_menu;
    ingameMenutick(page, m);
    p[3] += stdMenumake(p[2], m);
}
/**
 * Draws the paused notice in the middle of the screen.
 *
 * @behavior Prints it in a font sized for the number of local players.
 */
void drawPause(void) {
    int font = textSelect(ilinkGetNumLocalPlayers() > 1 ? 0 : 2);
#ifdef VERSION_US_1_1
    const char *message = igmPauseText;
#else
    const char *message = languages[cur_language][1121];
#endif
    int width = textWidth(message);
    textOutline(window.xc - width / 2, window.yc - 10, message, 0x40787880, 0x5080);
    textSelect(font);
}
/**
 * Draws the pause page.
 *
 * @behavior Calls drawPause.
 */
void pause_pageGfx(void) {
    drawPause();
}

/**
 * Takes no input on the pause page.
 *
 * @behavior Does nothing.
 */
void pause_pageTick(void) {
}



char *gameFormatTime(int t);


DscStats *statsGet(void);

/**
 * Draws the story result of a completed level.
 *
 * @behavior Shows the time taken, marked as a new best for this player or followed by the saved
 *   best for the difficulty, solo or co-op.
 */
void drawStoryCompleted(void) {
    int sel;
    int font;
    int frame;
    int y0;
    int y;
    const char *text;
    int width;
    u32 colour;
    int best;
    sel = ilinkGetNumLocalPlayers() > 1 ? 0 : 2;
    ilinkGetNumLocalPlayers();
    font = textSelect(sel);
    frame = gameframe;
    y0 = window.y0 + (window.ywide ? 20 : 38);
    y = window.ywide ? y0 + 9 : y0 + 14;
    text = IGM_TEXT(450, igmLevelCompleted);
    width = textWidth(text);
    textOutline(window.xc - width / 2, y, text, 0x40787880, 0x5080);
    y += ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) + (window.ywide ? 2 : 16);
    colour = menuitem_fgcol;
    textSelect(1);
    if (curgameparms.flags & (0x40000000 << *front)) {
        y += ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) + 1;
        text = IGM_TEXT(454, igmNewBestTime);
        colour = (tickframenum & 0x20) ? 0x7f7f7f80 : 0x50505080;
    } else {
        text = IGM_TEXT(452, igmYourTime);
    }
    width = textWidth(text);
    textOutline(window.xc - width / 2, y, text, colour, 0x50);
    y += ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) + 1;
    textSelect(sel);
    text = gameFormatTime(frame);
    width = textWidth(text);
    textOutline(window.xc - width / 2, y, text, 0x40787880, 0x5080);
    y += ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) + (window.ywide ? 2 : 10);
    if (!(curgameparms.flags & (0x40000000 << *front))) {
        if (lvnumplayers == 1) {
            best = statsGet()->levels[lvlevelnum].solo[curgameparms.difficulty];
        } else {
            best = statsGet()->levels[lvlevelnum].coop[curgameparms.difficulty];
        }
        textSelect(1);
        text = IGM_TEXT(453, igmBestTime);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, menuitem_fgcol, 0x50);
        y += ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) + 1;
        textSelect(sel);
        text = gameFormatTime(best);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, 0x40787880, 0x5080);
    }
    textSelect(font);
}
#ifdef VERSION_US_1_1









#define STORY_BRIEFING(index, english) (english)
#else
#define STORY_BRIEFING(index, english) (languages[cur_language][index])
#endif

/**
 * Gets the mission briefing of the current story level.
 *
 * @behavior Selects by level number. No side effects.
 * @return The briefing text, or null for a level with none.
 */
const char *StoryGetBriefing(void) {
    const char *briefing = 0;

    switch (lvlevelnum) {
    case 23:
        briefing = STORY_BRIEFING(1122, igmBriefingAnkh);
        break;
    case 21:
        briefing = STORY_BRIEFING(1123, igmBriefingGangFiles);
        break;
    case 14:
        briefing = STORY_BRIEFING(1124, igmBriefingCyborgPlans);
        break;
    case 2:
        briefing = STORY_BRIEFING(1125, igmBriefingCursedArtifact);
        break;
    case 5:
        briefing = STORY_BRIEFING(1126, igmBriefingJewels);
        break;
    case 9:
        briefing = STORY_BRIEFING(1127, igmBriefingCyberbrain);
        break;
    case 8:
        briefing = STORY_BRIEFING(1128, igmBriefingRemains);
        break;
    case 24:
        briefing = STORY_BRIEFING(1129, igmBriefingRansom);
        break;
    case 27:
        briefing = STORY_BRIEFING(1130, igmBriefingDutyFree);
        break;
    }
    return briefing;
}
#undef STORY_BRIEFING
#ifdef VERSION_US_1_1
/** Heading of the story briefing. */
const char igmMissionBriefing[] = "Mission briefing";
/** Label of the running level time. */
const char igmYourTimeSoFar[] = "Your time so far:";
/** Story failed message. */
const char igmStoryGameOver[] = "Game Over";
/** Waiting message of a player who is done. */
const char igmAwaitingPlayers[] = "Awaiting other players";
/** Escort result when the defenders win. */
const char igmEscortWin[] = "DEFENDERS Win!";
/** Escort result when the defenders lose. */
const char igmEscortLose[] = "DEFENDERS Lose!";
/** Escort failure message. */
const char igmEscortDied[] = "Escortee died";
/** Last stand heading. */
const char igmLastStandObjective[] = "LastStand Objective";
/** Last stand text of the zombie level. */
const char igmLastStandDoomed[] = "You are doomed. Fight the zombie onslaught\nfor as long as you can. Your bravery will\nset the score.";
/** Last stand text of the base defence. */
const char igmLastStandDefend[] = "Defend bases for as long as possible.\nGame ends when all bases are destroyed.";
/** Last stand over message. */
const char igmGameOver[] = "GAME OVER";
#endif
char *gameFormatBagTagTime(int t);

/**
 * Draws the story page while a level is unfinished or lost.
 *
 * @behavior A living player in play sees the briefing and the time so far. Otherwise shows game
 *   over, with retry prompts for player 1 after a failure and a waiting line for others. Selects
 *   fonts and restores the previous one. Drawing the time sets fontflags bit 1 and then clears it.
 * @hazard The level MUST have a briefing while in play, or null text is drawn.
 */
void drawStoryNotCompleted(void) {
    int sel;
    int split;
    int font;
    int y0;
    int y;
    const char *text;
    int width;
    sel = ilinkGetNumLocalPlayers() > 1 ? 0 : 2;
    split = ilinkGetNumLocalPlayers() > 1;
    font = textSelect(sel);
    y0 = window.y0 + (window.ywide ? 20 : 38);
    y = window.ywide ? y0 + 10 : y0 + 20;
    if (gamestate == 3 && ((IgmPlayer *)currentplayer)->moveState != 4) {
        text = IGM_TEXT(448, igmMissionBriefing);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, 0x40787880, 0x5080);
        y += ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) + (window.ywide ? 2 : 16);
        guiDrawFormattedText(StoryGetBriefing(), 0, y, split, menuitem_fgcol, menuitem_bgcol);
        y += window.ywide ? 28 : 48;
        textSelect(1);
        text = IGM_TEXT(449, igmYourTimeSoFar);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, menuitem_fgcol, 0x50);
        y += ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) + 1;
        textSelect(sel);
        text = gameFormatBagTagTime(gameframe);
        fontflags |= 2;
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, 0x40787880, 0x5080);
        fontflags &= ~2;
    } else {
        text = IGM_TEXT(451, igmStoryGameOver);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, 0x7f202080, 0x50);
        y += window.ywide ? 2 : 16;
        if (*currentplayer == 0 && (curgameparms.flags & 0x20000000)) {
            drawRetryQuit(window.ywide ? window.y1 - 30 : window.y1 - 56);
        } else {
            text = IGM_TEXT(422, igmAwaitingPlayers);
            textSelect(split);
            width = textWidth(text);
            textOutline(window.xc - width / 2, window.y1 - 30, text, menuitem_fgcol, menuitem_bgcol);
        }
    }
    textSelect(font);
}
/**
 * Draws the story page.
 *
 * @behavior Calls drawStoryCompleted for a living player of a completed level, else
 *   drawStoryNotCompleted.
 */
void story_pageGfx(void) {
    if ((curgameparms.flags & 0x10000000) && ((IgmPlayer *)currentplayer)->moveState != 4) {
        drawStoryCompleted();
    } else {
        drawStoryNotCompleted();
    }
}
/**
 * Fails a story level when its players are dead and handles the retry input.
 *
 * @behavior Sets the failed flag and completes the level once the first two players, or the only
 *   one, are dead. After that, player 1 restarts with button 0x40 or quits with 0x10.
 */
static void storyPageTick(void) {
    int p1done = (players[0].moveState == 4);
    int p2done = (lvnumplayers >= 2) ? (players[1].moveState == 4) : 1;
    if (p1done && p2done && !(curgameparms.flags & 0x20000000)) {
        curgameparms.flags |= 0x20000000;
        gameLevelCompleted();
    } else if (*currentplayer == 0 && (curgameparms.flags & 0x20000000)) {
        if (joyNewBut(0) & 0x40) {
            gameLevelRestart();
        } else if (joyNewBut(0) & 0x10) {
            gameLevelQuit();
        }
    }
}




/**
 * Draws the result of an escort level.
 *
 * @behavior Shows the win or loss line, a line when the escort died, and the retry prompts for
 *   player 1.
 */
void drawEscortCompleted(void) {
    int sel;
    int font;
    int y0;
    int y;
    const char *text;
    u32 colour;
    u32 outline;
    int width;
    sel = ilinkGetNumLocalPlayers() > 1 ? 0 : 2;
    ilinkGetNumLocalPlayers();
    font = textSelect(sel);
    y0 = window.y0 + (window.ywide ? 20 : 38);
    y = window.ywide ? y0 + 5 : y0 + 10;
    if (curgameparms.flags & 0x10000000) {
#ifdef VERSION_US_1_1
        text = igmEscortWin;
        colour = 0x40787880;
        outline = 0x5080;
    } else {
        text = igmEscortLose;
        colour = 0x7f202080;
        outline = 0x50;
#else
        colour = 0x40787880;
        outline = 0x5080;
        text = languages[cur_language][455];
    } else {
        colour = 0x7f202080;
        outline = 0x50;
        text = languages[cur_language][456];
#endif
    }
    width = textWidth(text);
    textOutline(window.xc - width / 2, y, text, colour, outline);
    y += (window.ywide ? 2 : 16) + (curfont->h >> (fontflags & 1));
    if (!(curgameparms.flags & 0x10000000) && escort[0]->scale <= 0.0f) {
        text = IGM_TEXT(458, igmEscortDied);
        textSelect(1);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, menuitem_fgcol, menuitem_bgcol);
        y += (fontflags & 1) ? (curfont->h >> 1) : curfont->h;
    }
    if (*currentplayer == 0) {
        drawRetryQuit(window.ywide ? window.y1 - 30 : window.y1 - 56);
    }
    textSelect(font);
}
/**
 * Draws nothing for an unfinished escort level.
 *
 * @behavior Does nothing.
 */
void drawEscortNotCompleted(void) {
}


/**
 * Draws the Last Stand page.
 *
 * @behavior In play shows the objective. Afterwards shows game over, the player's kills and the
 *   retry prompts for player 1.
 * @note Leaves its own font selected.
 */
void drawLastStand(void) {
    int y0;
    int y;
    const char *text;
    int width;
    textSelect(2);
    y0 = window.y0 + (window.ywide ? 20 : 38);
    y = window.ywide ? y0 + 7 : y0 + 14;
    if (gamestate == 3) {
        text = IGM_TEXT(459, igmLastStandObjective);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, 0x40787880, 0x5080);
        y += ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) + (window.ywide ? 4 : 16);
        text = (lvlevelnum == 8) ? IGM_TEXT(1131, igmLastStandDoomed) : IGM_TEXT(1132, igmLastStandDefend);
        guiDrawFormattedText(text, 0, y, 1, menuitem_fgcol, menuitem_bgcol);
    } else {
        text = IGM_TEXT(460, igmGameOver);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, 0x7f202080, 0x50);
        y += ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) + (window.ywide ? 4 : 16);
        textSelect(1);
        text = IGM_TEXT(463, igmYourScore);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, menuitem_fgcol, menuitem_bgcol);
        y += ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) + 1;
        textSelect(2);
        text = vafmt(igmFmtD, ((CnChr *)((IgmPlayer *)currentplayer)->prop->door)->score);
        fontflags |= 2;
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, 0x40787880, 0x5080);
        fontflags &= ~2;
        if (*currentplayer == 0) {
            drawRetryQuit(window.ywide ? window.y1 - 30 : window.y1 - 56);
        }
    }
}
/**
 * Draws the scores page for the game type.
 *
 * @behavior Game type 4 draws the escort page, 6 the Last Stand page and any other the rankings
 *   of the current tab.
 */
void scores_pageGfx(void) {
    IgmParms *p = &igmparms[*currentplayer];
    int gt = curgameparms.gametype;
    if (gt == 4) {
        if (gamestate == 4) {
            drawEscortCompleted();
        } else {
            drawEscortNotCompleted();
        }
    } else if (gt == 6) {
        drawLastStand();
    } else {
        drawRankingsTable(p->cur);
    }
}
/**
 * Handles input on the scores page.
 *
 * @behavior In escort and Last Stand, player 1 gets tickRetryQuit.
 */
static void scores_pageTick(void) {
    int gt = curgameparms.gametype;
    if ((gt == 4 || gt == 6) && !(*currentplayer)) {
        tickRetryQuit();
    }
}
int dlSetBlend(int mode);
int dlSetDitherMatrix(int mode);
void drawStats(void);
void drawAwards(void);
void topmenuGfx(MenuPage *page);

/**
 * Draws the whole in game menu of the current player.
 *
 * @behavior Dims the screen when paused or finished, then draws either the waiting prompt or the
 *   title bar, the statistics, awards or ranking tabs and the current item.
 * @param page Menu page being drawn.
 */
void main_pageGfx(MenuPage *page) {
    IgmParms *parms = &igmparms[*currentplayer];
    IgmItem *item;

#ifdef VERSION_US_1_1
    dlSetBlend(2);
#else
    dlSetBlend(1);
#endif
    menuitemHighlight(page);
    if (pauseplayer >= 0 || (parms->flags & 4)) {
        int dither = dlSetDitherMatrix(1);

        dlFillRectangle(window.x0, window.y0, window.x1, window.y1, 0x40);
        dlSetDitherMatrix(dither);
    }
    if (gamestate >= 5) {
        return;
    }
    if (parms->flags & 2) {
#ifdef VERSION_US_1_1
        const char *message = igmAwaitingPlayers;
#else
        const char *message = languages[cur_language][422];
#endif
        int font = textSelect(1);
        int width;

        if (pauseplayer >= 0) {
            drawPause();
        }
        width = textWidth(message);
        textOutline(window.xc - width / 2, window.y1 - 30, message,
                    menuitem_fgcol, menuitem_bgcol);
        textSelect(font);
        return;
    }

    topmenuGfx(page);
    switch (parms->cur) {
    case 0:
        drawStats();
        break;
    case 9:
        drawAwards();
        break;
    case 1:
    case 2:
        drawRankingsTable(parms->cur);
        break;
    }
    item = parms->items[parms->cur];
    if (item != 0) {
        if (item->draw != 0) {
            item->draw(page);
        }
        if (item->drawAfter != 0) {
            item->drawAfter(page);
        }
    }
}
/**
 * Runs the in game menu of the current player each frame.
 *
 * @behavior Applies queued pages and tab changes, ticks the tab bar and the current page, and
 *   closes the menu on its exit buttons.
 * @param page Menu page being ticked.
 */
static void mainPageTick(MenuPage *page) {
    IgmParms *p = &igmparms[*currentplayer];
    if (gamestate < 5) {
        if (p->pending[p->cur] != 0) {
            p->items[p->cur] = p->pending[p->cur];
            p->pending[p->cur] = 0;
            page->curbox = p->items[p->cur]->title;
        }
        if (p->prev != p->cur) {
            if (p->items[p->cur] != 0) {
                page->curbox = p->items[p->cur]->title;
            }
            p->prev = p->cur;
        }
        if (!(p->flags & 2)) {
            if (p->pauseDelay == 0) {
                topmenuTick(page);
            }
            if (p->items[p->cur] != 0 && p->items[p->cur]->tick != 0) {
                p->items[p->cur]->tick(page);
            }
        }
        if (!(p->flags & 4) && p->pauseDelay == 0 && gamestate == 3 && (joyNewBut(*currentplayer) & 0x910)) {
            if (!((joyNewBut(*currentplayer) & 0x10) && (p->flags & 2))) {
                ingamemenuExit(*front);
            }
        } else if (p->pauseDelay == 0 && (joyNewBut(*currentplayer) & 0x800) && (p->flags & 8)) {
            ingamemenuExit(*front);
        }
    }
}

/**
 * Loads the images the in game menu needs.
 *
 * @behavior Calls guiPreload.
 */
void ingamemenuPreload(void) {
    guiPreload();
}

/**
 * Resets the in game menu for a new level.
 *
 * @behavior Restarts the GUI, sets the item colors and fonts, clears all four menu states and the
 *   pausing player.
 */
void ingamemenuRestart(void) {
    guiRestart();
    menuitem_fgcol = 0x64646480;
    menuitem_bgcol = 0x40;
    menuitem_normalfont = (ilinkGetNumLocalPlayers() > 1) ? 1 : 2;
    menuitem_bigfont = (ilinkGetNumLocalPlayers() > 1) ? 2 : 2;
    memset(igmparms, 0, sizeof(igmparms));
    pauseplayer = -1;
}
/**
 * Resets the in game menu and flags its first setup item.
 *
 * @behavior Sets bits 0x240 of that item and calls ingamemenuRestart.
 */
void ingamemenuReset(void) {
    mainsetupmenu_items[0].flags |= 0x240;
    ingamemenuRestart();
}
int gameModeDisplayRank(void);

/**
 * Chooses the tabs of a player's menu and the one it opens on.
 *
 * @behavior Hides tabs by game type, challenge and level state, marks a finished player and
 *   whether the menu may be closed, and picks the starting tab.
 * @param player Player index, 0 through 3.
 */
void ingamemenuRoot(int player) {
    IgmParms *p = &igmparms[player];
    p->tabMask = 64;
    p->flags &= 3;
    if (gamestate != 4) p->tabMask |= 512;
    if (curgameparms.gametype == 6 || curgameparms.gametype == 7 || (curgameparms.flags & 32)) {
        p->tabMask |= 2;
        p->tabMask |= 4;
        p->tabMask |= 512;
        if (curgameparms.flags & 32) p->tabMask |= 1;
    }
    if (!gameModeDisplayRank()) p->tabMask |= 8;
    if (curgameparms.flags & 32) {
        switch (curgameparms.challenge) {
        case 0: case 1: case 2: case 3: case 4: case 5:
        case 8: case 9: case 10: case 11:
        case 15: case 16: case 17: case 25: case 26:
            p->tabMask |= 8;
            break;
        }
    }
    if (curgameparms.gametype != 7) p->tabMask |= 16;
    if (!(curgameparms.flags & 32)) p->tabMask |= 32;
    if (gamestate == 4) p->flags |= 4;
    if (curgameparms.gametype == 7 && players[player].moveState == 4) p->flags |= 4;
    if (p->flags & 4) {
        p->tabMask |= 128;
        p->tabMask |= 256;
        if (curgameparms.gametype == 1 || (curgameparms.flags & 32)) p->tabMask |= 512;
        switch (curgameparms.gametype) {
        case 4: break;
        case 6: break;
        case 7:
            if (curgameparms.flags & 0x10000000) p->flags |= 8;
            break;
        case 1: case 2: case 3: case 5:
            p->flags |= 8;
            break;
        }
        if (curgameparms.flags & 32) p->flags &= ~8;
    }
    if (curgameparms.flags & 0x40000) {
        p->cur = 8;
        p->tabMask |= 0x20f;
    } else if (curgameparms.gametype == 0) {
        p->cur = 7;
    } else if (lvnumplayers >= 2 && player == pauseplayer) {
        p->cur = 6;
    } else if ((curgameparms.flags & 32) && gamestate >= 4) {
        p->cur = 5;
    } else if (curgameparms.gametype == 7 && gamestate >= 4) {
        p->cur = 4;
    } else {
        p->cur = 3;
        while ((p->tabMask >> p->cur) & 1) p->cur++;
    }
    p->prev = 10;
}
/* Short format strings, defined after their users: the code addresses them absolutely, not through gp. */
#ifdef VERSION_US_1_1
/** Prints a count of exactly one time. */
static const char igmFmtOneTime[] = "%d time";
/** Prints a percentage with two decimals. */
static const char igmFmtPercentExact[] = "%.2f$";
/** Prints a whole percentage. */
static const char igmFmtPercent[] = "%d$";
/** Value shown when there is nothing to report. */
static const char igmNone[] = "None";
/** Prints an award or weapon name. */
static const char igmFmtAward[] = "%s";
/** Shown when no weapon was used. */
static const char igmUnarmed[] = "Unarmed";
/** Quit prompt. */
const char igmQuitText[] = "^3 Quit";
/** Challenge failed message. */
static const char igmFailed[] = "Failed";
/** Best score of a challenge never completed. */
static const char igmNoTime[] = "--";
#else
/** Prints a number. */
const char igmFmtD[] = "%d";
/** Prints a count and its unit word. */
static const char igmFmtTimes[] = "%d %s";
/** Prints a percentage with two decimals. */
static const char igmFmtPercentExact[] = "%.2f$";
/** Prints a whole percentage. */
static const char igmFmtPercent[] = "%d$";
/** Prints an award or weapon name. */
static const char igmFmtAward[] = "%s";
#endif

/**
 * Restores the root page of each tab of a player's menu.
 *
 * @behavior Sets the page of every tab, drops queued pages and zeroes the depth.
 * @param player Player index, 0 through 3.
 */
void setRootPages(int player) {
    IgmParms *p = &igmparms[player];
    p->items[3] = scores_page;
    p->items[4] = (IgmItem *)&story_page;
    p->items[5] = (IgmItem *)&challenge_page;
    p->items[6] = pause_page;
    p->items[7] = mainsetup_page;
    p->items[8] = endgame_page;
    p->items[9] = 0;
    p->items[0] = 0;
    p->items[1] = 0;
    p->items[2] = 0;
    memset(p->pending, 0, sizeof(p->pending));
    p->pauseDelay = 0;
}
/**
 * Opens the in game menu for a player.
 *
 * @behavior Marks it open, builds its tabs and pages and pushes the main page on the player's
 *   front end.
 * @param player Player index, 0 through 3.
 */
void ingamemenuStart(int player) {
    if ((igmparms[player].flags & 3) == 3) {
        soundStart(222, 0);
    }
    igmparms[player].tabTimer = 0;
    igmparms[player].flags = 1;
    ingamemenuRoot(player);
    frontSet(player);
    ((IgmFront *)front)->numpages = 0;
    ((IgmFront *)front)->flags = 0;
    frontPageSet(0, &main_page);
    ((IgmFront *)front)->onDraw = 0;
    ((IgmFront *)front)->flags &= ~1;
    setRootPages(player);
}
/**
 * Pauses the game and opens the menu for every player.
 *
 * @behavior Plays sound 222, records the pausing player, puts the others in the waiting state and
 *   stops the game clock.
 * @param player Index of the player who paused.
 */
void ingamemenuPause(int player) {
    int i;
    soundStart(222, 0);
    pauseplayer = player;
    for (i = 0; i < lvnumplayers; i++) {
        if (!(igmparms[i].flags & 1)) {
            ingamemenuStart(i);
            if (i != player) {
                igmparms[i].flags |= 2;
            }
        }
    }
    frontSet(player);
    timePause(1);
}

/**
 * Closes a player's in game menu.
 *
 * @behavior Empties the player's page stack and clears the open and waiting bits.
 * @param player Player index, 0 through 3.
 */
void ingamemenuClear(int player) {
    frontGet(player)->numpages = 0;
    frontGet(player)->flags = 0;
    igmparms[player].flags &= ~3;
}

/**
 * Handles a player leaving the in game menu.
 *
 * @behavior While paused or on a finished screen, toggles the player's waiting state, and
 *   otherwise closes the menu. Clears the player's pad.
 * @param player Player index, 0 through 3.
 */
void ingamemenuExit(int player) {
    setRootPages(player);
    if (pauseplayer >= 0 || (igmparms[player].flags & 4)) {
        soundStart(222, 0);
        igmparms[player].flags ^= 2;
        if (igmparms[player].flags & 2) {
            ingamemenuRoot(player);
        }
    } else {
        ingamemenuClear(player);
    }
    joyClearAll(player);
}
/**
 * Resumes play or leaves the level once every player is waiting.
 *
 * @behavior Ends a pause and restarts the clock, or quits a finished level when gamestate is 4.
 */
void ingamemenuCheckUnpause(void) {
    if (pauseplayer >= 0 || gamestate == 4) {
        int i;
        for (i = 0; i < lvnumplayers; i++) {
            if (gamestate == 3 && (igmparms[i].flags & 4)) {
                continue;
            }
            if (igmparms[i].flags & 2) {
                continue;
            }
            break;
        }
        if (i == lvnumplayers) {
            if (pauseplayer >= 0) {
                int paused = 0;
                pauseplayer = -1;
                for (i = 0; i < lvnumplayers; i++) {
                    if (!(igmparms[i].flags & 4)) {
                        ingamemenuExit(i);
                        paused++;
                    }
                }
                if (paused != 0) {
                    timePause(0);
                }
            } else if (gamestate == 4) {
                gameLevelQuit();
            }
        }
    }
}
/**
 * Holds the place of in game menu shutdown.
 *
 * @behavior Does nothing.
 */
void ingamemenuEnd(void) {
}

