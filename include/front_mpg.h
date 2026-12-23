#ifndef FRONT_MPG_H
#define FRONT_MPG_H

#include "front_mpg_layout.h"
#include "music_layout.h"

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
void splitpageDraw(PageInfo *page, PageDef40 *def);
void splitpageTick(PageInfo *page, PageDef40 *def);
void splitpageInit(void *def);
void displayOffsetXOnChange(int *val);
void musicVolumeOnChange(void);
char *cheatOption(int idx);
int messageGetState(int idx);
void messagePageDraw(void);
int defaultmessagetick(int pad);
void messagePageTick(void);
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
extern PageDef40 arcade_mmload_page;
extern PageDef40 arcade_page;
extern int arcadelevels[];
extern PageDef40 arcadeoptions_page;
extern char attackersLabel[];
extern PageDef40 audiovideo_page;
extern char badLoadFormat[];
extern char badLoadPrompt[];
extern char botsCustom[];
extern char botsLeft[];
extern char botsList[];
extern char botsModeWarn[];
extern char botsPreset[];
extern char botsRight[];
extern char botsWarn[];
extern PageDef40 challengechr_page;
extern u8 characterorder[64];
extern PageDef40 characterselect_page;
extern PageDef40 cheats_page;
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
extern PageDef40 chrplayer_page;
extern CharProp *chrprops[4];
extern int chrselflags;
extern PageDef40 chrsets_page;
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
extern PageDef40 gametype_page;
extern u8 gmtab[][2];
extern char goodieContinueText[];
extern char *goodiemsg;
extern int goodiemsgtimer;
extern u32 goodies_availablechrs[3];
extern int goodies_botsets;
extern int goodies_cheats;
extern int goodies_levels;
extern u8 goodies_misc;
extern PageDef40 goodies_page;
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
extern char message_page__00348878[];
extern char message_page__00353a80[];
extern char message_page__00353e18[];
extern MpgState mpg;
extern MsgBox msgboxes[];
extern int mtreepos;
extern char mtreetitle[];
extern u8 needOpponents[];
extern u8 needPlayers[];
extern u8 needStarts[];
extern u8 needTeamMates[];
extern char noFavourite[];
extern char noScore[];
extern PageDef40 nplayers_page;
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
extern PageDef40 signon_page;
extern u8 signondelete;
extern u8 signonids[];
extern int signonloadfileid;
extern u8 signonmessage;
extern PageDef40 signonplr_page;
extern u8 signontodelete;
extern char skipOption[];
extern int so_player;
extern u8 soupstate;
extern int sozoomframes;
extern int sozoomfrom[4];
extern int sozoomstarted;
extern FrontStage *stage[4];
extern u8 state__003aff28[4];
extern u8 state__003ca130[4];
extern char statisticsTitle[];
extern PageDef40 statistics_page;
extern char statsCat0[];
extern char statsPrompt[];
extern char statsTitle[];
extern char statsType0[];
extern char statsType1[];
extern char statsType2[];
extern char statsType3[];
extern PageDef40 statsupdate_page;
extern char storyCheats[];
extern PageDef40 storychr_page;
extern PageDef40 storychrsel_page;
extern u16 tofocus[4];
extern char unlockMessages[];
extern char updateTitle[];
extern char weaponsBack[];
extern char weaponsEdit[];
extern char weaponsTitle[];
extern PageDef40 weapons_page;

extern MsgBox msgboxes[];
extern PageDef40 zoomboxes[];
extern int menuitem_fgcol;
extern int menuitem_bgcol;
extern FrontMpgChrDef chrs[];
extern int mtreepos;
extern u16 tofocus[4];
extern char mtreetitle[];
#if defined(VERSION_EU)
extern u8 state__003ca130[4];
#endif
#if !(defined(VERSION_EU)) && (defined(VERSION_US_1_1))
extern u8 state[4];
#endif
#if !(defined(VERSION_EU)) && !((defined(VERSION_US_1_1)))
extern u8 state__003aff28[4];
#endif
extern GameVarUnits gv_weaponset;
extern GameVarUnits gv_chrset;
extern GameVarUnits gv_teamplay;
extern GameVarUnits gv_friendfire;
extern GameVarUnits gv_dispradar;
extern GameVarUnits gv_timelimit;
extern GameVarUnits gv_killlimit;
extern GameVarUnits gv_scoremethod;
extern GameVarUnits gv_scorelimit;
extern GameVarUnits gv_oneshotkill;
extern int gunpresets[][5];
extern int gunzpack[];
extern int so_player;
extern WindowInfo window;
extern u8 fontflags;
extern FontInfo *curfont;
extern char **languages[];
extern MpgState mpg;
extern u32 selectedcheats;
extern int frontmpg_numplayers;
extern GameParams gameparms;
extern PageDef40 characterselect_page;
extern PageDef40 storychr_page;
extern PageDef40 challengechr_page;
extern PageDef40 gametype_page;
extern PageDef40 arcadeoptions_page;
extern PageDef40 signon_page;
extern PageDef40 nplayers_page;
extern PageDef40 signonplr_page;
extern PageDef40 goodies_page;
extern PageDef40 cheats_page;
extern PageDef40 statsupdate_page;
extern u8 signondelete;
extern u8 signonmessage;
extern int sozoomframes;
extern int sozoomstarted;
extern int sozoomfrom[4];
#if defined(VERSION_EU)
extern PageDef40 story_page __asm__("story_page__003551a0");
extern PageDef40 challenge_page __asm__("challenge_page__00355250");
#endif
#if !(defined(VERSION_EU)) && (defined(VERSION_US_1_1))
extern PageDef40 story_page __asm__("story_page__00349c00");
extern PageDef40 challenge_page __asm__("challenge_page__00349cb0");
#endif
#if !(defined(VERSION_EU)) && !((defined(VERSION_US_1_1)))
extern PageDef40 story_page __asm__("story_page__00354e08");
extern PageDef40 challenge_page __asm__("challenge_page__00354eb8");
#endif
extern PageDef40 chrplayer_page;
extern PageDef40 storychrsel_page;
extern int frontmpg_numplayers;
extern char dialogTitle[] __asm__("sDialogTitle.187");
extern char signOnMessage[] __asm__("sDialogMessage.191");
extern char *signOnMessageCall(int player, const char *message) __asm__("getPlayerSignOnMessage");
extern int *frontMpgMmtempbuffer __asm__("mmtempbuffer");
extern u32 unlockedcheats;
extern u8 soupstate;
extern int actingsound[];
extern int fxCameraFlash[];
extern float fxCameraFlashScalar[];
extern int goodies_cheats;
extern int goodies_levels;
extern int goodies_botsets;
extern u8 goodies_misc;
extern int goodiemsgtimer;
extern char *goodiemsg;
extern u32 goodies_availablechrs[3];
extern u32 goodies_playablechrs[3];
extern u8 characterorder[64];
extern int chrpresets[];
extern signed char custombotsets[3][10];
extern GameVarUnits gv_cheats[];
extern u32 selectedcheats;
extern MpgSignon *signonarray;
extern void drawCharNameCall(PageInfo *page, u16 id, char *name, int selected) __asm__("drawCharName");
extern u8 flashalpha;
#if defined(VERSION_US_1_1)
extern char s_cheats_on[];
extern char s_cheats_menu[];
extern char s_select[];
extern char s_select_level[];
extern char s_select_challenge[];
#endif
extern int split_joybutton[4] __asm__("joybutton.147");
#if defined(VERSION_US_1_1)
extern char message_page__00348878[];
#endif
#if !(defined(VERSION_US_1_1)) && (defined(VERSION_EU))
extern char message_page__00353e18[];
#endif
#if !(defined(VERSION_US_1_1)) && !((defined(VERSION_EU)))
extern char message_page__00353a80[];
#endif
extern void *signon_buf;
extern int signonloadfileid;
extern unsigned int frontMpgMcseqFlags __asm__("mcseq_flags");
extern u8 signontodelete;
extern PageDef40 weapons_page;
extern void drawBotImage(float x, int image, float y, u32 colour) __asm__("guiDrawImage");
extern PageDef40 chrsets_page;
extern GameVarUnits gv_useteamstarts;
extern int playerteams[];
extern u8 quickflash;
extern PageDef40 audiovideo_page;
extern int fe_animation_list[][5];
extern FrontStage *stage[4];
extern float fxStageOffset[4];
extern void drawSelectCharArrowsCall(int y, char *text) __asm__("drawSelectCharArrows");
#if defined(VERSION_US_1_1)
extern char *handicapstrings[];
#endif
#if !(defined(VERSION_US_1_1))
extern s16 handicapstrings[];
#endif
extern u32 allowedcheats;
extern float fxStageAlt[4];
extern int gamestate;
extern PageDef40 chrsets_page;
extern GameVarUnits gv_cheat;
#if defined(VERSION_EU)
extern int firstmap __asm__("firstmap__003c8aa8");
extern int numdispfiles __asm__("numdispfiles__003ca17c");
extern u8 mfstate __asm__("mfstate__003ca180");
#endif
#if !(defined(VERSION_EU)) && (defined(VERSION_US_1_1))
extern int firstmap __asm__("firstmap__003a2c30");
extern int numdispfiles __asm__("numdispfiles__003a466c");
extern u8 mfstate __asm__("mfstate__003a4670");
#endif
#if !(defined(VERSION_EU)) && !((defined(VERSION_US_1_1)))
extern int firstmap __asm__("firstmap__003ae840");
extern int numdispfiles __asm__("numdispfiles__003aff74");
extern u8 mfstate __asm__("mfstate__003aff78");
#endif
#if defined(VERSION_EU)
extern unsigned int entrynum __asm__("entrynum__003ca184");
extern int curmapentry __asm__("curmapentry__003ca188");
extern char titletop[] __asm__("titletop__01fbfa70");
extern char dispfiles[][34] __asm__("dispfiles__01fbfab0");
#endif
#if !(defined(VERSION_EU)) && (defined(VERSION_US_1_1))
extern unsigned int entrynum __asm__("entrynum__003a4674");
extern int curmapentry __asm__("curmapentry__003a4678");
extern char titletop[] __asm__("titletop__01fbb6c0");
extern char dispfiles[][34] __asm__("dispfiles__01fbb6e0");
#endif
#if !(defined(VERSION_EU)) && !((defined(VERSION_US_1_1)))
extern unsigned int entrynum __asm__("entrynum__003aff7c");
extern int curmapentry __asm__("curmapentry__003aff80");
extern char titletop[] __asm__("titletop__01fc2ff0");
extern char dispfiles[][34] __asm__("dispfiles__01fc3030");
#endif
#if defined(VERSION_US_1_1)
extern char mapLoadTitle[] __asm__("playerDialogTitleFormat+3096");
extern char mapPath[] __asm__("playerDialogTitleFormat+3120");
extern char badDirectory[] __asm__("playerDialogTitleFormat+3184");
extern char noCard[] __asm__("playerDialogTitleFormat+3216");
extern char mapSlotFmt[] __asm__("playerDialogTitleFormat+3256");
extern char badMapVersion[] __asm__("playerDialogTitleFormat+3272");
extern char badMapData[] __asm__("playerDialogTitleFormat+3320");
extern char mapLoadFailed[] __asm__("playerDialogTitleFormat+3360");
#endif
#if !(defined(VERSION_US_1_1))
extern char mapPath[] __asm__("playerDialogTitleFormat+1000");
extern char badMapVersion[] __asm__("playerDialogTitleFormat+1048");
#endif
#if !(defined(VERSION_US_1_1)) && defined(VERSION_EU)
extern char mapSlotFmt[] __asm__("firstmap__003c8aa8+8");
#endif
#if !(defined(VERSION_US_1_1)) && !(defined(VERSION_EU))
extern char mapSlotFmt[] __asm__("firstmap__003ae840+8");
#endif
extern PageDef40 arcade_mmload_page;
extern PageDef40 arcade_page;
extern u8 gmtab[][2];
#if defined(VERSION_EU)
extern GameVarUnits gv_tileset __asm__("gv_tileset__00354e98");
#endif
#if !(defined(VERSION_EU)) && (defined(VERSION_US_1_1))
extern GameVarUnits gv_tileset __asm__("gv_tileset__003498f8");
#endif
#if !(defined(VERSION_EU)) && !((defined(VERSION_US_1_1)))
extern GameVarUnits gv_tileset __asm__("gv_tileset__00354b00");
#endif
extern PageDef40 storychrsel_page;
extern signed char pcarray[];
#if defined(VERSION_US_1_1)
extern char *fixedgunname;
extern char timeLabel[] __asm__("playerDialogTitleFormat+3648");
extern char daysFmt[] __asm__("playerDialogTitleFormat+3664");
extern char hoursFmt[] __asm__("playerDialogTitleFormat+3680");
extern char minutesFmt[] __asm__("playerDialogTitleFormat+3696");
extern char secondsFmt[] __asm__("playerDialogTitleFormat+3712");
extern char gamesLabel[] __asm__("playerDialogTitleFormat+3728");
extern char killsLabel[] __asm__("playerDialogTitleFormat+3744");
extern char lossesLabel[] __asm__("playerDialogTitleFormat+3760");
extern char survivalLabel[] __asm__("playerDialogTitleFormat+3776");
extern char rapidKillsLabel[] __asm__("playerDialogTitleFormat+3808");
extern char streakLabel[] __asm__("playerDialogTitleFormat+3840");
extern char winsLabel[] __asm__("playerDialogTitleFormat+3864");
extern char noData[] __asm__("playerDialogTitleFormat+3880");
extern char notApplicable[] __asm__("playerDialogTitleFormat+3896");
extern char splittersLabel[] __asm__("playerDialogTitleFormat+3912");
extern char levelLabel[] __asm__("playerDialogTitleFormat+3944");
extern char gunLabel[] __asm__("playerDialogTitleFormat+3960");
extern char shotsLabel[] __asm__("playerDialogTitleFormat+3984");
extern char accuracyLabel[] __asm__("playerDialogTitleFormat+4008");
extern char headshotsLabel[] __asm__("playerDialogTitleFormat+4024");
extern char shotOffLabel[] __asm__("playerDialogTitleFormat+4040");
extern char punchedOffLabel[] __asm__("playerDialogTitleFormat+4056");
extern char glassLabel[] __asm__("playerDialogTitleFormat+4080");
extern char distanceLabel[] __asm__("playerDialogTitleFormat+4104");
extern char milesFmt[] __asm__("playerDialogTitleFormat+4128");
extern char speedLabel[] __asm__("playerDialogTitleFormat+4144");
extern char speedFmt[] __asm__("playerDialogTitleFormat+4160");
extern char awardsLabel[] __asm__("playerDialogTitleFormat+4176");
extern char noLevel[] __asm__("firstmap__003a2c30+80");
extern char noTime[] __asm__("firstmap__003a2c30+88");
extern char noGun[] __asm__("firstmap__003a2c30+112");
#endif
#if !(defined(VERSION_US_1_1))
extern s16 fixedgunname;
#endif
extern PageDef40 statistics_page;
extern u16 lastfocus[4];
extern unsigned char plrnewname[4][30];
extern int *textbox;
extern float g_SinTable[];
extern u16 lastfocus[4];
#if defined(VERSION_US_1_1)
extern char customSetNames[3][9] __asm__("txt.531");
#endif
extern PageDef40 arcade_page;
#if !defined(VERSION_US_1_1)
extern char customSetNames[3][32] __asm__("txt.537");
#endif

#ifdef VERSION_EU
extern MenuDef frontMpgMapfile_menu __asm__("mapfile_menu__00354bd8");
#elif defined(VERSION_US_1_1)
extern MenuDef frontMpgMapfile_menu __asm__("mapfile_menu__00349638");
#else
extern MenuDef frontMpgMapfile_menu __asm__("mapfile_menu__00354840");
#endif
#ifdef VERSION_EU
extern FrontMpgMenuItem mi_dirtop __asm__("mi_dirtop__00354da8");
extern FrontMpgMenuItem mi_dirfile __asm__("mi_dirfile__00354dc8");
extern FrontMpgMenuItem mi_dirempty __asm__("mi_dirempty__00354de8");
extern FrontMpgMenuItem frontMpgMi_dirback __asm__("mi_dirback__00354e08");
extern MapEntry frontMpgEntryinfo __asm__("entryinfo__01fbfc08");
#elif defined(VERSION_US_1_1)
extern FrontMpgMenuItem mi_dirtop __asm__("mi_dirtop__00349808");
extern FrontMpgMenuItem mi_dirfile __asm__("mi_dirfile__00349828");
extern FrontMpgMenuItem mi_dirempty __asm__("mi_dirempty__00349848");
extern FrontMpgMenuItem frontMpgMi_dirback __asm__("mi_dirback__00349868");
extern MapEntry frontMpgEntryinfo __asm__("entryinfo__01fbb838");
#else
extern FrontMpgMenuItem mi_dirtop __asm__("mi_dirtop__00354a10");
extern FrontMpgMenuItem mi_dirfile __asm__("mi_dirfile__00354a30");
extern FrontMpgMenuItem mi_dirempty __asm__("mi_dirempty__00354a50");
extern FrontMpgMenuItem frontMpgMi_dirback __asm__("mi_dirback__00354a70");
extern MapEntry frontMpgEntryinfo __asm__("entryinfo__01fc3188");
#endif
#ifdef VERSION_US_1_1
#define FRONT_STAT_BASE "firstmap__003a2c30+96"
#elif defined(VERSION_EU)
#define FRONT_STAT_BASE "firstmap__003c8aa8+24"
#else
#define FRONT_STAT_BASE "firstmap__003ae840+24"
#endif
#ifdef VERSION_US_1_1
extern char fractionFmt[] __asm__(FRONT_STAT_BASE "+24");
#else
extern char milesFmt[] __asm__(FRONT_STAT_BASE "+24");
extern char speedFmt[] __asm__(FRONT_STAT_BASE "+32");
extern char fractionFmt[] __asm__(FRONT_STAT_BASE "+16");
#endif
extern FrontState *frontMpgFront __asm__("front");
extern MTreeEntry mtree[];
extern SplitMsg splitmsgs[];
extern ChrSelSlot chrsel[];
extern GmOptions gmoptions[];
extern u32 frontMpgTickframenum __asm__("tickframenum");
extern StoryEntry storydata[];
extern MpgSignonInfo frontMpgSignoninfo[] __asm__("signoninfo");
extern FrontMpgGvVal gv_dispx;
extern MenuDef story_menu;
extern FrontMpgMenuItem i0440[];
extern MenuDef challenge_menu;
extern FrontMpgMenuItem i0700[];
extern const WeaponSetUnlock weaponSetUnlock;
extern DispDB frontMpgDb __asm__("db");
extern FrontStageCamera *frontMpgCurrentplayer __asm__("currentplayer");
extern FrontGfxTag *frontMpgGfxtag __asm__("gfxtag");
#if defined(VERSION_US_1_1)
extern char deleteUnavailable[];
#endif
#if !(defined(VERSION_US_1_1))
extern char deleteUnavailable[];
#endif
extern char duplicateFormat[];
extern char nameFormat[];
extern char changedFormat[];
extern const WeaponColours weaponColours;
extern MenuDef weapons_menu;
extern FrontMpgMenuItem i0600[];
extern MenuDef chrsets_menu;
extern FrontMpgMenuItem i0500[];
extern GameModeData frontMpgGamemodedata[] __asm__("gamemodedata");
extern MenuDef audiovideo_menu;
extern FrontMpgMenuItem i04b00[];
extern GameVarUnits frontMpgGvPlaymusic __asm__("gv_playmusic");
extern GameVarUnits frontMpgGv_playsound __asm__("gv_playsound");
extern CharProp *frontMpgStageprop[4] __asm__("stageprop");
extern CharProp *gun[4];
extern CharProp *gun2[4];
extern MenuDef chrselect_main_menu;
extern MenuDef chrselect_main_menu_p234;
extern MenuDef chrselect_handicap_menu;
extern MenuDef chrselect_team_menu;
extern MenuDef chrselect_ready_waiting;
extern MenuDef chrselect_ready_go;
extern float frontMpgTheta[4][3] __asm__("theta");
extern float frontMpgPhi[4][3] __asm__("phi");
extern float lighty[4][3];
extern float fxStageSpeed[4];
extern int frontMpgFrontambient __asm__("frontambient");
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
extern MapDirectory *frontMpgMapdir1 __asm__("mapdir1");
#if defined(VERSION_US_1_1)
extern char sampleMaps[];
#endif
extern MenuDef arcade_menu1;
extern FrontMpgMenuItem i0400[];
extern int frontMpgSetup_tileset[] __asm__("setup_tileset");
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
extern char timeFmt[] __asm__(FRONT_STAT_BASE "-8");
#endif
extern char countFmt[] __asm__(FRONT_STAT_BASE);
extern char percentFmt[] __asm__(FRONT_STAT_BASE "+8");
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
#if defined(VERSION_US_1_1)
extern StatsDisplay disp_chrset[];
extern StatsDisplay disp_wpsets[];
#endif
extern int menuitem_normalfont;
extern int menuitem_bigfont;
#if !defined(VERSION_US_1_1)
extern StatsDisplay disp_chrset[];
extern StatsDisplay disp_wpsets[];
#endif
extern int animRightTag[];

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
