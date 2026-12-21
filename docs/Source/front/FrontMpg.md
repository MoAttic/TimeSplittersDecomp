<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Front) | [Up](Home) | [Next](Frontfx)

# FrontMpg

Source: `src/front/front_mpg.c`

## Data

### struct PageDef40

```c
struct PageDef40
```

No docblock yet.

### struct Box

```c
struct Box
```

No docblock yet.

### struct MenuItem

```c
struct MenuItem
```

No docblock yet.

### struct MenuBox

```c
struct MenuBox
```

No docblock yet.

### struct MenuDef

```c
struct MenuDef
```

No docblock yet.

### struct PageInfo

```c
struct PageInfo
```

No docblock yet.

### struct FrontState

```c
struct FrontState
```

No docblock yet.

### struct MsgBox

```c
struct MsgBox
```

No docblock yet.

### struct GvVal

```c
struct GvVal
```

No docblock yet.

### struct MTreeEntry

```c
struct MTreeEntry
```

No docblock yet.

### struct MpgState

```c
struct MpgState
```

No docblock yet.

### struct GsDisplay

```c
struct GsDisplay
```

No docblock yet.

### struct GsDispEnv

```c
struct GsDispEnv
```

No docblock yet.

### struct DispDB

```c
struct DispDB
```

No docblock yet.

### struct SplitMsg

```c
struct SplitMsg
```

No docblock yet.

### struct CharData

```c
struct CharData
```

No docblock yet.

### struct FrontAnimState

```c
struct FrontAnimState
```

No docblock yet.

### struct FrontAnimOb

```c
struct FrontAnimOb
```

No docblock yet.

### struct CharProp

```c
struct CharProp
```

No docblock yet.

### struct WindowInfo

```c
struct WindowInfo
```

No docblock yet.

### struct FontInfo

```c
struct FontInfo
```

No docblock yet.

### struct ChallengeSetup

```c
struct ChallengeSetup
```

No docblock yet.

### struct ChrDef

```c
struct ChrDef
```

No docblock yet.

### struct StoryEntry

```c
struct StoryEntry
```

No docblock yet.

### struct FrontGameVar

```c
struct FrontGameVar
```

No docblock yet.

### struct ChrSelSlot

```c
struct ChrSelSlot
```

No docblock yet.

### struct GmOptions

```c
struct GmOptions
```

No docblock yet.

### struct GameParams

```c
struct GameParams
```

No docblock yet.

### struct MpgSignonInfo

```c
struct MpgSignonInfo
```

No docblock yet.

### struct WeaponSetUnlock

```c
struct WeaponSetUnlock
```

No docblock yet.

### struct MpgSignon

```c
struct MpgSignon
```

No docblock yet.

### struct FrontStageCamera

```c
struct FrontStageCamera
```

No docblock yet.

### struct FrontGfxTag

```c
struct FrontGfxTag
```

No docblock yet.

### struct SignonFile

```c
struct SignonFile
```

No docblock yet.

### struct WeaponColours

```c
struct WeaponColours
```

No docblock yet.

### struct GameModeData

```c
struct GameModeData
```

No docblock yet.

### struct FrontStage

```c
struct FrontStage
```

No docblock yet.

### struct CheatList

```c
struct CheatList
```

No docblock yet.

### struct CheatDef

```c
struct CheatDef
```

No docblock yet.

### struct MapEntry

```c
struct MapEntry
```

No docblock yet.

### struct MapDirectory

```c
struct MapDirectory
```

No docblock yet.

### struct ChallengeScore

```c
struct ChallengeScore
```

No docblock yet.

### struct LifeStats

```c
struct LifeStats
```

No docblock yet.

### struct FrontStats

```c
struct FrontStats
```

No docblock yet.

### struct StatsDisplay

```c
struct StatsDisplay
```

No docblock yet.

### struct StatsOption

```c
struct StatsOption
```

No docblock yet.

## Functions

### setStates

```c
void setStates(int s);
```

No docblock yet.

### makemtreeTitle

```c
void makemtreeTitle(void);
```

No docblock yet.

### pageRoot

```c
void pageRoot(void);
```

No docblock yet.

### pageOut

```c
void pageOut(void);
```

No docblock yet.

### pageIn

```c
void pageIn(PageInfo *page);
```

No docblock yet.

### pageSetTitle

```c
void pageSetTitle(void *title);
```

No docblock yet.

### pageSet

```c
void pageSet(void *title, void *def);
```

No docblock yet.

### menutick

```c
static void menutick(PageInfo *page, MenuDef *m);
```

No docblock yet.

### pagebackgroundGfx

```c
static void pagebackgroundGfx(PageInfo *page);
```

No docblock yet.

### splitMessageStart

```c
void splitMessageStart(int idx, int val, const char *str);
```

No docblock yet.

### splitMessageClear

```c
void splitMessageClear(int idx);
```

No docblock yet.

### splitMessageDraw

```c
void splitMessageDraw(int idx);
```

No docblock yet.

### splitMessageTick

```c
int splitMessageTick(int idx);
```

No docblock yet.

### SetWindow

```c
void SetWindow(int player, int players, int draw);
```

No docblock yet.

### splitpageDraw

```c
void splitpageDraw(PageInfo *page, PageDef40 *def);
```

No docblock yet.

### splitpageTick

```c
void splitpageTick(PageInfo *page, PageDef40 *def);
```

No docblock yet.

### splitpageInit

```c
void splitpageInit(void *def);
```

No docblock yet.

### displayoffsetx_onchange

```c
void displayoffsetx_onchange(int *val);
```

No docblock yet.

### musicvolume_onchange

```c
void musicvolume_onchange(void);
```

No docblock yet.

### cheatOption

```c
char *cheatOption(int idx);
```

No docblock yet.

### messageGetState

```c
int messageGetState(int idx);
```

No docblock yet.

### message_pageDraw

```c
void message_pageDraw(void);
```

No docblock yet.

### defaultmessagetick

```c
int defaultmessagetick(int pad);
```

No docblock yet.

### message_pageTick

```c
void message_pageTick(void);
```

No docblock yet.

### frontStartMessage

```c
void frontStartMessage(int arg, unsigned char *text, int colour, int (*func)(int));
```

No docblock yet.

### GetPlayerDialogTitle

```c
char *GetPlayerDialogTitle(int player, const char *title);
```

No docblock yet.

### GetPlayerSignOnMessage

```c
char *GetPlayerSignOnMessage(int player, const char *message);
```

No docblock yet.

### signonLoadRetry

```c
void signonLoadRetry(void *p);
```

No docblock yet.

### signonLoadStart

```c
void signonLoadStart(void *p);
```

No docblock yet.

### corruptLoadMessage

```c
void corruptLoadMessage(int player);
```

No docblock yet.

### signonLoadTick

```c
int signonLoadTick(int player);
```

No docblock yet.

### signonUpdateStart

```c
void signonUpdateStart(int player);
```

No docblock yet.

### signonUpdateTick

```c
int signonUpdateTick(int player);
```

No docblock yet.

### signonDeleteStart

```c
void signonDeleteStart(int player);
```

No docblock yet.

### signonDeleteTick

```c
int signonDeleteTick(int player);
```

No docblock yet.

### frontmpgGetGunComboNum

```c
int frontmpgGetGunComboNum(int idx);
```

No docblock yet.

### weaponsetAvail

```c
int weaponsetAvail(int set);
```

No docblock yet.

### weaponSetDec

```c
void weaponSetDec(void);
```

No docblock yet.

### weaponSetInc

```c
void weaponSetInc(void);
```

No docblock yet.

### weapons_pageDraw

```c
void weapons_pageDraw(PageInfo *page);
```

No docblock yet.

### checkNoGuns

```c
int checkNoGuns(void);
```

No docblock yet.

### weapons_pageTick

```c
void weapons_pageTick(PageInfo *page);
```

No docblock yet.

### chrsets_pageDraw

```c
void chrsets_pageDraw(PageInfo *page);
```

No docblock yet.

### botsetInit

```c
void botsetInit(int set);
```

No docblock yet.

### chrsetDec

```c
void chrsetDec(void);
```

No docblock yet.

### chrsetInc

```c
void chrsetInc(void);
```

No docblock yet.

### chrsets_pageTick

```c
void chrsets_pageTick(PageInfo *page);
```

No docblock yet.

### checkUnavailableThings

```c
void checkUnavailableThings(void);
```

No docblock yet.

### numAllowedTeams

```c
int numAllowedTeams(void);
```

No docblock yet.

### checkAllowedTeams

```c
void checkAllowedTeams(void);
```

No docblock yet.

### countBots

```c
int countBots(int team);
```

No docblock yet.

### selectableTeam

```c
int selectableTeam(int team);
```

No docblock yet.

### onlyoneselectableteam

```c
int onlyoneselectableteam(void);
```

No docblock yet.

### checkOkToGo

```c
int checkOkToGo(void);
```

No docblock yet.

### drawTeamPlayers

```c
void drawTeamPlayers(int team, int *x, int y);
```

No docblock yet.

### drawTeamBots

```c
void drawTeamBots(int team, int *x, int y, int flag);
```

No docblock yet.

### drawBotSet

```c
void drawBotSet(int x, int y);
```

No docblock yet.

### drawLittleGuys

```c
void drawLittleGuys(void);
```

No docblock yet.

### drawWarning

```c
void drawWarning(int x, int y, char *msg);
```

No docblock yet.

### audiovideo_pageDraw

```c
void audiovideo_pageDraw(PageInfo *page);
```

No docblock yet.

### audiovideo_pageTick

```c
void audiovideo_pageTick(PageInfo *page);
```

No docblock yet.

### tlhAdjustChrPosition

```c
void tlhAdjustChrPosition(CharProp *p);
```

No docblock yet.

### selectChar

```c
void selectChar(int player, int chr);
```

No docblock yet.

### rotateChar

```c
void rotateChar(CharProp *p, float angle);
```

No docblock yet.

### drawChar

```c
void drawChar(CharProp *p);
```

No docblock yet.

### drawSelectCharArrows

```c
void drawSelectCharArrows(int y, char *text);
```

No docblock yet.

### drawCharName

```c
void drawCharName(PageInfo *page, u16 id, char *name, int selected);
```

No docblock yet.

### chrplayer_pageDraw

```c
void chrplayer_pageDraw(PageInfo *page);
```

No docblock yet.

### resetchrprops

```c
void resetchrprops(void);
```

No docblock yet.

### chrplayer_pageTick

```c
void chrplayer_pageTick(PageInfo *page);
```

No docblock yet.

### characterselect_pageDraw

```c
void characterselect_pageDraw(PageInfo *page);
```

No docblock yet.

### characterselect_pageDrawAfter

```c
void characterselect_pageDrawAfter(void);
```

No docblock yet.

### characterselect_pageTick

```c
void characterselect_pageTick(PageInfo *page);
```

No docblock yet.

### fxCreateStage

```c
void fxCreateStage(int player);
```

No docblock yet.

### fxSelectCharReset

```c
void fxSelectCharReset(void);
```

No docblock yet.

### fxSelectCharLeft

```c
void fxSelectCharLeft(int story);
```

No docblock yet.

### fxSelectCharRight

```c
void fxSelectCharRight(int story);
```

No docblock yet.

### actingsoundStop

```c
void actingsoundStop(int idx);
```

No docblock yet.

### fxSelectCharInit

```c
void fxSelectCharInit(int player, int chr);
```

No docblock yet.

### fxSelectCharTick

```c
void fxSelectCharTick(int story);
```

No docblock yet.

### fxSelectCharGfx

```c
void fxSelectCharGfx(void);
```

No docblock yet.

### fxSelectCharFlashInit

```c
void fxSelectCharFlashInit(int idx);
```

No docblock yet.

### gameoptionsMake

```c
void gameoptionsMake(void);
```

No docblock yet.

### getGameModeOptions

```c
void getGameModeOptions(int idx);
```

No docblock yet.

### storeGameModeOptions

```c
void storeGameModeOptions(int idx);
```

No docblock yet.

### arcadeoptions_pageDraw

```c
void arcadeoptions_pageDraw(PageInfo *page);
```

No docblock yet.

### arcadeoptions_pageTick

```c
void arcadeoptions_pageTick(PageInfo *page);
```

No docblock yet.

### cheatOnChange

```c
void cheatOnChange(int *val);
```

No docblock yet.

### cheats_pageDraw

```c
void cheats_pageDraw(PageInfo *page);
```

No docblock yet.

### cheats_pageTick

```c
void cheats_pageTick(PageInfo *page);
```

No docblock yet.

### arcade_mmload_pageDraw

```c
void arcade_mmload_pageDraw(PageInfo *page);
```

No docblock yet.

### arcade_mmload_pageTick

```c
void arcade_mmload_pageTick(PageInfo *page);
```

No docblock yet.

### tileset_onchange

```c
void tileset_onchange(u16 *val);
```

No docblock yet.

### arcade_pageDraw

```c
void arcade_pageDraw(PageInfo *page);
```

No docblock yet.

### arcade_pageTick

```c
void arcade_pageTick(PageInfo *page);
```

No docblock yet.

### storychrsel_pageDraw

```c
void storychrsel_pageDraw(PageInfo *page);
```

No docblock yet.

### storychrsel_pageTick

```c
void storychrsel_pageTick(PageInfo *page);
```

No docblock yet.

### storychr_pageDraw

```c
void storychr_pageDraw(PageInfo *page);
```

No docblock yet.

### storychr_pageTick

```c
void storychr_pageTick(PageInfo *page);
```

No docblock yet.

### story_pageDraw

```c
void story_pageDraw(PageInfo *page);
```

No docblock yet.

### storyDifficultyAvail

```c
int storyDifficultyAvail(int lvl, int diff);
```

No docblock yet.

### story_pageTick

```c
static void story_pageTick(PageInfo *page);
```

No docblock yet.

### challengechr_pageDraw

```c
void challengechr_pageDraw(PageInfo *page);
```

No docblock yet.

### challengechr_pageTick

```c
void challengechr_pageTick(PageInfo *page);
```

No docblock yet.

### challenge_pageDraw

```c
void challenge_pageDraw(PageInfo *page);
```

No docblock yet.

### challenge_pageTick

```c
static void challenge_pageTick(PageInfo *page);
```

No docblock yet.

### statistics_pageDraw

```c
void statistics_pageDraw(PageInfo *page);
```

No docblock yet.

### statistics_pageDrawInfo

```c
void statistics_pageDrawInfo(int left, int right, u32 colour, LifeStats *stats, int type, int category, int player);
```

No docblock yet.

### statistics_pageTick

```c
void statistics_pageTick(PageInfo *page);
```

No docblock yet.

### gametype_pageDraw

```c
void gametype_pageDraw(PageInfo *page);
```

No docblock yet.

### gametype_pageTick

```c
void gametype_pageTick(PageInfo *page);
```

No docblock yet.

### makesignonmenu

```c
void makesignonmenu(void);
```

No docblock yet.

### signonplr_pageDraw

```c
void signonplr_pageDraw(PageInfo *input);
```

No docblock yet.

### signonplr_pageTick

```c
void signonplr_pageTick(PageInfo *page);
```

No docblock yet.

### signon_pageDrawBefore

```c
void signon_pageDrawBefore(PageInfo *page);
```

No docblock yet.

### soZoomStart

```c
void soZoomStart(int player);
```

No docblock yet.

### soZoomGfx

```c
void soZoomGfx(void);
```

No docblock yet.

### signon_pageDrawAfter

```c
void signon_pageDrawAfter(void);
```

No docblock yet.

### signon_pageTick

```c
void signon_pageTick(PageInfo *page);
```

No docblock yet.

### nplayers_pageGfx

```c
void nplayers_pageGfx(PageInfo *page);
```

No docblock yet.

### nplayers_pageTick

```c
void nplayers_pageTick(PageInfo *page);
```

No docblock yet.

### setlastgamemodepage

```c
void setlastgamemodepage(void);
```

No docblock yet.

### setStatsUpdatePage

```c
int setStatsUpdatePage(void);
```

No docblock yet.

### statsupdate_pageDraw

```c
void statsupdate_pageDraw(PageInfo *page);
```

No docblock yet.

### statsupdate_pageTick

```c
void statsupdate_pageTick(PageInfo *page);
```

No docblock yet.

### goodiesGetMisc

```c
int goodiesGetMisc(void);
```

No docblock yet.

### goodiesGetLevels

```c
int goodiesGetLevels(void);
```

No docblock yet.

### goodiesGetAvailableChrs

```c
void goodiesGetAvailableChrs(u8 *buf);
```

No docblock yet.

### goodiesGetPlayableChrs

```c
void goodiesGetPlayableChrs(u8 *buf);
```

No docblock yet.

### goodiesGetBotSets

```c
int goodiesGetBotSets(void);
```

No docblock yet.

### frontmpgStoreGoodies

```c
void frontmpgStoreGoodies(void);
```

No docblock yet.

### frontmpgNewGoodies

```c
int frontmpgNewGoodies(void);
```

No docblock yet.

### getNextGoodieString

```c
char *getNextGoodieString(void);
```

No docblock yet.

### goodieMessage

```c
void goodieMessage(char *msg);
```

No docblock yet.

### goodieMessageGfx

```c
void goodieMessageGfx(int frame, u32 color);
```

No docblock yet.

### goodies_pageGfx

```c
void goodies_pageGfx(void);
```

No docblock yet.

### goodies_pageTick

```c
void goodies_pageTick(void);
```

No docblock yet.

### frontmpgSetGoodiesPage

```c
void frontmpgSetGoodiesPage(void);
```

No docblock yet.

### demoplaybackTick

```c
void demoplaybackTick(void);
```

No docblock yet.

### frontmpgMake

```c
void frontmpgMake(void);
```

No docblock yet.

### frontmpgPreload

```c
void frontmpgPreload(void);
```

No docblock yet.

### frontmpgReset

```c
void frontmpgReset(void);
```

No docblock yet.

### frontmpgEnd

```c
void frontmpgEnd(void);
```

No docblock yet.

### frontmpgSetFlags

```c
void frontmpgSetFlags(int flags);
```

No docblock yet.

### settingsToMenus

```c
void settingsToMenus(void);
```

No docblock yet.

### menusToSettings

```c
void menusToSettings(void);
```

No docblock yet.

### frontmpgStartGame

```c
void frontmpgStartGame(void);
```

No docblock yet.

### animStopImmediately

```c
void animStopImmediately(void);
```

No docblock yet.

### animTick

```c
void animTick(PageInfo *page);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
