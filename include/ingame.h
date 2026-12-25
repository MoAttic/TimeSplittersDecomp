#ifndef INGAME_H
#define INGAME_H

#include "front_layout.h"
#include "ingame_layout.h"
#include "types.h"

/**
 * Per player state of the in game pause and results menu: the current tab, the page shown under each tab and the menu
 * status flags.
 * @behavior Four static instances (igmparms), zeroed by ingamemenuRestart. ingamemenuStart, ingamemenuRoot and
 * setRootPages fill one in when a player's menu opens. The page pointers refer to static page data and are never freed.
 * @invariant cur is a tab number from 0 to 9, and tabs whose tabMask bit is set are skipped when switching.
 */
typedef struct {
    /**
     * Bit n set disables tab n. Tabs: 0 statistics, 1 and 2 rankings by character, 3 scores, 4 story, 5 challenge, 6
     * pause, 7 setup, 8 end game, 9 awards.
     */
    u16 tabMask;
    /**
     * Despite the name, the submenu depth: inPage increments it and outPage decrements it. Tab switching and closing
     * the menu are only allowed at 0.
     */
    s16 pauseDelay;
    /** Currently selected tab. */
    u16 cur;
    /** Tab seen by the previous tick, used to refocus the page on a change; ingamemenuRoot sets 10 to force this. */
    u16 prev;
    /**
     * Bit 0 menu started; bit 1 menu dismissed while the game stays paused (shows the waiting message); bit 2 results
     * menu that cannot simply be closed; bit 3 Start may leave the results menu.
     */
    u16 flags;
    /**
     * Frame counter reset on tab switches and menu start. topmenuGfx reads it together with flags as one word to blink
     * the press start title when flags bit 3 is set.
     */
    u16 tabTimer;
    /** Page currently shown under each tab, or null when the tab has no menu page. */
    IgmItem *items[10];
    /** Page to switch to under each tab on the next tick, or null when no change is queued. */
    IgmItem *pending[10];
} IgmParms;

/**
 * Snapshot of one player's button bindings, copied as a block so a custom control edit can be cancelled.
 * @behavior Held in the static savecustomcontrols array indexed by player. setup_pageTick saves it from the profile
 * when the custom controls page is opened; setupcontrols_pageTick copies it back to the live bindings and the profile
 * when the triangle button cancels.
 * @note It spans 19 words, one more than IgmPlayer declares for bindings; it matches PscControls.
 */
typedef struct {
    /** The 19 control binding words in PscControls order. */
    int values[19];
} SavedControls;

void topmenuTick(MenuPage *page);
void topmenuGfx(MenuPage *page);
void inPage(int player, IgmItem *item);
void outPage(int player, IgmItem *item);
void ingameMenutick(MenuPage *page, void *menu);
void drawRankingsTable(int cur);
void controlOnChange(GameVar *var);
void ingamemenuPreload(void);
void ingamemenuRestart(void);
void ingamemenuReset(void);
void ingamemenuStart(int player);
void ingamemenuPause(int player);
void ingamemenuCheckUnpause(void);
void ingamemenuEnd(void);

extern int confirmendgame_menu[];
extern IgmItem confirmendgame_page[];
extern u16 controls_list[];
extern int controls_menu[];
extern ControlItem controlsmenu_items[];
extern int controlsorder[];
extern GVDisp disp_analogstick[];
extern GVDisp disp_buttons[];
extern GVDisp disp_onoff[];
extern GVDisp disp_yesno[];
extern int endgame_menu[];
extern IgmItem endgame_page[];
extern ControlItem endgamemenu_items[];
extern int gc_buttons[];
extern GameVar gv_aimmode;
extern GameVar gv_autoaim;
extern GameVar gv_config;
extern GameVar gv_controls[];
extern GameVar gv_crouchmode;
extern GameVar gv_invlook;
extern GameVar gv_lookahead;
extern GameVar gv_vibmode;
extern GameVar gv_vibration;
extern GameVar gv_wpchange;
extern const char igmAwaitingPlayers[];
extern const char igmBack[];
extern const char igmBackEdit[];
extern const char igmBestScore[];
extern const char igmBestTime[];
extern const char igmBriefingAnkh[];
extern const char igmBriefingCursedArtifact[];
extern const char igmBriefingCyberbrain[];
extern const char igmBriefingCyborgPlans[];
extern const char igmBriefingDutyFree[];
extern const char igmBriefingGangFiles[];
extern const char igmBriefingJewels[];
extern const char igmBriefingRansom[];
extern const char igmBriefingRemains[];
extern const char igmCancel[];
extern const char igmComplete[];
extern const char igmEndGameText[];
extern const char igmEscortDied[];
extern const char igmEscortLose[];
extern const char igmEscortWin[];
extern const char igmFmtD[];
extern const char igmGameOver[];
extern const char igmLastStandDefend[];
extern const char igmLastStandDoomed[];
extern const char igmLastStandObjective[];
extern const char igmLevelCompleted[];
extern const char igmMissionBriefing[];
extern const char igmNewBestTime[];
extern const char igmNewScore[];
extern const char igmPauseText[];
extern const char igmPressStart[];
extern const char igmQuitText[];
extern const char igmRestartText[];
extern const char igmReturnToMapMakerText[];
extern const char igmStat1099[];
extern const char igmStat1102[];
extern const char igmStat1105[];
extern const char igmStat1108[];
extern const char igmStat1109[];
extern const char igmStat1110[];
extern const char igmStat1111[];
extern const char igmStat1112[];
extern const char igmStat1113[];
extern const char igmStat1114[];
extern const char igmStatTimes[];
extern const char igmStoryGameOver[];
extern const char igmYourScore[];
extern const char igmYourTime[];
extern const char igmYourTimeSoFar[];
extern int mainsetup_menu[];
extern IgmItem mainsetup_page[];
extern ControlItem mainsetupmenu_items[];
extern IgmItem pause_page[];
extern int pauseplayer;
extern SetupMenu prefs_menu;
extern IgmItem scores_page[];
extern SetupMenu setup_menu;
extern IgmItem setup_page[];
extern IgmItem setupcontrols_page[];

extern IgmPlayer *players;
extern int *currentplayer;
extern int gamestate;
extern int *front;
extern IngameGameParms curgameparms;
extern IgmWindow window;
#if !defined(VERSION_US_1_1)
extern char **languages[];
#endif
extern int menuitem_fgcol;
extern int menuitem_bgcol;
extern int menuitem_normalfont;
extern int menuitem_bigfont;
extern unsigned int tickframesi;
extern unsigned char fontflags;
extern IgmFont *curfont;
extern int tickframenum;
#if defined(VERSION_US_1_1)
extern char *topmenus[];
#endif
#if !(defined(VERSION_US_1_1))
extern s16 topmenus[];
#endif
extern RankChr *chrinfo;
extern u8 flashalpha;
extern ControlItem *highlightitem[];

extern IgmParms igmparms[4];
extern SavedControls savecustomcontrols[];

extern ControlItem prefsmenu_items[];
#ifdef VERSION_US_1_1
extern const char *fixedgunname;
#endif
#if !(defined(VERSION_US_1_1))
extern short fixedgunname;
#endif
extern int gameframe;

#endif
