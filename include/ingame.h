#ifndef INGAME_H
#define INGAME_H

#include "ingame_layout.h"
#include "types.h"

typedef struct {
    u16 tabMask;
    s16 pauseDelay;
    u16 cur;
    u16 prev;
    u16 flags;
    u16 tabTimer;
    IgmItem *items[10];
    IgmItem *pending[10];
} IgmParms;

typedef struct {
    int values[19];
} SavedControls;

void topmenuTick(MenuPage *page);
void topmenuGfx(MenuPage *page);
void inPage(int player, IgmItem *item);
void outPage(int player, IgmItem *item);
void ingameMenutick(MenuPage *page, void *menu);
void drawRankingsTable(int cur);
void controlOnChange(GameVar *var);

extern int confirmendgame_menu[];
extern IgmItem confirmendgame_page[];
extern u16 controls_list[];
extern int controls_menu[];
extern ControlItem controlsmenu_items[];
extern int controlsorder[];
extern int disp_analogstick[];
extern int disp_buttons[];
extern int endgame_menu[];
extern IgmItem endgame_page[];
extern const char *endgamemenu_items[];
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
extern IgmItem mainsetupmenu_items[];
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

extern u16 prefsmenu_items16[] __asm__("prefsmenu_items");
#ifdef VERSION_US_1_1
extern const char *ingameFixedgunname __asm__("fixedgunname");
#endif
#if !(defined(VERSION_US_1_1))
extern short ingameFixedgunname __asm__("fixedgunname");
#endif
extern int ingameGameframe __asm__("gameframe");
extern EscortInfo ingameEscort __asm__("escort");

#endif
