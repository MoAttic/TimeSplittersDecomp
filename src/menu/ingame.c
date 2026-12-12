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
    u8 pad0[80];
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
typedef struct {
    int value;
    u8 pad[32];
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
    int pad10;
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
void ingamemenuExit(int a0);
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
__asm__(".include \"asm/fn/topmenuGfx.s\"");
void inPage(int player, IgmItem *item) {
    IgmParms *p = &igmparms[player];
    p->pending[p->cur] = item;
    soundStart(140, 0);
    p->unk2++;
}

void outPage(int player, IgmItem *item) {
    IgmParms *p = &igmparms[player];
    p->pending[p->cur] = item;
    soundStart(142, 0);
    p->unk2--;
}
__asm__(".include \"asm/fn/ingame_menutick.s\"");
__asm__(".include \"asm/fn/drawRankingsTable.s\"");
extern GameVar gv_controls[];
extern int controlsorder[];
extern int gc_buttons[];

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
#ifndef VERSION_US_1_1
__asm__(".include \"asm/fn/customcontrols_makemenu.s\"");
#endif
__asm__(".include \"asm/fn/setupcontrols_pageGfx.s\"");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/fn/setupcontrols_pageTick.s\"");
#else
extern int controls_menu[];
extern SavedControls savecustomcontrols[];
void customcontrols_makemenu(MenuPage *page);

void setupcontrols_pageTick(MenuPage *page) {
    customcontrols_makemenu(page);
    if (((IgmPlayer *)currentplayer)->controls[0] != 0) {
        ((IgmFront *)front)->joyflags &= ~0x30;
    } else if (joyNewBut(*currentplayer) & 0x10) {
        *(SavedControls *)((IgmPlayer *)currentplayer)->bindings = savecustomcontrols[*currentplayer];
        *(SavedControls *)(((IgmPlayer *)currentplayer)->controls + 2) = savecustomcontrols[*currentplayer];
    }
    ingame_menutick(page, controls_menu);
}
#endif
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
extern IgmItem setupcontrols_page[];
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
__asm__(".include \"asm/fn/drawStats.s\"");
__asm__(".include \"asm/fn/drawAwards.s\"");
typedef struct {
    int pad[3];
    int height;
} IgmFont;

extern unsigned char fontflags;
extern IgmFont *curfont;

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
__asm__(".include \"asm/fn/challenge_pageGfx.s\"");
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
__asm__(".set igmYourScore, igmPauseText - 0x58");
extern const char igmYourScore[];
#define IGM_TEXT(index, english) (english)
#else
#define IGM_TEXT(index, english) (languages[cur_language][index])
#endif
extern int gameframe;
extern int tickframenum;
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
__asm__(".include \"asm/data/menu/ingame.c.0/rodata.07b8_09b0.s\"");
#else
__asm__(".include \"asm/data/menu/ingame.c.0/rodata.0088_0120.s\"");
#endif
extern int gameframe;
char *gameFormatBagTagTime(int t);
int guiDrawFormattedText(const char *text, int x, int y, int a, u32 fg, u32 bg);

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

extern const char igmFmtD[];
int guiDrawFormattedText(const char *text, int x, int y, int a, u32 fg, u32 bg);
char *vafmt(const char *fmt, ...);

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
void dlFillRectangle(int x0, int y0, int x1, int y1, u32 colour);
void menuitemHighlight(MenuPage *page);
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
__asm__(".include \"asm/fn/ingamemenuRoot.s\"");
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

