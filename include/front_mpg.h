#ifndef FRONT_MPG_H
#define FRONT_MPG_H

#include "front_layout.h"
#include "front_mpg_layout.h"
#include "music_layout.h"

/**
 * Callback of a multiplayer front end page.
 *
 * @behavior Stored in a FrontMpgPageDef and called by the front end with the open page. Callbacks
 *     that take no page are stored through a cast and ignore the argument.
 */
typedef void (*FrontMpgPageFunc)(PageInfo *page);

/**
 * Static definition of a multiplayer front end page, the 16 bytes the front end reads as a PageDef.
 *
 * @behavior frontPageSet queues a definition, frontTick runs tick each frame and frontGfx runs draw
 *     before the page boxes and drawAfter after them.
 */
typedef struct {
    /** Per frame function, or null. */
    FrontMpgPageFunc tick;
    /** Draw function run before the page boxes, or null. */
    FrontMpgPageFunc draw;
    /**
     * Box focused on entry. pageIn writes the current focus back so that it is restored, and some
     * pages reuse it to keep the chosen game mode or player count.
     */
    u16 firstbox;
    /** Draw function run after the page boxes, or null. */
    FrontMpgPageFunc drawAfter;
} FrontMpgPageDef;

void setStates(int s);
void makemtreeTitle(void);
void pageRoot(void);
void pageOut(void);
void pageIn(PageInfo *page);
void pageSetTitle(void *title);
void pageSet(void *title, void *def);
void splitMessageStart(int idx, int val, const char *str);
void splitMessageClear(int idx);
void splitMessageDraw(int idx);
int splitMessageTick(int idx);
void setWindow(int player, int players, int draw);
void splitpageDraw(PageInfo *page, FrontMpgPageDef *def);
void splitpageTick(PageInfo *page, FrontMpgPageDef *def);
void splitpageInit(void *def);
void displayOffsetXOnChange(int *val);
void musicVolumeOnChange(void);
char *cheatOption(int idx);
void frontStartMessage(int arg, unsigned char *text, int colour, int (*func)(int));
char *getPlayerDialogTitle(int player, const char *title);
char *getPlayerSignOnMessage(int player, const char *message);
void signonLoadRetry(void *p);
void signonLoadStart(void *p);
void corruptLoadMessage(int player);
int signonLoadTick(int player);
void signonUpdateStart(int player);
int signonUpdateTick(int player);
void signonDeleteStart(int player);
int signonDeleteTick(int player);
int frontmpgGetGunComboNum(int idx);
int weaponsetAvail(int set);
void weaponSetDec(void);
void weaponSetInc(void);
void weaponsPageDraw(PageInfo *page);
int checkNoGuns(void);
void weaponsPageTick(PageInfo *page);
void chrsetsPageDraw(PageInfo *page);
void botsetInit(int set);
void chrsetDec(void);
void chrsetInc(void);
void chrsetsPageTick(PageInfo *page);
void checkUnavailableThings(void);
int numAllowedTeams(void);
void checkAllowedTeams(void);
int countBots(int team);
int selectableTeam(int team);
int onlyoneselectableteam(void);
int checkOkToGo(void);
void drawTeamPlayers(int team, int *x, int y);
void drawTeamBots(int team, int *x, int y, int flag);
void drawBotSet(int x, int y);
void drawLittleGuys(void);
void drawWarning(int x, int y, char *msg);
void audiovideoPageDraw(PageInfo *page);
void audiovideoPageTick(PageInfo *page);
void tlhAdjustChrPosition(CharProp *p);
void selectChar(int player, int chr);
void rotateChar(CharProp *p, float angle);
void drawChar(CharProp *p);
void drawSelectCharArrows(int y, char *text);
void chrplayerPageDraw(PageInfo *page);
void resetchrprops(void);
void chrplayerPageTick(PageInfo *page);
void characterselectPageDraw(PageInfo *page);
void characterselectPageDrawAfter(void);
void characterselectPageTick(PageInfo *page);
void fxCreateStage(int player);
void fxSelectCharReset(void);
void fxSelectCharLeft(int story);
void fxSelectCharRight(int story);
void actingsoundStop(int idx);
void fxSelectCharInit(int player, int chr);
void fxSelectCharTick(int story);
void fxSelectCharGfx(void);
void fxSelectCharFlashInit(int idx);
void gameoptionsMake(void);
void getGameModeOptions(int idx);
void storeGameModeOptions(int idx);
void arcadeoptionsPageDraw(PageInfo *page);
void arcadeoptionsPageTick(PageInfo *page);
void cheatOnChange(int *val);
void cheatsPageDraw(PageInfo *page);
void cheatsPageTick(PageInfo *page);
void arcadeMmloadPageDraw(PageInfo *page);
void arcadeMmloadPageTick(PageInfo *page);
void arcadePageDraw(PageInfo *page);
void arcadePageTick(PageInfo *page);
void storychrselPageDraw(PageInfo *page);
void storychrselPageTick(PageInfo *page);
void storychrPageDraw(PageInfo *page);
void storychrPageTick(PageInfo *page);
void storyPageDraw(PageInfo *page);
int storyDifficultyAvail(int lvl, int diff);
void challengechrPageDraw(PageInfo *page);
void challengechrPageTick(PageInfo *page);
void challengePageDraw(PageInfo *page);
void statisticsPageDraw(PageInfo *page);
void statisticsPageTick(PageInfo *page);
void gametypePageDraw(PageInfo *page);
void gametypePageTick(PageInfo *page);
void makesignonmenu(void);
void signonplrPageDraw(PageInfo *input);
void signonplrPageTick(PageInfo *page);
void signonPageDrawBefore(PageInfo *page);
void soZoomStart(int player);
void soZoomGfx(void);
void signonPageDrawAfter(void);
void signonPageTick(PageInfo *page);
void nplayersPageGfx(PageInfo *page);
void nplayersPageTick(PageInfo *page);
void setlastgamemodepage(void);
int setStatsUpdatePage(void);
void statsupdatePageDraw(PageInfo *page);
void statsupdatePageTick(PageInfo *page);
int goodiesGetMisc(void);
int goodiesGetLevels(void);
int goodiesGetBotSets(void);
void frontmpgStoreGoodies(void);
int frontmpgNewGoodies(void);
char *getNextGoodieString(void);
void goodieMessage(char *msg);
void goodiesPageGfx(void);
void goodiesPageTick(void);
void frontmpgSetGoodiesPage(void);
void demoplaybackTick(void);
void frontmpgMake(void);
void frontmpgPreload(void);
void frontmpgReset(void);
void frontmpgEnd(void);
void frontmpgSetFlags(int flags);
void settingsToMenus(void);
void menusToSettings(void);
void frontmpgStartGame(void);
void animStopImmediately(void);
void animTick(PageInfo *page);

extern int actingsound[];
extern int animplayed[][80];
extern char arcadeCheats[];
extern char arcadeOptionsTitle[];
extern char arcadeTitle[];
extern FrontMpgPageDef arcade_mmload_page;
extern FrontMpgPageDef arcade_page;
extern int arcadelevels[];
extern FrontMpgPageDef arcadeoptions_page;
extern char attackersLabel[];
extern FrontMpgPageDef audiovideo_page;
extern char badLoadFormat[];
extern char badLoadPrompt[];
extern char botsCustom[];
extern char botsLeft[];
extern char botsList[];
extern char botsModeWarn[];
extern char botsPreset[];
extern char botsRight[];
extern char botsWarn[];
extern FrontMpgPageDef challengechr_page;
extern u8 characterorder[64];
extern FrontMpgPageDef characterselect_page;
extern FrontMpgPageDef cheats_page;
extern char chrSetText126[];
extern char chrSetText168[];
extern char chrSetText169[];
extern char chrSetText170[];
extern char chrSetText171[];
extern char chrSetText172[];
extern char chrSetText173[];
extern char chrSetText420[];
extern int chrgridcol;
extern int chrgridfirstcol;
extern int chrgridrow;
extern int chrlist[];
extern int chrlistnum;
extern int chrlistrow;
extern int chrlistrowtop;
extern int chrmovefromcol;
extern int chrmovefromrow;
extern FrontMpgPageDef chrplayer_page;
extern CharProp *chrprops[4];
extern int chrselflags;
extern FrontMpgPageDef chrsets_page;
extern u8 curdemo;
extern char customLabel[];
extern char customSetFormat[];
extern char customWeaponLabel[];
extern signed char custombotsets[3][10];
extern char defendersLabel[];
extern char deleteLoad[];
extern char deleteMismatch[];
extern char deletePrompt[];
extern char deleteSave[];
extern char editMapTitle[];
extern char emptyFormat[];
extern char *emptySignOnMessage(int player, const char *message);
extern char favouriteLabel[];
extern int fe_animation_list[][5];
extern int fe_propanim[][4];
extern int frontmpg_numplayers;
extern char fullFormat[];
extern char signonFullFormat[];
extern int fxCameraFlash[];
extern float fxCameraFlashScalar[];
extern int fxCurChr[4];
extern int fxNewChr[4];
extern int fxSelect[4];
extern float fxStageAlt[4];
extern int fxStageDirection[4];
extern float fxStageOffset[4];
extern float fxStageScalar[4];
extern int fxStageSkip[4];
extern char gameTypeExtra[];
extern char gameTypeHint[];
extern char gameTypeTitle[];
extern GameParams gameparms;
extern FrontMpgPageDef gametype_page;
extern u8 gmtab[][2];
extern char goodieContinueText[];
extern char *goodiemsg;
extern int goodiemsgtimer;
extern u32 goodies_availablechrs[3];
extern int goodies_botsets;
extern int goodies_cheats;
extern int goodies_levels;
extern u8 goodies_misc;
extern FrontMpgPageDef goodies_page;
extern u32 goodies_playablechrs[3];
extern int gundrawflag[4];
extern int gundrawflag2[4];
extern int gunzlist[];
extern int gunzlistnum;
extern int gunzlistrow;
extern int gunzlistrowtop;
extern int gunzpack[];
extern GameVarUnits gv_cheat;
extern GameVarUnits gv_cheats[];
extern GameVarUnits gv_chrset;
extern GameVarUnits gv_dispradar;
extern GameVarUnits gv_friendfire;
extern GameVarUnits gv_handicaps;
extern GameVarUnits gv_killlimit;
extern MusicGameVar gv_musicvolume;
extern GameVarUnits gv_oneshotkill;
extern GameVarUnits gv_scorelimit;
extern GameVarUnits gv_scoremethod;
extern int gv_soundvolume[];
extern GameVarUnits gv_spawngun;
extern StatsOption gv_statsplayer;
extern GameVarUnits gv_teamplay;
extern GameVarUnits gv_timelimit;
extern GameVarUnits gv_useteamstarts;
extern GameVarUnits gv_weaponset;
extern char handicapTitle[];
extern u16 lastfocus[4];
extern char listLabel[];
extern char loadMapTitle[];
extern char loadedPrompt[];
extern char mapMakerName[];
extern MpgState mpg;
extern MsgBox msgboxes[];
extern int mtreepos;
extern char mtreetitle[];
extern u8 needOpponents[];
extern u8 needPlayers[];
extern u8 needStarts[];
extern u8 needTeamMates[];
extern char noScore[];
extern FrontMpgPageDef nplayers_page;
extern char optionsEdit[];
extern char optionsMinutes[];
extern char optionsPoints[];
extern char optionsTitle[];
extern char playerDialogTitleFormat[];
extern char playerSignOnFormat[];
extern int playerteams[];
extern unsigned char plrnewname[4][30];
extern char presetLabel[];
extern int propdrawflag[4];
extern char removedFormat[];
extern char replacePrompt[];
extern char s_audiovideo[];
extern char s_bots[];
extern char s_cheats_menu[];
extern char s_cheats_on[];
extern char s_nobots[];
extern char s_select[];
extern char s_select_challenge[];
extern char s_select_level[];
extern char s_story[];
extern char savingTitle[];
extern char signonLoadTitle[];
extern char signonLoadingText[];
extern char signonPath[];
extern char signonPlayerFormat[];
extern char signonPlayerHint[];
extern char signonTitle[];
extern void *signon_buf;
extern FrontMpgPageDef signon_page;
extern u8 signondelete;
extern u8 signonids[];
extern int signonloadfileid;
extern u8 signonmessage;
extern FrontMpgPageDef signonplr_page;
extern u8 signontodelete;
extern char skipOption[];
extern int so_player;
extern u8 soupstate;
extern int sozoomframes;
extern int sozoomfrom[4];
extern int sozoomstarted;
extern FrontStage *stage[4];
extern u8 state[4];
extern char statisticsTitle[];
extern FrontMpgPageDef statistics_page;
extern char statsCat0[];
extern char statsPrompt[];
extern char statsTitle[];
extern char statsType0[];
extern char statsType1[];
extern char statsType2[];
extern char statsType3[];
extern FrontMpgPageDef statsupdate_page;
extern char storyCheats[];
extern FrontMpgPageDef storychr_page;
extern FrontMpgPageDef storychrsel_page;
extern u16 tofocus[4];
extern char unlockMessages[];
extern char updateTitle[];
extern char weaponsBack[];
extern char weaponsEdit[];
extern char weaponsTitle[];
extern FrontMpgPageDef weapons_page;

extern PageDef40 zoomboxes[];
extern int menuitem_fgcol;
extern int menuitem_bgcol;
extern FrontMpgChrDef chrs[];
extern int gunpresets[][5];
extern WindowInfo window;
extern u8 fontflags;
extern FontInfo *curfont;
extern char **languages[];
extern u32 selectedcheats;
extern FrontMpgPageDef story_page;
extern FrontMpgPageDef challenge_page;
extern char sDialogTitle[];
extern char sDialogMessage[];
extern char *getPlayerSignOnMessage(int player, const char *message);
extern int *mmtempbuffer;
extern u32 unlockedcheats;
extern int chrpresets[];
extern MpgSignon *signonarray;
extern void drawCharName(PageInfo *page, u16 id, char *name, int selected);
extern u8 flashalpha;
extern int joybutton[4];
extern unsigned int mcseq_flags;
extern void drawBotImage(float x, int image, float y, u32 colour) __asm__("guiDrawImage");
extern u8 quickflash;
extern void drawSelectCharArrows(int y, char *text);
#if defined(VERSION_US_1_1)
extern char *handicapstrings[];
#endif
#if !(defined(VERSION_US_1_1))
extern s16 handicapstrings[];
#endif
extern u32 allowedcheats;
extern int gamestate;
extern int firstmap;
extern int numdispfiles;
extern u8 mfstate;
extern unsigned int entrynum;
extern int curmapentry;
extern char titletop[];
extern char dispfiles[][34];
extern char mapPath[];
extern char mapSlotFmt[];
extern char badMapVersion[];
#if defined(VERSION_US_1_1)
extern char mapLoadTitle[];
extern char badDirectory[];
extern char noCard[];
extern char badMapData[];
extern char mapLoadFailed[];
#endif
extern signed char pcarray[];
extern char milesFmt[];
extern char speedFmt[];
#if defined(VERSION_US_1_1)
extern char *fixedgunname;
extern char timeLabel[];
extern char daysFmt[];
extern char hoursFmt[];
extern char minutesFmt[];
extern char secondsFmt[];
extern char gamesLabel[];
extern char killsLabel[];
extern char lossesLabel[];
extern char survivalLabel[];
extern char rapidKillsLabel[];
extern char streakLabel[];
extern char winsLabel[];
extern char noData[];
extern char notApplicable[];
extern char splittersLabel[];
extern char levelLabel[];
extern char gunLabel[];
extern char shotsLabel[];
extern char accuracyLabel[];
extern char headshotsLabel[];
extern char shotOffLabel[];
extern char punchedOffLabel[];
extern char glassLabel[];
extern char distanceLabel[];
extern char speedLabel[];
extern char awardsLabel[];
extern char noLevel[];
extern char noTime[];
extern char noGun[];
#endif
#if !(defined(VERSION_US_1_1))
extern s16 fixedgunname;
#endif
extern int *textbox;
extern float g_SinTable[];
#if defined(VERSION_US_1_1)
extern char txt[3][9];
#endif
#if !defined(VERSION_US_1_1)
extern char txt[3][32];
#endif

extern MenuDef mapfile_menu;
extern FrontMpgMenuItem mi_dirtop;
extern FrontMpgMenuItem mi_dirfile;
extern FrontMpgMenuItem mi_dirempty;
extern FrontMpgMenuItem mi_dirback;
extern MapEntry entryinfo;
#ifdef VERSION_US_1_1
#define FRONT_STAT_BASE "firstmap__003a2c30+96"
#elif defined(VERSION_EU)
#define FRONT_STAT_BASE "firstmap__003c8aa8+24"
#else
#define FRONT_STAT_BASE "firstmap__003ae840+24"
#endif
extern char fractionFmt[];
extern FrontState *front;
extern MTreeEntry mtree[];
extern SplitMsg splitmsgs[];
extern ChrSelSlot chrsel[];
extern GmOptions gmoptions[];
extern StoryEntry storydata[];
extern MpgSignonInfo signoninfo[];
extern GameVarUnits gv_dispx;
extern MenuDef story_menu;
extern FrontMpgMenuItem i0440[];
extern MenuDef challenge_menu;
extern FrontMpgMenuItem i0700[];
extern const WeaponSetUnlock weaponSetUnlock;
extern FrontStageCamera *currentplayer;
extern FrontGfxTag *gfxtag;
extern char deleteUnavailable[];
extern char duplicateFormat[];
extern char nameFormat[];
extern char changedFormat[];
extern const WeaponColours weaponColours;
extern MenuDef weapons_menu;
extern FrontMpgMenuItem i0600[];
extern MenuDef chrsets_menu;
extern FrontMpgMenuItem i0500[];
extern GameModeData gamemodedata[];
extern MenuDef audiovideo_menu;
extern FrontMpgMenuItem i04b00[];
extern CharProp *stageprop[4];
extern CharProp *gun[4];
extern CharProp *gun2[4];
extern MenuDef chrselect_main_menu;
extern MenuDef chrselect_main_menu_p234;
extern MenuDef chrselect_handicap_menu;
extern MenuDef chrselect_team_menu;
extern MenuDef chrselect_ready_waiting;
extern MenuDef chrselect_ready_go;
extern float theta[4][3];
extern float phi[4][3];
extern float lighty[4][3];
extern float fxStageSpeed[4];
extern int frontambient;
extern GameVarUnits gv_bagshoot;
extern FrontMpgMenuItem null_menuitem;
extern FrontMpgMenuItem i0410[];
extern FrontMpgMenuItem bagtag_menuitems[];
extern FrontMpgMenuItem ctf_menuitems[];
extern FrontMpgMenuItem deathmatch_menuitems[];
extern FrontMpgMenuItem escort_menuitems[];
extern FrontMpgMenuItem knockout_menuitems[];
extern FrontMpgMenuItem laststand_menuitems[];
extern MenuDef arcadeoptions_menu;
extern CheatList cheats_list;
extern MenuDef cheats_menu;
extern FrontMpgMenuItem cheats_mi[15];
extern CheatDef cheatdefs[];
extern MapDirectory *mapdir1;
#if defined(VERSION_US_1_1)
extern char sampleMaps[];
#endif
extern MenuDef arcade_menu1;
extern FrontMpgMenuItem i0400[];
extern int setup_tileset[];
extern MenuDef storychrsel_menu;
extern const WeaponSetUnlock storyDiffUnlock;
#if defined(VERSION_US_1_1)
extern char scoreLabel[];
#endif
extern StatsDisplay disp_statsplayer[];
extern StatsDisplay disp_statstype[];
extern StatsDisplay disp_statscat[];
extern StatsOption gv_statstype;
extern StatsOption gv_statscat;
#if !(defined(VERSION_US_1_1))
extern char timeFmt[];
#endif
extern char countFmt[];
extern char percentFmt[];
extern MenuDef statistics_menu;
extern char statsCat1[];
extern MenuDef gamemode_menu;
extern FrontMpgMenuItem i0300[];
extern FrontMpgMenuItem somi[];
extern FrontMpgMenuItem mi_signon;
extern FrontMpgMenuItem mi_signonnew;
extern FrontMpgMenuItem mi_signonload;
extern CheatList signonplr_list;
extern u8 signontobedeleted[4];
extern u8 signonload;
extern u8 signonsave;
extern CheatList signon_ready_waiting;
extern MenuDef signonplr_menu;
extern char duplicateNameFormat[];
extern char deleteSlotFormat[];
extern char deleteLocalFormat[];
extern FrontMpgMenuItem i0100[];
extern MenuDef nplayers_menu;
extern StatsDisplay disp_chrset[];
extern StatsDisplay disp_wpsets[];
extern int menuitem_normalfont;
extern int menuitem_bigfont;
extern int animRightTag[];

/* Caption tables of the menu options that other units define. */
extern GVDisp disp_none[];
extern GVDisp disp_onoff[];
extern GVDisp disp_yesno[];
extern StatsDisplay disp_tilesets[];

#ifdef VERSION_US_1_1
extern char *arcadechrsetnames[];
#endif
#ifdef VERSION_US_1_1
extern char *arcadegunsetnames[];
#endif
#ifndef VERSION_US_1_1
extern s16 arcadechrsetnames[];
#endif
#ifndef VERSION_US_1_1
extern s16 arcadegunsetnames[];
#endif

#endif
