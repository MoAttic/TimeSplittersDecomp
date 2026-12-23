/* TimeSplitters (USA) v2.00, menu/ingame.c. */

typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[4];
    u16 title;
    u16 pad6;
} MenuPage;

typedef struct {
    void (*tick)(MenuPage *);
    u8 pad4[4];
    u16 title;
    u16 padA;
} IgmItem;

typedef struct {
    u16 unk0;
    s16 unk2;
    u16 cur;
    u16 prev;
    u16 flags;
    u16 tabTimer;
    IgmItem *items[10];
    IgmItem *pending[10];
} IgmParms;

typedef struct {
    u8 pad0[24];
    u16 *controls;
    int bindings[18];
    u8 pad64[296 - 100];
    int state;
    u8 pad1[1820 - 300];
} IgmPlayer;

typedef struct {
    int values[19];
} SavedControls;

typedef struct {
    u16 preset;
    u16 flags;
    int bindings[18];
} IgmControlConfig;

typedef struct {
    u8 pad0[68];
    int challenge;
    int mode;
    int pad4c;
    u32 flags;
} GameParms;

typedef struct {
    void (*tick)(void);
    void (*draw)(void);
    int unk8;
    int unkc;
} PageDef;

extern IgmPlayer *players;
extern int *currentplayer;
extern int lvnumplayers;
extern int gamestate;
extern int *front;
extern GameParms curgameparms;
typedef struct GameVar {
    int value;
    int min;
    int max;
    int flags;
    void *display;
    void (*onChange)(struct GameVar *);
    u8 pad18[12];
    int step;
} GameVar;

typedef struct {
    int x0, x1, xc, width, halfWidth;
    int y0, y1, yc;
    u8 pad20[56];
    int scaleShift;
    int ywide;
} IgmWindow;

extern IgmWindow window;
#ifndef VERSION_US_1_1
extern char **languages[];
extern int cur_language;
#else
extern const char igmPauseText[];
#endif
int textSelect(int font);
int textWidth(const char *text);
void textOutline(int x, int y, const char *text, u32 colour, u32 outline);

extern GameVar gv_config;
extern GameVar gv_invlook;
extern GameVar gv_aimmode;
extern GameVar gv_crouchmode;
extern GameVar gv_lookahead;
extern GameVar gv_autoaim;
extern GameVar gv_wpchange;
extern GameVar gv_vibration;
extern GameVar gv_vibmode;
extern int menuitem_fgcol;
extern int menuitem_bgcol;
extern int menuitem_normalfont;
extern int menuitem_bigfont;
extern int pauseplayer;

typedef struct {
    u8 pad0[12];
    int joyflags;
    int joyhold;
    int numpages;
    u8 pad18[16];
    int unk28;
} IgmFront;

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

extern IgmItem endgame_page[];
extern IgmItem mainsetup_page[];
extern IgmItem pause_page[];
extern IgmItem scores_page[];

extern IgmParms igmparms[4];
extern IgmItem mainsetupmenu_items[];
extern int mainsetup_menu[];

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
void ingame_menutick(MenuPage *page, void *menu);
int std_menumake(int boxes, void *menu);
void drawStoryCompleted(void);
void drawStoryNotCompleted(void);
void ingamemenuExit(int);
void challenge_pageGfx(void);
void story_pageGfx(void);
void main_pageGfx(MenuPage *page);

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/menu/ingame.c.0/data.0000_0840.s\"");

static void challenge_pageTick(void);
static void story_pageTick(void);
static void main_pageTick(MenuPage *page);

PageDef challenge_page __asm__("challenge_page__0031f7a0") __attribute__((section(".data"))) = {
    (void (*)(void))challenge_pageTick, challenge_pageGfx, 1, 0
};

__asm__(".include \"asm/data/menu/ingame.c.0/data.0850_08e0.s\"");

PageDef story_page __asm__("story_page__0031f840") __attribute__((section(".data"))) = {
    (void (*)(void))story_pageTick, story_pageGfx, 1, 0
};

__asm__(".include \"asm/data/menu/ingame.c.0/data.08f0_0900.s\"");

PageDef main_page __asm__("main_page__0031f860") __attribute__((section(".data"))) = {
    (void (*)(void))main_pageTick, (void (*)(void))main_pageGfx, 0, 0
};
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/menu/ingame.c.0/data.0000_0830.s\"");

static void challenge_pageTick(void);
static void story_pageTick(void);
static void main_pageTick(MenuPage *page);

PageDef challenge_page __asm__("challenge_page__0032add0") __attribute__((section(".data"))) = {
    (void (*)(void))challenge_pageTick, challenge_pageGfx, 1, 0
};

__asm__(".include \"asm/data/menu/ingame.c.0/data.0840_08d0.s\"");

PageDef story_page __asm__("story_page__0032ae70") __attribute__((section(".data"))) = {
    (void (*)(void))story_pageTick, story_pageGfx, 1, 0
};

__asm__(".include \"asm/data/menu/ingame.c.0/data.08e0_08f0.s\"");

PageDef main_page __asm__("main_page__0032ae90") __attribute__((section(".data"))) = {
    (void (*)(void))main_pageTick, (void (*)(void))main_pageGfx, 0, 0
};
#else
__asm__(".include \"asm/data/menu/ingame.c.0/data.0000_0830.s\"");

static void challenge_pageTick(void);
static void story_pageTick(void);
static void main_pageTick(MenuPage *page);

PageDef challenge_page __asm__("challenge_page__0032aa50") __attribute__((section(".data"))) = {
    (void (*)(void))challenge_pageTick, challenge_pageGfx, 1, 0
};

__asm__(".include \"asm/data/menu/ingame.c.0/data.0840_08d0.s\"");

PageDef story_page __asm__("story_page__0032aaf0") __attribute__((section(".data"))) = {
    (void (*)(void))story_pageTick, story_pageGfx, 1, 0
};

__asm__(".include \"asm/data/menu/ingame.c.0/data.08e0_08f0.s\"");

PageDef main_page __asm__("main_page__0032ab10") __attribute__((section(".data"))) = {
    (void (*)(void))main_pageTick, (void (*)(void))main_pageGfx, 0, 0
};
#endif

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/menu/ingame.c.0/rodata.0000_01f0.s\"");
#endif
#ifdef VERSION_US_1_1
__asm__(".pushsection .sdata,\"aw\"\n.set igmQuitText, . + 0x140\n.popsection");
#endif
#ifdef VERSION_US_1_1
__asm__(".pushsection .sdata,\"aw\"\n.set igmFmtD, . + 0x30\n.popsection");
#else
__asm__(".pushsection .sdata,\"aw\"\n.set igmFmtD, .\n.popsection");
#endif
__asm__(".include \"asm/data/menu/ingame.c.0/sdata.s\"");
#if !defined(VERSION_US_1_1) && !defined(VERSION_EU)
__asm__(".include \"asm/data/menu/ingame.c.0/sdata.p1.s\"");
#endif
__asm__(".include \"asm/data/menu/ingame.c.0/sbss.s\"");
__asm__(".include \"asm/data/menu/ingame.c.0/bss.s\"");

extern unsigned int tickframesi;

/**
 * Tick of the top level pause menu, which reads the player's input and moves between tabs.
 *
 * @param page Menu page being ticked.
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
        } while (((int)menu->unk0 >> tab) & 1);
        ((IgmFront *)front)->joyflags &= ~0x10;
    } else if (joyNewBut(*currentplayer) & 0x2000) {
        menu->tabTimer = 0;
        previous = menu->cur;
        do {
            if (++tab >= 10) {
                tab = 0;
            }
        } while (((int)menu->unk0 >> tab) & 1);
        ((IgmFront *)front)->joyflags &= ~0x20;
    } else {
        previous = menu->cur;
    }
    if (previous != tab) {
        soundStart(140, 0);
        menu->cur = tab;
    }
}
typedef struct {
    int pad[3];
    int height;
} IgmFont;

extern unsigned char fontflags;
extern IgmFont *curfont;
extern int tickframenum;
extern IgmItem setupcontrols_page[], setup_page[];
void guiDrawImage(int image, float x, float y, u32 colour);
void menuitemHighlight(MenuPage *page);
#ifdef VERSION_US_1_1
extern char *topmenus[];
extern const char igmPressStart[], igmCancel[], igmBackEdit[], igmBack[];
__asm__(".set igmPressStart, igmPauseText - 0x458");
__asm__(".set igmCancel, igmPauseText - 0x448");
__asm__(".set igmBackEdit, igmPauseText - 0x438");
__asm__(".set igmBack, igmFmtD - 8");
#define TAB_TITLE topmenus[cur]
#define START_MASK 0x800008
#else
extern s16 topmenus[];
#define TAB_TITLE languages[cur_language][topmenus[cur]]
#define START_MASK 0x400008
#endif

/**
 * Draws the tab bar and title of the top level pause menu for the current player.
 *
 * @param page Menu page being drawn.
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
    if (!menu->unk2 && (*(u32 *)&menu->flags & START_MASK) == START_MASK) {
#ifdef VERSION_US_1_1
        title = igmPressStart;
#else
        title = languages[cur_language][1044];
#endif
    }
    width = textWidth(title);
    y = window.y0 + (window.ywide ? 8 : 26);
    textOutline(window.x0 + (window.width - width) / 2, y, title, 0x7f0080, 0x180080);
    if (menu->unk2 > 0) {
        y += (fontflags & 1) ? curfont->height >> 1 : curfont->height;
        if (menu->items[menu->cur] == setupcontrols_page) {
#ifdef VERSION_US_1_1
            title = igmCancel;
#else
            title = languages[cur_language][1045];
#endif
        } else if (menu->items[menu->cur] == setup_page && !*((IgmPlayer *)currentplayer)->controls) {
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
        textOutline(window.x0 + (window.width - width) / 2, y, title, 0x50505080, 100);
    } else {
        u32 colour = (tickframenum & 0x20) ? 0x7f0080 : 0x7f0040;
        int tab;
        y += (((fontflags & 1) ? curfont->height >> 1 : curfont->height) - 8) / 2;
        tab = menu->cur;
        do {
            if (--tab < 0) tab = 9;
        } while (((int)menu->unk0 >> tab) & 1);
        if (tab != menu->cur) {
            int third = window.width / 3;
            register int left asm("$3") = window.xc;
            register int x asm("$2");
            left -= third;
#ifdef VERSION_US_1_1
            x = left - 16;
            guiDrawImage(20, x, y, colour);
            guiDrawImage(21, window.xc + window.width / 3, y, colour);
#else
            x = left - 28;
            guiDrawImage(20, x, y, colour);
            guiDrawImage(21, window.xc + window.width / 3 + 12, y, colour);
#endif
        }
    }
    textSelect(font);
    menuitemHighlight(page);
}
#undef TAB_TITLE
#undef START_MASK

/**
 * Opens a submenu page for a player and plays the forward sound.
 *
 * @param player Player index.
 * @param item Page to show under the current tab.
 */
void inPage(int player, IgmItem *item) {
    IgmParms *p = &igmparms[player];
    p->pending[p->cur] = item;
    soundStart(140, 0);
    p->unk2++;
}

/**
 * Returns a player to an earlier menu page and plays the back sound.
 *
 * @param player Player index.
 * @param item Page to show under the current tab.
 */
void outPage(int player, IgmItem *item) {
    IgmParms *p = &igmparms[player];
    p->pending[p->cur] = item;
    soundStart(142, 0);
    p->unk2--;
}
typedef struct {
    int label;
    int pad4;
    u16 title;
    u16 flags;
    GameVar *var;
    u16 dir[4];
    u8 pad18[8];
} ControlItem;

typedef struct {
    u16 count, height;
    u8 pad4[8];
    u8 cursor[4];
    ControlItem items[1];
} ControlList;

ControlItem *menuitem(void *menu, u16 id);
ControlList *isinlist(void *menu, u16 id);
void gvSetValue(GameVar *var, int value);

/**
 * Tick of an in game menu page, which handles up, down and select on its list of control items.
 *
 * @param page Menu page being ticked.
 * @param menu Menu that owns the page.
 */
void ingame_menutick(MenuPage *page, void *menu) {
    ControlItem *item;
    ControlList *list;
    int dir;
    if (!page->title) return;
    item = menuitem(menu, page->title);
    if (!item) return;
    for (dir = 0; dir < 4; dir++) {
        if ((((IgmFront *)front)->joyflags & (4 << dir)) && item->dir[dir]) {
            do {
                page->title = item->dir[dir];
                item = menuitem(menu, page->title);
            } while ((item->flags & 0x40) && item->dir[dir]);
            soundStart(140, 0);
            ((IgmFront *)front)->joyflags &= ~0x3c;
            break;
        }
    }
    list = isinlist(menu, page->title);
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
    if ((((IgmFront *)front)->joyflags & 0x30) && (item->flags & 4)) {
        if (!(item->flags & 0x40)) {
            int step = ((IgmFront *)front)->joyhold;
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
        ((IgmFront *)front)->joyflags &= ~0x3c;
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
typedef struct {
    int id;
    int pad[3];
    const char *name;
    u32 colour;
    int team, unused;
    s16 scores[108];
    u8 padEnd[4624 - 248];
} RankChr;

typedef struct {
    u8 pad0[352];
    RankChr *chr;
} RankProp;

typedef struct {
    int score;
    RankChr *chr;
} RankEntry;

extern RankChr *chrinfo;
extern int numactivechars;
extern const char igmFmtD[];
char *vafmt(const char *, ...);
int teamGetScore(int team);
void bubbleSort(RankEntry *, RankEntry **, int);
void guiHGradient(int, int, int, int, u32, int, int);
const char *gameGetTeamName(int);
char *gameFormatBagTagTime(int);
#define RANK_HEIGHT ((fontflags & 1) ? curfont->height >> 1 : curfont->height)

/**
 * Draws the match rankings table of all characters sorted by score.
 *
 * @param cur Index of the sort column or tab being shown.
 */
void drawRankingsTable(int cur) {
    RankEntry entries[108];
    RankEntry *order[18];
    u8 seen[109];
    int limit, font;
    RankChr *me = ((RankProp *)currentplayer[96])->chr;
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
                register int offset asm("$5");
                RankChr *players;
                register RankEntry *row asm("$4");
                register RankChr **slot asm("$3");
                seen[team] = 1;
                points = teamGetScore(team);
                offset = count * sizeof(RankEntry);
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
            register int stride asm("$2") = sizeof(RankChr);
            register int offset asm("$4");
            register RankChr *player asm("$5");
            register int mode asm("$2");
            __asm__("" : "+r"(stride));
            offset = i * stride;
            player = (RankChr *)(offset + (u8 *)chrinfo);
            mode = cur;
            __asm__("" : "+r"(mode));
            if (mode != 1) {
                register int side asm("$3") = cur;
                if (side == 2) count = me->scores[i];
                else count = 0;
            } else {
                register int pos asm("$2") = *currentplayer;
                pos *= sizeof(s16);
                pos = (int)player + pos;
                __asm__("" : "+r"(pos));
                count = ((RankChr *)pos)->scores[0];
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
    { register int gap asm("$2"); int top = window.y0; int offset = 10 >> window.ywide; gap = window.ywide ? offset + 20 : offset + 38; y = top + gap; __asm__("" : : "r"(y)); }
    for (i = 0, remaining = limit; remaining && i < count; i++) {
        chr = order[i]->chr;
        if ((cur == 1 || cur == 2) && order[i]->score == 0) continue;
        if (i < mine && remaining == 1) continue;
        if (remaining == 1 && i > limit - 1) y += 4 >> window.ywide;
        guiHGradient(left, y, right, y + RANK_HEIGHT, chr->colour, 80, 16);
        if (chr->id == me->id) {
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
        if (curgameparms.mode == 1 && cur != 2 && cur != 1) text = gameFormatBagTagTime(order[i]->score);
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

extern GameVar gv_controls[];
extern int controlsorder[];
extern int gc_buttons[];

/**
 * Applies the effect of a changed controller option variable.
 *
 * @param var Option variable that changed.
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
    ((IgmPlayer *)currentplayer)->bindings[control] = button;
    if (gv_config.value == 0) {
        IgmControlConfig *controls = (IgmControlConfig *)((IgmPlayer *)currentplayer)->controls;
        controls->bindings[control] = button;
    }
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/menu/ingame.c.0/rodata.0210_04a8.s\"");
__asm__(
    "\t.pushsection .rodata,\"a\",@progbits\n"
    "\t.globl igmPauseText\n"
    "igmPauseText:\n"
    "\t.popsection\n"
);
__asm__(".include \"asm/data/menu/ingame.c.0/rodata.04a8_0750.s\"");
#endif


extern ControlItem controlsmenu_items[];
extern int disp_analogstick[];
extern int disp_buttons[];
extern u16 controls_list[];
extern int controls_menu[];
extern SavedControls savecustomcontrols[];


typedef struct {
    int fields[4];
    ControlItem *item;
    int flags;
} ControlBox;
extern u8 flashalpha;
extern ControlItem *highlightitem[];
void guiDrawBox(int x0, int y0, int x1, int y1, u32 colour, int flag);
void makebox(ControlBox *box, s16 x, s16 y, s16 w, s16 h, u16 id, u8 flags, void (*gfx)(void *));
void draw_menuitem(void *box);
void dlFillRectangle(int x0, int y0, int x1, int y1, u32 colour);

#ifdef VERSION_US_1_1
/**
 * Builds the items of the controls menu page.
 */
static inline void setupControlItems(void) {
#else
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
            button = ((IgmPlayer *)currentplayer)->bindings[control];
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

void setupcontrols_pageGfx(MenuPage *page) {
    int font = textSelect(1);
    ControlBox box;
    ControlItem *item;
    int x, y, width, height, i;
#ifndef VERSION_US_1_1
    customcontrols_makemenu();
#endif
    item = &controlsmenu_items[((ControlList *)controls_list)->cursor[*front]];
    x = window.x0 + ((window.width >= 500 ? 128 : 24) >> window.scaleShift);
    y = window.y0 + ((s16)controls_list[3] >> window.ywide);
    width = window.width - 2 * ((window.width >= 500 ? 128 : 24) >> window.scaleShift);
    height = 2 * ((fontflags & 1) ? curfont->height >> 1 : curfont->height);
    for (i = 0; i < controls_list[1]; i++, item++) {
        int fg, bg, label;
#ifdef VERSION_US_1_1
        register int highlight asm("$5");
#endif
        int colour = item->title == page->title ? 0x5040 : 0x2840;
        dlFillRectangle(x, y, x + width - 1, y + height - 1, colour);
        if (item->title == page->title) {
            guiDrawBox(x, y, x + width - 1, y + height - 1, ((u32)flashalpha << 24) | 0x808080, 0);
            highlightitem[*front] = item;
        } else {
            highlightitem[*front] = 0;
        }
#ifdef VERSION_US_1_1
        bg = menuitem_bgcol;
        fg = item->title == page->title ? 0x40787880 : menuitem_fgcol;
        highlight = 0x5080;
        if (item->title == page->title) bg = highlight;
#else
        fg = item->title == page->title ? 0x40787880 : menuitem_fgcol;
        bg = item->title == page->title ? 0x5080 : menuitem_bgcol;
#endif
        label = item->label;
#ifndef VERSION_US_1_1
        /* Leave the fifth argument register free until the label is resolved. */
        if (label < 1246) {
            __asm__("" : : : "$8");
            textOutline(x + 4, y + 1, languages[cur_language][label], fg, bg);
        } else {
            __asm__("" : : : "$8");
#endif
            textOutline(x + 4, y + 1, (const char *)label, fg, bg);
#ifndef VERSION_US_1_1
        }
#endif
        if (item->flags & 4) {
            int *var = (int *)item->var;
            var[7] = x + width - 32;
            var[8] = -width + 36;
            var[9] = 12;
        }
        makebox(&box, x - window.x0, y - window.y0 + ((fontflags & 1) ? curfont->height >> 1 : curfont->height) - 1, 0, 0, 0, 0, 0);
        box.item = item;
        box.flags = 0;
        draw_menuitem(&box);
        y += height + 1;
    }
    textSelect(font);
}

void setupcontrols_pageTick(MenuPage *page) {
#ifdef VERSION_US_1_1
    setupControlItems();
#else
    customcontrols_makemenu();
#endif
    if (((IgmPlayer *)currentplayer)->controls[0] != 0) {
        ((IgmFront *)front)->joyflags &= ~0x30;
    } else if (joyNewBut(*currentplayer) & 0x10) {
        *(SavedControls *)((IgmPlayer *)currentplayer)->bindings = savecustomcontrols[*currentplayer];
        *(SavedControls *)(((IgmPlayer *)currentplayer)->controls + 2) = savecustomcontrols[*currentplayer];
    }
#ifdef VERSION_US_1_1
    controls_list[1] = window.ywide ? 3 : 5;
#endif
    ingame_menutick(page, controls_menu);
}
void aimmode_onchange(int *val) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    p->controls[1] &= ~2;
    if (*val == 0) {
        p->controls[1] |= 2;
    }
}

void crouchmode_onchange(int *val) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    p->controls[1] &= ~4;
    if (*val == 0) {
        p->controls[1] |= 4;
    }
}

void lookahead_onchange(int *val) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    p->controls[1] &= ~8;
    if (*val != 0) {
        p->controls[1] |= 8;
    }
}

void invlook_onchange(int *val) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    p->controls[1] &= ~1;
    if (*val != 0) {
        p->controls[1] |= 1;
    }
}
void config_onchange(u16 *val) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    p->controls[0] = *val;
    playerSetControls(p);
}
void setup_vars(void) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    int c1 = p->controls[1];
    u16 c0 = p->controls[0];
    gv_aimmode.value = (((u16)c1 >> 1) ^ 1) & 1;
    gv_crouchmode.value = (((u16)c1 >> 2) ^ 1) & 1;
    gv_lookahead.value = ((u16)c1 >> 3) & 1;
    gv_invlook.value = c1 & 1;
    gv_config.value = c0;
}
void setup_pageGfx(void) {
    setup_vars();
}

typedef struct {
    int count;
    u16 scale;
    u8 pad6[10];
} SetupMenu;

extern SetupMenu setup_menu;
extern SavedControls savecustomcontrols[];

void setup_pageTick(MenuPage *page) {
    int *fields = (int *)page;
    int step;

    setup_vars();
    if ((joyNewBut(*currentplayer) & 0x40) && page->title == 1 && gv_config.value == 0) {
        inPage(*currentplayer, setupcontrols_page);
        savecustomcontrols[*currentplayer] = *(SavedControls *)(((IgmPlayer *)currentplayer)->controls + 2);
    }
    setup_menu.scale = (window.width >= 500 ? 128 : 24) << window.scaleShift;
    if (ilinkGetNumLocalPlayers() >= 3) {
        step = 16 >> window.scaleShift;
        gv_config.step = step;
        gv_invlook.step = step;
        gv_aimmode.step = step;
        gv_crouchmode.step = step;
        gv_lookahead.step = step;
    }
    ingame_menutick(page, &setup_menu);
    fields[3] += std_menumake(fields[2], &setup_menu);
}
void autoaim_onchange(int *val) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    p->controls[1] &= ~0x80;
    if (*val != 0) {
        p->controls[1] |= 0x80;
    }
}

void wpchange_onchange(int *val) {
    ((int *)((IgmPlayer *)currentplayer)->controls)[22] = *val;
}

void vibration_onchange(int *val) {
    if (*val != 0) {
        ((IgmPlayer *)currentplayer)->controls[1] |= 0x10;
    } else {
        ((IgmPlayer *)currentplayer)->controls[1] &= ~0x10;
    }
}
void vibmode_onchange(int *val) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    u16 c = p->controls[1] & ~0x60;
    p->controls[1] = c;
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
        ((IgmPlayer *)currentplayer)->controls[1] = bits;
    }
}
void prefs_vars(void) {
    IgmPlayer *p = (IgmPlayer *)currentplayer;
    int c1 = p->controls[1];
    gv_autoaim.value = (c1 >> 7) & 1;
    gv_wpchange.value = ((int *)p->controls)[22];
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
void prefs_pageGfx(void) {
    prefs_vars();
}

extern SetupMenu prefs_menu;
extern u16 prefsmenu_items16[] __asm__("prefsmenu_items");

void prefs_pageTick(MenuPage *page) {
    int *fields = (int *)page;
    int step;

    prefs_vars();
    prefs_menu.scale = (window.width >= 500 ? 128 : 24) << window.scaleShift;
    prefsmenu_items16[53] = (prefsmenu_items16[53] & 0xffbf) | ((((IgmPlayer *)currentplayer)->controls[1] & 0x10) ? 0 : 0x40);
    if (window.scaleShift != 0) {
        step = 16 >> window.scaleShift;
        gv_autoaim.step = step;
        gv_wpchange.step = step;
        gv_vibration.step = step;
        gv_vibmode.step = step;
    }
    ingame_menutick(page, &prefs_menu);
    fields[3] = std_menumake(fields[2], &prefs_menu);
}
extern int confirmendgame_menu[];

void confirmendgame_pageTick(MenuPage *page) {
    int *fields = (int *)page;

    if (joyNewBut(*currentplayer) & 0x40) {
        if (page->title == 1) {
            ingamemenuExit(*front);
            return;
        }
        if (page->title == 2) {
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

        ingame_menutick(page, menu);
        fields[3] += std_menumake(fields[2], menu);
    }
}
extern IgmItem confirmendgame_page[];
extern int endgame_menu[];
extern const char *endgamemenu_items[];

#ifdef VERSION_US_1_1
__asm__(".set igmReturnToMapMakerText, igmPauseText - 0x1c8");
__asm__(".set igmEndGameText, igmPauseText - 0x1a8");
extern const char igmReturnToMapMakerText[];
extern const char igmEndGameText[];
#endif

void endgame_pageTick(MenuPage *page) {
    int *fields = (int *)page;
    const char **items = endgamemenu_items;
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
    items[0] = title;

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

        ingame_menutick(page, menu);
        fields[3] += std_menumake(fields[2], menu);
    }
}
int StatsGetNumAwards(int player);
int StatsGetAward(int player, int index);
float StatsGet(int stat, int player);
char *vafmt(const char *fmt, ...);
extern const char igmFmtD[];
void StatsCalc(void);
#ifdef VERSION_US_1_1
extern const char igmStat1099[];
__asm__(".set igmStat1099, igmPauseText - 0x190");
extern const char igmStat1102[];
__asm__(".set igmStat1102, igmPauseText - 0x170");
extern const char igmStat1105[];
__asm__(".set igmStat1105, igmPauseText - 0x160");
extern const char igmStat1108[];
__asm__(".set igmStat1108, igmPauseText - 0x150");
extern const char igmStat1109[];
__asm__(".set igmStat1109, igmPauseText - 0x130");
extern const char igmStat1110[];
__asm__(".set igmStat1110, igmPauseText - 0x110");
extern const char igmStat1111[];
__asm__(".set igmStat1111, igmPauseText - 0xf0");
extern const char igmStat1112[];
__asm__(".set igmStat1112, igmPauseText - 0xd8");
extern const char igmStat1113[];
__asm__(".set igmStat1113, igmPauseText - 0xc8");
extern const char igmStat1114[];
__asm__(".set igmStat1114, igmPauseText - 0xb8");
extern const char igmStatTimes[];
__asm__(".set igmStatTimes, igmPauseText - 0x180");
#define STAT_TEXT(index) igmStat##index
#define STAT_TIMES(stat, label, fmt) vafmt(fmt, (int)StatsGet(stat, *currentplayer))
#define STAT_PERCENT (igmFmtD + 0xf0)
#define STAT_NONE (igmFmtD + 0xf8)
#else
#define STAT_TEXT(index) languages[cur_language][index]
#define STAT_TIMES(stat, label, fmt) vafmt(igmFmtD + 8, (int)StatsGet(stat, *currentplayer), languages[cur_language][label])
#define STAT_PERCENT (igmFmtD + 24)
#define STAT_NONE languages[cur_language][1115]
#endif

void drawStats(void) {
    int font = textSelect(ilinkGetNumLocalPlayers() >= 2);
    int left = window.x0 + (ilinkGetNumLocalPlayers() >= 3 ? 14 : 120);
    int right = window.x1 - (ilinkGetNumLocalPlayers() >= 3 ? 10 : 120);
    int gap = 12;
    int y;
    const char *text;
    float percent;
    int value;
    if (!window.ywide) gap = 18;
    y = window.y0 + (window.ywide ? 20 : 38);
    y += window.ywide ? 3 : gap;
    StatsCalc();
    if (curgameparms.mode == 2) {
        y += gap;
        textOutline(left, y, STAT_TEXT(1099), 0x7f7f7f80, 80);
        if ((int)StatsGet(39, *currentplayer) == 1)
            text = STAT_TIMES(39, 1100, igmFmtD + 0xe0);
        else
            text = STAT_TIMES(39, 1101, igmStatTimes);
        textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
        y += gap;
        textOutline(left, y, STAT_TEXT(1102), 0x7f7f7f80, 80);
        if ((int)StatsGet(37, *currentplayer) == 1)
            text = STAT_TIMES(37, 1103, igmFmtD + 0xe0);
        else
            text = STAT_TIMES(37, 1104, igmStatTimes);
        textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
        y += gap;
        textOutline(left, y, STAT_TEXT(1105), 0x7f7f7f80, 80);
        if ((int)StatsGet(38, *currentplayer) == 1)
            text = STAT_TIMES(38, 1106, igmFmtD + 0xe0);
        else
            text = STAT_TIMES(38, 1107, igmStatTimes);
        textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
    } else {
        y += gap;
        textOutline(left, y, STAT_TEXT(1108), 0x7f7f7f80, 80);
        text = vafmt(igmFmtD, (int)StatsGet(5, *currentplayer));
        textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
        y += gap;
        text = ilinkGetNumLocalPlayers() >= 3 ? STAT_TEXT(1109) : STAT_TEXT(1110);
        textOutline(left, y, text, 0x7f7f7f80, 80);
        text = vafmt(igmFmtD, (int)StatsGet(6, *currentplayer));
        textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
        y += gap;
        textOutline(left, y, STAT_TEXT(1111), 0x7f7f7f80, 80);
        text = vafmt(igmFmtD, (int)StatsGet(7, *currentplayer));
        textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
    }
    y += gap;
    percent = StatsGet(10, *currentplayer) * 100.0f;
    textOutline(left, y, STAT_TEXT(1112), 0x7f7f7f80, 80);
    value = (int)percent;
#ifdef VERSION_US_1_1
    __asm__("" : : "r"(value));
#endif
    if (StatsGet(8, *currentplayer) >= 1.0f) {
        if (value == 0)
            text = vafmt(STAT_PERCENT - 8, percent);
        else
            text = vafmt(STAT_PERCENT, value);
    } else {
        text = STAT_TEXT(1113);
    }
    textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
    y += gap;
    value = (int)(StatsGet(18, *currentplayer) * 100.0f);
    textOutline(left, y, STAT_TEXT(1114), 0x7f7f7f80, 80);
    if (StatsGet(13, *currentplayer) >= 1.0f)
        text = vafmt(STAT_PERCENT, value);
    else
        text = STAT_NONE;
    textOutline(right - textWidth(text), y, text, 0x7f7f7f80, 80);
    textSelect(font);
}
#undef STAT_TEXT
#undef STAT_TIMES
#undef STAT_PERCENT
#undef STAT_NONE
#ifdef VERSION_US_1_1
#define AWARD_FORMAT (igmFmtD + 0x100)
extern const char *fixedgunname;
extern struct { int fields[3]; const char *name; } guncombos[];
#else
#define AWARD_FORMAT (igmFmtD + 0x20)
extern short fixedgunname;
extern struct { short fields[3]; short name; } guncombos[];
#endif

void drawAwards(void) {
    int gap, heading;
    int font = textSelect(ilinkGetNumLocalPlayers() >= 2);
    int x, y, offset, i;
    const char *text;
    x = window.x0 + window.width / 2;
    heading = window.ywide ? 10 : 18;
    gap = window.ywide ? 10 : 16;
    offset = window.ywide ? heading + 3 : heading * 2;
    y = window.y0 + (window.ywide ? 20 : 38);
    switch (StatsGetNumAwards(*currentplayer)) {
    case 2: offset -= window.ywide ? 4 : 5; break;
    case 3: offset -= window.ywide ? 6 : 10; break;
    case 4: offset -= window.ywide ? 8 : 15; break;
    }
    y += offset;
#ifdef VERSION_US_1_1
    text = igmPauseText - 0xa8;
#else
    text = languages[cur_language][1133];
#endif
    textOutline(x - textWidth(text) / 2, y, text, 0x40787880, 0x5080);
    y += heading;
    for (i = 0; i < 3; i++) {
        if (StatsGetAward(*currentplayer, i)) {
            text = vafmt(AWARD_FORMAT, (const char *)StatsGetAward(*currentplayer, i));
            textOutline(x - textWidth(text) / 2, y, text, 0x7f7f7f80, 0x50);
            y += gap;
        }
    }
    y += heading;
#ifdef VERSION_US_1_1
    text = igmPauseText - 0x98;
#else
    text = languages[cur_language][1116];
#endif
    textOutline(x - textWidth(text) / 2, y, text, 0x40787880, 0x5080);
    y += heading;
    if (StatsGet(43, *currentplayer) != 0.0f) {
        if (StatsGet(43, *currentplayer) == 33.0f) {
#ifdef VERSION_US_1_1
            text = fixedgunname;
#else
            text = languages[cur_language][fixedgunname];
#endif
        } else {
#ifdef VERSION_US_1_1
            text = vafmt(AWARD_FORMAT, guncombos[(int)StatsGet(43, *currentplayer)].name);
#else
            text = vafmt(AWARD_FORMAT, languages[cur_language][guncombos[(int)StatsGet(43, *currentplayer)].name]);
#endif
        }
    } else {
#ifdef VERSION_US_1_1
        text = igmFmtD + 0x108;
#else
        text = languages[cur_language][1117];
#endif
    }
    textOutline(x - textWidth(text) / 2, y, text, 0x7f7f7f80, 0x50);
    textSelect(font);
}

#undef AWARD_FORMAT
#ifdef VERSION_US_1_1
__asm__(".set igmRestartText, igmPauseText - 0x88");
extern const char igmQuitText[];
extern const char igmRestartText[];
#endif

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
    y += ((fontflags & 1) ? (curfont->height >> 1) : curfont->height) + gap;
#ifdef VERSION_US_1_1
    message = igmRestartText;
#else
    message = languages[cur_language][444];
#endif
    width = textWidth(message);
    textOutline(window.xc - width / 2, y, message, menuitem_fgcol, menuitem_bgcol);
    textSelect(previousFont);
}
void tickRetryQuit(void) {
    if (gamestate == 4) {
        if (joyNewBut(0) & 0x40) {
            gameLevelRestart();
        } else if (joyNewBut(0) & 0x10) {
            gameLevelQuit();
        }
    }
}
typedef struct {
#ifdef VERSION_US_1_1
    const char *title;
    u8 pad4[56];
    const char *description;
#else
    s16 title;
    u8 pad2[58];
    s16 description;
#endif
} IgmChallenge;

typedef struct {
    u8 pad[1400];
    struct { int valid, score; } results[0];
} IgmStats;

IgmChallenge *challengeGetSetup(void);
int challengeGetScore(void);
const char *challengeFormatScore(int challenge, int score);
void challengeGetDisplayFailed(const char **label, const char **value, const char **message);
IgmStats *statsGetPlayer(int player);
int guiDrawFormattedText(const char *, int, int, int, u32, u32);

#ifdef VERSION_US_1_1
extern const char igmComplete[], igmNewScore[], igmYourScore[], igmBestScore[];
__asm__(".set igmComplete, igmPauseText - 0x78");
__asm__(".set igmNewScore, igmPauseText - 0x68");
__asm__(".set igmYourScore, igmPauseText - 0x58");
__asm__(".set igmBestScore, igmPauseText - 0x48");
#define CHALLENGE_TEXT(field) setup->field
#define IGM_TEXT(index, english) (english)
#else
#define CHALLENGE_TEXT(field) languages[cur_language][setup->field]
#define IGM_TEXT(index, english) languages[cur_language][index]
#endif
#define IGM_HEIGHT ((fontflags & 1) ? curfont->height >> 1 : curfont->height)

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
        text = (curgameparms.flags & 0x10000000) ? IGM_TEXT(461, igmComplete) : IGM_TEXT(462, igmFmtD + 0x118);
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
            if (!statsGetPlayer(0)->results[curgameparms.challenge].valid)
                text = IGM_TEXT(440, igmFmtD + 0x120);
            else
                text = challengeFormatScore(curgameparms.challenge, statsGetPlayer(0)->results[curgameparms.challenge].score);
            textOutline(window.xc - textWidth(text) / 2, y, text, 0x40787880, 0x5080);
        }
        drawRetryQuit(window.ywide ? window.y1 - 30 : window.y1 - 56);
    }
    textSelect(font);
}
#undef IGM_HEIGHT
#undef CHALLENGE_TEXT

static void challenge_pageTick(void) {
    tickRetryQuit();
}

static void mainsetup_pageTick(MenuPage *page) {
    int *p = (int *)page;
    int *m = mainsetup_menu;
    ingame_menutick(page, m);
    p[3] += std_menumake(p[2], m);
}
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
void pause_pageGfx(void) {
    drawPause();
}

void pause_pageTick(void) {
}

extern int lvlevelnum;
#ifdef VERSION_US_1_1
__asm__(".set igmLevelCompleted, igmPauseText + 0x10");
extern const char igmLevelCompleted[];
__asm__(".set igmNewBestTime, igmPauseText + 0x20");
extern const char igmNewBestTime[];
__asm__(".set igmYourTime, igmPauseText + 0x30");
extern const char igmYourTime[];
__asm__(".set igmBestTime, igmPauseText + 0x40");
extern const char igmBestTime[];
__asm__(".set igmMissionBriefing, igmPauseText + 0x310");
extern const char igmMissionBriefing[];
__asm__(".set igmYourTimeSoFar, igmPauseText + 0x328");
extern const char igmYourTimeSoFar[];
__asm__(".set igmStoryGameOver, igmPauseText + 0x340");
extern const char igmStoryGameOver[];
__asm__(".set igmAwaitingPlayers, igmPauseText + 0x350");
extern const char igmAwaitingPlayers[];
__asm__(".set igmEscortWin, igmPauseText + 0x368");
extern const char igmEscortWin[];
__asm__(".set igmEscortLose, igmPauseText + 0x378");
extern const char igmEscortLose[];
__asm__(".set igmEscortDied, igmPauseText + 0x388");
extern const char igmEscortDied[];
__asm__(".set igmLastStandObjective, igmPauseText + 0x398");
extern const char igmLastStandObjective[];
__asm__(".set igmLastStandDoomed, igmPauseText + 0x3b0");
extern const char igmLastStandDoomed[];
__asm__(".set igmLastStandDefend, igmPauseText + 0x418");
extern const char igmLastStandDefend[];
__asm__(".set igmGameOver, igmPauseText + 0x468");
extern const char igmGameOver[];
#endif
extern int gameframe;
extern int lvnumplayers;
char *gameFormatTime(int t);

typedef struct {
    int solo[3];
    int coop[3];
    int pad[3];
} DscLevel;

typedef struct {
    u8 pad0[328];
    DscLevel levels[1];
} DscStats;

DscStats *statsGet(void);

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
    y += ((fontflags & 1) ? (curfont->height >> 1) : curfont->height) + (window.ywide ? 2 : 16);
    colour = menuitem_fgcol;
    textSelect(1);
    if (curgameparms.flags & (0x40000000 << *front)) {
        y += ((fontflags & 1) ? (curfont->height >> 1) : curfont->height) + 1;
        text = IGM_TEXT(454, igmNewBestTime);
        colour = (tickframenum & 0x20) ? 0x7f7f7f80 : 0x50505080;
    } else {
        text = IGM_TEXT(452, igmYourTime);
    }
    width = textWidth(text);
    textOutline(window.xc - width / 2, y, text, colour, 0x50);
    y += ((fontflags & 1) ? (curfont->height >> 1) : curfont->height) + 1;
    textSelect(sel);
    text = gameFormatTime(frame);
    width = textWidth(text);
    textOutline(window.xc - width / 2, y, text, 0x40787880, 0x5080);
    y += ((fontflags & 1) ? (curfont->height >> 1) : curfont->height) + (window.ywide ? 2 : 10);
    if (!(curgameparms.flags & (0x40000000 << *front))) {
        if (lvnumplayers == 1) {
            best = statsGet()->levels[lvlevelnum].solo[((int *)&curgameparms)[19]];
        } else {
            best = statsGet()->levels[lvlevelnum].coop[((int *)&curgameparms)[19]];
        }
        textSelect(1);
        text = IGM_TEXT(453, igmBestTime);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, menuitem_fgcol, 0x50);
        y += ((fontflags & 1) ? (curfont->height >> 1) : curfont->height) + 1;
        textSelect(sel);
        text = gameFormatTime(best);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, 0x40787880, 0x5080);
    }
    textSelect(font);
}
#ifdef VERSION_US_1_1
__asm__(".set igmBriefingAnkh, igmPauseText + 0x50");
extern const char igmBriefingAnkh[];
__asm__(".set igmBriefingGangFiles, igmPauseText + 0x88");
extern const char igmBriefingGangFiles[];
__asm__(".set igmBriefingCyborgPlans, igmPauseText + 0xc8");
extern const char igmBriefingCyborgPlans[];
__asm__(".set igmBriefingCursedArtifact, igmPauseText + 0x108");
extern const char igmBriefingCursedArtifact[];
__asm__(".set igmBriefingJewels, igmPauseText + 0x148");
extern const char igmBriefingJewels[];
__asm__(".set igmBriefingCyberbrain, igmPauseText + 0x190");
extern const char igmBriefingCyberbrain[];
__asm__(".set igmBriefingRemains, igmPauseText + 0x1d8");
extern const char igmBriefingRemains[];
__asm__(".set igmBriefingRansom, igmPauseText + 0x228");
extern const char igmBriefingRansom[];
__asm__(".set igmBriefingDutyFree, igmPauseText + 0x270");
extern const char igmBriefingDutyFree[];
#define STORY_BRIEFING(index, english) (english)
#else
#define STORY_BRIEFING(index, english) (languages[cur_language][index])
#endif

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
__asm__(".include \"asm/data/menu/ingame.c.0/rodata.07b8_0920.s\"");
#endif
extern int gameframe;
char *gameFormatBagTagTime(int t);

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
    if (gamestate == 3 && currentplayer[74] != 4) {
        text = IGM_TEXT(448, igmMissionBriefing);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, 0x40787880, 0x5080);
        y += ((fontflags & 1) ? (curfont->height >> 1) : curfont->height) + (window.ywide ? 2 : 16);
        guiDrawFormattedText(StoryGetBriefing(), 0, y, split, menuitem_fgcol, menuitem_bgcol);
        {
            register IgmWindow *w asm("$2") = &window;
            y = w->ywide ? y + 28 : y + 48;
        }
        textSelect(1);
        text = IGM_TEXT(449, igmYourTimeSoFar);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, menuitem_fgcol, 0x50);
        y += ((fontflags & 1) ? (curfont->height >> 1) : curfont->height) + 1;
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
void story_pageGfx(void) {
    if ((curgameparms.flags & 0x10000000) && ((IgmPlayer *)currentplayer)->state != 4) {
        drawStoryCompleted();
    } else {
        drawStoryNotCompleted();
    }
}
static void story_pageTick(void) {
    int p1done = (players[0].state == 4);
    int p2done = (lvnumplayers >= 2) ? (players[1].state == 4) : 1;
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

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

typedef struct {
    u8 pad0[520];
    float timer;
} EscortState;

typedef struct {
    EscortState *state;
    int pad4[4];
} EscortInfo;

extern EscortInfo escort;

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
    y += (window.ywide ? 2 : 16) + (curfont->height >> (fontflags & 1));
    if (!(curgameparms.flags & 0x10000000) && escort.state->timer <= 0.0f) {
        text = IGM_TEXT(458, igmEscortDied);
        textSelect(1);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, menuitem_fgcol, menuitem_bgcol);
        y += (fontflags & 1) ? (curfont->height >> 1) : curfont->height;
    }
    if (*currentplayer == 0) {
        drawRetryQuit(window.ywide ? window.y1 - 30 : window.y1 - 56);
    }
    textSelect(font);
}
void drawEscortNotCompleted(void) {
}

typedef struct {
    u8 pad0[248];
    int kills;
} DlsChr;

typedef struct {
    u8 pad0[352];
    DlsChr *chr;
} DlsProp;

typedef struct {
    u8 pad0[384];
    DlsProp *prop;
} DlsPlayer;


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
        y += ((fontflags & 1) ? (curfont->height >> 1) : curfont->height) + (window.ywide ? 4 : 16);
        text = (lvlevelnum == 8) ? IGM_TEXT(1131, igmLastStandDoomed) : IGM_TEXT(1132, igmLastStandDefend);
        guiDrawFormattedText(text, 0, y, 1, menuitem_fgcol, menuitem_bgcol);
    } else {
        text = IGM_TEXT(460, igmGameOver);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, 0x7f202080, 0x50);
        y += ((fontflags & 1) ? (curfont->height >> 1) : curfont->height) + (window.ywide ? 4 : 16);
        textSelect(1);
        text = IGM_TEXT(463, igmYourScore);
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, menuitem_fgcol, menuitem_bgcol);
        y += ((fontflags & 1) ? (curfont->height >> 1) : curfont->height) + 1;
        textSelect(2);
        text = vafmt(igmFmtD, ((DlsPlayer *)currentplayer)->prop->chr->kills);
        fontflags |= 2;
        width = textWidth(text);
        textOutline(window.xc - width / 2, y, text, 0x40787880, 0x5080);
        fontflags &= ~2;
        if (*currentplayer == 0) {
            drawRetryQuit(window.ywide ? window.y1 - 30 : window.y1 - 56);
        }
    }
}
void scores_pageGfx(void) {
    IgmParms *p = &igmparms[*currentplayer];
    int gt = ((int *)&curgameparms)[18];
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
static void scores_pageTick(void) {
    int gt = ((int *)&curgameparms)[18];
    if ((gt == 4 || gt == 6) && !(*currentplayer)) {
        tickRetryQuit();
    }
}
typedef struct {
    void (*tick)(MenuPage *);
    void (*draw)(MenuPage *);
    u16 title;
    u16 padA;
    void (*overlay)(MenuPage *);
} IgmDrawableItem;

int dlSetBlend(int mode);
int dlSetDitherMatrix(int mode);
void drawStats(void);
void drawAwards(void);
void topmenuGfx(MenuPage *page);

void main_pageGfx(MenuPage *page) {
    IgmParms *parms = &igmparms[*currentplayer];
    IgmDrawableItem *item;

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
        const char *message = igmPauseText + 0x350;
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
    item = (IgmDrawableItem *)parms->items[parms->cur];
    if (item != 0) {
        if (item->draw != 0) {
            item->draw(page);
        }
        if (item->overlay != 0) {
            item->overlay(page);
        }
    }
}
static void main_pageTick(MenuPage *page) {
    IgmParms *p = &igmparms[*currentplayer];
    if (gamestate < 5) {
        if (p->pending[p->cur] != 0) {
            p->items[p->cur] = p->pending[p->cur];
            p->pending[p->cur] = 0;
            page->title = p->items[p->cur]->title;
        }
        if (p->prev != p->cur) {
            if (p->items[p->cur] != 0) {
                page->title = p->items[p->cur]->title;
            }
            p->prev = p->cur;
        }
        if (!(p->flags & 2)) {
            if (p->unk2 == 0) {
                topmenuTick(page);
            }
            if (p->items[p->cur] != 0 && p->items[p->cur]->tick != 0) {
                p->items[p->cur]->tick(page);
            }
        }
        if (!(p->flags & 4) && p->unk2 == 0 && gamestate == 3 && (joyNewBut(*currentplayer) & 0x910)) {
            if (!((joyNewBut(*currentplayer) & 0x10) && (p->flags & 2))) {
                ingamemenuExit(*front);
            }
        } else if (p->unk2 == 0 && (joyNewBut(*currentplayer) & 0x800) && (p->flags & 8)) {
            ingamemenuExit(*front);
        }
    }
}

void ingamemenuPreload(void) {
    guiPreload();
}

void ingamemenuRestart(void) {
    guiRestart();
    menuitem_fgcol = 0x64646480;
    menuitem_bgcol = 0x40;
    menuitem_normalfont = (ilinkGetNumLocalPlayers() > 1) ? 1 : 2;
    menuitem_bigfont = (ilinkGetNumLocalPlayers() > 1) ? 2 : 2;
    memset(igmparms, 0, sizeof(igmparms));
    pauseplayer = -1;
}
void ingamemenuReset(void) {
    mainsetupmenu_items[0].padA |= 0x240;
    ingamemenuRestart();
}
int gameModeDisplayRank(void);

void ingamemenuRoot(int player) {
    IgmParms *p = &igmparms[player];
    p->unk0 = 64;
    p->flags &= 3;
    if (gamestate != 4) p->unk0 |= 512;
    if (curgameparms.mode == 6 || curgameparms.mode == 7 || (curgameparms.flags & 32)) {
        p->unk0 |= 2;
        p->unk0 |= 4;
        p->unk0 |= 512;
        if (curgameparms.flags & 32) p->unk0 |= 1;
    }
    if (!gameModeDisplayRank()) p->unk0 |= 8;
    if (curgameparms.flags & 32) {
        switch (curgameparms.challenge) {
        case 0: case 1: case 2: case 3: case 4: case 5:
        case 8: case 9: case 10: case 11:
        case 15: case 16: case 17: case 25: case 26:
            p->unk0 |= 8;
            break;
        }
    }
    if (curgameparms.mode != 7) p->unk0 |= 16;
    if (!(curgameparms.flags & 32)) p->unk0 |= 32;
    if (gamestate == 4) p->flags |= 4;
    if (curgameparms.mode == 7 && players[player].state == 4) p->flags |= 4;
    if (p->flags & 4) {
        p->unk0 |= 128;
        p->unk0 |= 256;
        if (curgameparms.mode == 1 || (curgameparms.flags & 32)) p->unk0 |= 512;
        switch (curgameparms.mode) {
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
        p->unk0 |= 0x20f;
    } else if (curgameparms.mode == 0) {
        p->cur = 7;
    } else if (lvnumplayers >= 2 && player == pauseplayer) {
        p->cur = 6;
    } else if ((curgameparms.flags & 32) && gamestate >= 4) {
        p->cur = 5;
    } else if (curgameparms.mode == 7 && gamestate >= 4) {
        p->cur = 4;
    } else {
        p->cur = 3;
        while ((p->unk0 >> p->cur) & 1) p->cur++;
    }
    p->prev = 10;
}
__asm__("\t.pushsection .rodata,\"a\",@progbits\n\t.p2align 4\n\t.popsection\n");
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
    p->unk2 = 0;
}
void ingamemenuStart(int player) {
    if ((igmparms[player].flags & 3) == 3) {
        soundStart(222, 0);
    }
    igmparms[player].tabTimer = 0;
    igmparms[player].flags = 1;
    ingamemenuRoot(player);
    frontSet(player);
    ((IgmFront *)front)->numpages = 0;
    ((IgmFront *)front)->joyflags = 0;
    frontPageSet(0, &main_page);
    ((IgmFront *)front)->unk28 = 0;
    ((IgmFront *)front)->joyflags &= ~1;
    setRootPages(player);
}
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

void ingamemenuClear(int player) {
    frontGet(player)->numpages = 0;
    frontGet(player)->joyflags = 0;
    igmparms[player].flags &= ~3;
}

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
void ingamemenuEnd(void) {
}

