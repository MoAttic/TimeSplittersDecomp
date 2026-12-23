<!-- cakeunbake:generated, do not edit by hand -->

[Prev](front.md) | [Up](../../Home.md) | [Next](frontfx.md)

# front_mpg

Source: `src/front/front_mpg.c`

## Data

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

### struct StoryEntry

```c
struct StoryEntry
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

### struct FrontGfxTag

```c
struct FrontGfxTag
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

## Functions

### setStates

```c
void setStates(int s);
```

Sets the multiplayer setup state of all four players.

Parameters:

- `s`: State value.

### makemtreeTitle

```c
void makemtreeTitle(void);
```

Rebuilds the menu path title from the titles on the menu tree stack.

### pageRoot

```c
void pageRoot(void);
```

Resets the menu tree stack to its root.

### pageOut

```c
void pageOut(void);
```

Leaves a page, stops the acting sounds and pops the menu tree.

### pageIn

```c
void pageIn(PageInfo *page);
```

Enters a page, pushes it on the menu tree and plays the select sound.

Parameters:

- `page`: Page being entered.

### pageSetTitle

```c
void pageSetTitle(void *title);
```

Sets the title of the current menu tree level.

Parameters:

- `title`: Title text.

### pageSet

```c
void pageSet(void *title, void *def);
```

Sets the definition and title of the current menu tree level.

Parameters:

- `title`: Title text.
- `def`: Definition of the page.

### menutick

```c
static void menutick(PageInfo *page, MenuDef *m);
```

Tick of a menu page that moves between items and edits their values.

Parameters:

- `page`: Page being ticked.
- `m`: Menu definition of the page.

### pagebackgroundGfx

```c
static void pagebackgroundGfx(PageInfo *page);
```

Draws the background, border and title of a page.

Parameters:

- `page`: Page being drawn.

### splitMessageStart

```c
void splitMessageStart(int idx, int val, const char *str);
```

Starts a message in one of the split screen message slots.

Parameters:

- `idx`: Slot index.
- `val`: Message type or timing value.
- `str`: Text of the message.

Note: Text is cut to 255 characters.

### splitMessageClear

```c
void splitMessageClear(int idx);
```

Clears a split screen message slot.

Parameters:

- `idx`: Slot index.

### splitMessageDraw

```c
void splitMessageDraw(int idx);
```

Draws the message of a split screen slot.

Parameters:

- `idx`: Slot index.

### splitMessageTick

```c
int splitMessageTick(int idx);
```

Advances the message of a split screen slot and handles its control markers.

Parameters:

- `idx`: Slot index.

Returns: 1 when the message finished, else 0.

### SetWindow

```c
void SetWindow(int player, int players, int draw);
```

Sets the screen window for one player of a split screen layout.

Parameters:

- `player`: Player index.
- `players`: Total number of players.
- `draw`: Non zero to also set the drawing offset.

Note: The screen height is 256 in eu and 224 in the other versions.

### splitpageDraw

```c
void splitpageDraw(PageInfo *page, PageDef40 *def);
```

Draws the pages of the secondary players in their own windows.

Parameters:

- `page`: Page being drawn.
- `def`: Page definition.

### splitpageTick

```c
void splitpageTick(PageInfo *page, PageDef40 *def);
```

Ticks the pages of the secondary players and keeps the title bar flag in sync.

Parameters:

- `page`: Page being ticked.
- `def`: Page definition.

### splitpageInit

```c
void splitpageInit(void *def);
```

Prepares the secondary players for a split page.

Parameters:

- `def`: Page definition.

### displayoffsetx_onchange

```c
void displayoffsetx_onchange(int *val);
```

Applies the horizontal display offset option to both display buffers.

Parameters:

- `val`: Option value.

### musicvolume_onchange

```c
void musicvolume_onchange(void);
```

Applies a change of the music volume option.

### cheatOption

```c
char *cheatOption(int idx);
```

Gets the text of the cheats menu item.

Parameters:

- `idx`: Selector, 0 for none.

Returns: Text of the entry.

### messageGetState

```c
int messageGetState(int idx);
```

Gets the state of a message box.

Parameters:

- `idx`: Message box index.

Returns: State value, non zero once the box is done.

### message_pageDraw

```c
void message_pageDraw(void);
```

Draws the message box page.

### defaultmessagetick

```c
int defaultmessagetick(int pad);
```

Default message wait that ends on a press of the confirm or cancel buttons.

Parameters:

- `pad`: Controller whose buttons are tested.

Returns: 1 when a button was pressed, else 0.

### message_pageTick

```c
void message_pageTick(void);
```

Ticks the message box and records whether it is done.

### frontStartMessage

```c
void frontStartMessage(int arg, unsigned char *text, int colour, int (*func)(int));
```

Opens a message box page.

Parameters:

- `arg`: Argument passed to the wait function.
- `text`: Text of the message.
- `colour`: Packed text color.
- `func`: Wait function that returns non zero to close, or null for the default.

### GetPlayerDialogTitle

```c
char *GetPlayerDialogTitle(int player, const char *title);
```

Builds a dialog title with the player number appended in multiplayer.

Parameters:

- `player`: Player index.
- `title`: Base title.

Returns: Title text in a shared buffer.

### GetPlayerSignOnMessage

```c
char *GetPlayerSignOnMessage(int player, const char *message);
```

Builds a sign on message with the player number added in multiplayer.

Parameters:

- `player`: Player index.
- `message`: Base message.

Returns: Message text in a shared buffer.

### signonLoadRetry

```c
void signonLoadRetry(void *p);
```

Starts or restarts reading the profile of a player from the memory card.

Parameters:

- `p`: Player index.

### signonLoadStart

```c
void signonLoadStart(void *p);
```

Starts loading a profile after rechecking the memory cards.

Parameters:

- `p`: Player index.

### corruptLoadMessage

```c
void corruptLoadMessage(int player);
```

Shows the message for a corrupt save file.

Parameters:

- `player`: Player index.

### signonLoadTick

```c
int signonLoadTick(int player);
```

Steps the memory card load of a profile and reports when it finishes.

Parameters:

- `player`: Player index.

Returns: 1 when the load is done, else 0.

### signonUpdateStart

```c
void signonUpdateStart(int player);
```

Prepares the state machine that saves the profile of a player.

Parameters:

- `player`: Player index.

### signonUpdateTick

```c
int signonUpdateTick(int player);
```

Steps the memory card save of a profile and reports when it finishes.

Parameters:

- `player`: Player index.

Returns: 1 when the save is done, else 0.

### signonDeleteStart

```c
void signonDeleteStart(int player);
```

Prepares the state machine that deletes a profile from the memory card.

Parameters:

- `player`: Player index.

### signonDeleteTick

```c
int signonDeleteTick(int player);
```

Steps the memory card delete of a profile and reports when it finishes.

Parameters:

- `player`: Player index.

Returns: 1 when the delete is done, else 0.

### frontmpgGetGunComboNum

```c
int frontmpgGetGunComboNum(int idx);
```

Gets the gun combo of the selected weapon set at an index.

Parameters:

- `idx`: Index in the set.

Returns: Combo number, or 0 for an empty entry.

### weaponsetAvail

```c
int weaponsetAvail(int set);
```

Tells whether a weapon set is unlocked.

Parameters:

- `set`: Weapon set index.

Returns: 1 when available, else 0.

Note: Only the last set depends on an unlock.

### weaponSetDec

```c
void weaponSetDec(void);
```

Selects the previous available weapon set, wrapping around.

### weaponSetInc

```c
void weaponSetInc(void);
```

Selects the next available weapon set, wrapping around.

### weapons_pageDraw

```c
void weapons_pageDraw(PageInfo *page);
```

Draws the weapon list page.

Parameters:

- `page`: Page being drawn.

Note: Row layout constants differ for eu.

### checkNoGuns

```c
int checkNoGuns(void);
```

Stub test for a weapon set with no guns.

Returns: Always 0.

### weapons_pageTick

```c
void weapons_pageTick(PageInfo *page);
```

Ticks the weapon list page, handling toggles of each weapon.

Parameters:

- `page`: Page being ticked.

### chrsets_pageDraw

```c
void chrsets_pageDraw(PageInfo *page);
```

Draws the character set page with its team columns.

Parameters:

- `page`: Page being drawn.

Note: Row layout constants differ for eu.

### botsetInit

```c
void botsetInit(int set);
```

Fills the bot character list from a preset bot set.

Parameters:

- `set`: Bot set index.

### chrsetDec

```c
void chrsetDec(void);
```

Selects the previous available character set, wrapping around.

### chrsetInc

```c
void chrsetInc(void);
```

Selects the next available character set, wrapping around.

### chrsets_pageTick

```c
void chrsets_pageTick(PageInfo *page);
```

Ticks the character set page, handling the choice of players and bots.

Parameters:

- `page`: Page being ticked.

### checkUnavailableThings

```c
void checkUnavailableThings(void);
```

Drops chosen characters and weapons that are not available.

### numAllowedTeams

```c
int numAllowedTeams(void);
```

Counts the teams the current mode allows.

Returns: Number of allowed teams.

### checkAllowedTeams

```c
void checkAllowedTeams(void);
```

Computes which teams the current mode and map allow.

### countBots

```c
int countBots(int team);
```

Counts the active bots in a team or in all allowed teams.

Parameters:

- `team`: Team number, or 0 for every team.

Returns: Number of bots.

### selectableTeam

```c
int selectableTeam(int team);
```

Tells whether a team can be chosen in the current mode.

Parameters:

- `team`: Team number.

Returns: 1 when selectable, else 0.

### onlyoneselectableteam

```c
int onlyoneselectableteam(void);
```

Tells whether exactly one team can be chosen.

Returns: The number of the team when there is one, else 0.

### checkOkToGo

```c
int checkOkToGo(void);
```

Checks that the match setup can start, and shows a message when it cannot.

Returns: 1 when the match may start, else 0.

### drawTeamPlayers

```c
void drawTeamPlayers(int team, int *x, int y);
```

Draws the icons of the human players of a team.

Parameters:

- `team`: Team number.
- `x`: Horizontal cursor, advanced for each icon.
- `y`: Top edge, or negative to only advance the cursor.

### drawTeamBots

```c
void drawTeamBots(int team, int *x, int y, int flag);
```

Draws the icons of the bots of a team.

Parameters:

- `team`: Team number.
- `x`: Horizontal cursor, advanced for each icon.
- `y`: Top edge, or negative to only advance the cursor.
- `flag`: Drawing flag passed to the icon draw.

### drawBotSet

```c
void drawBotSet(int x, int y);
```

Draws the bot set label and its icons.

Parameters:

- `x`: Left edge in pixels.
- `y`: Top edge in pixels.

### drawLittleGuys

```c
void drawLittleGuys(void);
```

Draws the rows of small character icons for each team.

### drawWarning

```c
void drawWarning(int x, int y, char *msg);
```

Draws a flashing warning with an icon.

Parameters:

- `x`: Left edge in pixels.
- `y`: Top edge in pixels.
- `msg`: Warning text.

### audiovideo_pageDraw

```c
void audiovideo_pageDraw(PageInfo *page);
```

Draws the audio and video options page and the screen position guide.

Parameters:

- `page`: Page being drawn.

### audiovideo_pageTick

```c
void audiovideo_pageTick(PageInfo *page);
```

Ticks the audio and video options page.

Parameters:

- `page`: Page being ticked.

### tlhAdjustChrPosition

```c
void tlhAdjustChrPosition(CharProp *p);
```

Nudges the stage position of characters whose model is off center.

Parameters:

- `p`: Stage prop of the character.

### selectChar

```c
void selectChar(int player, int chr);
```

Puts a character on the stage of a player.

Parameters:

- `player`: Player index.
- `chr`: Character number.

### rotateChar

```c
void rotateChar(CharProp *p, float angle);
```

Turns a stage character to an angle.

Parameters:

- `p`: Stage prop of the character.
- `angle`: New angle in degrees.

### drawChar

```c
void drawChar(CharProp *p);
```

Draws the stage character with its transform.

Parameters:

- `p`: Stage prop of the character.

### drawSelectCharArrows

```c
void drawSelectCharArrows(int y, char *text);
```

Draws the left and right arrows around the character name.

Parameters:

- `y`: Top edge in pixels.
- `text`: Name text that sets the arrow spacing, or null.

### drawCharName

```c
void drawCharName(PageInfo *page, u16 id, char *name, int selected);
```

Draws the name of a character in the box of a page.

Parameters:

- `page`: Page holding the box.
- `id`: Box id.
- `name`: Name text.
- `selected`: Non zero when the character is selected.

### chrplayer_pageDraw

```c
void chrplayer_pageDraw(PageInfo *page);
```

Draws the character select page of one player.

Parameters:

- `page`: Page being drawn.

### resetchrprops

```c
void resetchrprops(void);
```

Deletes the stage props of all players.

### chrplayer_pageTick

```c
void chrplayer_pageTick(PageInfo *page);
```

Ticks the character select page of one player, handling choice, team and confirm.

Parameters:

- `page`: Page being ticked.

### characterselect_pageDraw

```c
void characterselect_pageDraw(PageInfo *page);
```

Draws the arcade character select page.

Parameters:

- `page`: Page being drawn.

### characterselect_pageDrawAfter

```c
void characterselect_pageDrawAfter(void);
```

Restores the full screen window after the split pages are drawn.

Note: The window height is 256 in eu and 224 in the other versions.

### characterselect_pageTick

```c
void characterselect_pageTick(PageInfo *page);
```

Ticks the arcade character select page.

Parameters:

- `page`: Page being ticked.

### fxCreateStage

```c
void fxCreateStage(int player);
```

Creates the stage prop and camera of a player.

Parameters:

- `player`: Player index.

### fxSelectCharReset

```c
void fxSelectCharReset(void);
```

Resets the stage animation state of all players.

### fxSelectCharLeft

```c
void fxSelectCharLeft(int story);
```

Selects the previous character on the stage.

Parameters:

- `story`: Non zero in story mode, where the choice swaps between two characters.

### fxSelectCharRight

```c
void fxSelectCharRight(int story);
```

Selects the next character on the stage.

Parameters:

- `story`: Non zero in story mode, where the choice swaps between two characters.

### actingsoundStop

```c
void actingsoundStop(int idx);
```

Stops the acting sound of a player.

Parameters:

- `idx`: Player index.

### fxSelectCharInit

```c
void fxSelectCharInit(int player, int chr);
```

Starts the stage transition to a new character.

Parameters:

- `player`: Player index.
- `chr`: Character number.

### fxSelectCharTick

```c
void fxSelectCharTick(int story);
```

Advances the stage transition and animation of a player's character.

Parameters:

- `story`: Non zero in story mode.

### fxSelectCharGfx

```c
void fxSelectCharGfx(void);
```

Draws the stage character and the camera flash.

### fxSelectCharFlashInit

```c
void fxSelectCharFlashInit(int idx);
```

Starts the camera flash of a player and plays its sound.

Parameters:

- `idx`: Player index.

### gameoptionsMake

```c
void gameoptionsMake(void);
```

Sets the default game options and mode option tables.

### getGameModeOptions

```c
void getGameModeOptions(int idx);
```

Loads the saved options of a game mode into the option variables.

Parameters:

- `idx`: Game mode index.

### storeGameModeOptions

```c
void storeGameModeOptions(int idx);
```

Saves the option variables into the options of a game mode.

Parameters:

- `idx`: Game mode index.

### arcadeoptions_pageDraw

```c
void arcadeoptions_pageDraw(PageInfo *page);
```

Draws the arcade options page.

Parameters:

- `page`: Page being drawn.

### arcadeoptions_pageTick

```c
void arcadeoptions_pageTick(PageInfo *page);
```

Ticks the arcade options page and shows the hint of the focused item.

Parameters:

- `page`: Page being ticked.

### cheatOnChange

```c
void cheatOnChange(int *val);
```

Applies a change of a cheat option, turning off the cheats that conflict with it.

Parameters:

- `val`: Changed option value.

### cheats_pageDraw

```c
void cheats_pageDraw(PageInfo *page);
```

Draws the cheats page with its scroll arrows.

Parameters:

- `page`: Page being drawn.

### cheats_pageTick

```c
void cheats_pageTick(PageInfo *page);
```

Ticks the cheats page, listing the cheats that the mode allows.

Parameters:

- `page`: Page being ticked.

### arcade_mmload_pageDraw

```c
void arcade_mmload_pageDraw(PageInfo *page);
```

Draws the map file picker page.

Parameters:

- `page`: Page being drawn.

Note: The list height is 180 in eu and 160 in the other versions.

### arcade_mmload_pageTick

```c
void arcade_mmload_pageTick(PageInfo *page);
```

Ticks the map file picker, which reads the map directory and loads the chosen map.

Parameters:

- `page`: Page being ticked.

### tileset_onchange

```c
void tileset_onchange(u16 *val);
```

Stores a changed tile set option in the loaded map file.

Parameters:

- `val`: New option value.

Note: Does nothing unless a map file is loaded.

### arcade_pageDraw

```c
void arcade_pageDraw(PageInfo *page);
```

Draws the arcade mode page.

Parameters:

- `page`: Page being drawn.

### arcade_pageTick

```c
void arcade_pageTick(PageInfo *page);
```

Ticks the arcade mode page and picks the game mode and level.

Parameters:

- `page`: Page being ticked.

### storychrsel_pageDraw

```c
void storychrsel_pageDraw(PageInfo *page);
```

Draws the story character select page of one player.

Parameters:

- `page`: Page being drawn.

### storychrsel_pageTick

```c
void storychrsel_pageTick(PageInfo *page);
```

Ticks the story character select page of one player.

Parameters:

- `page`: Page being ticked.

### storychr_pageDraw

```c
void storychr_pageDraw(PageInfo *page);
```

Draws the story character select page.

Parameters:

- `page`: Page being drawn.

### storychr_pageTick

```c
void storychr_pageTick(PageInfo *page);
```

Ticks the story character select page.

Parameters:

- `page`: Page being ticked.

### story_pageDraw

```c
void story_pageDraw(PageInfo *page);
```

Draws the story level select page with its times.

Parameters:

- `page`: Page being drawn.

### storyDifficultyAvail

```c
int storyDifficultyAvail(int lvl, int diff);
```

Tells whether a story difficulty is unlocked on a level.

Parameters:

- `lvl`: Level number.
- `diff`: Difficulty.

Returns: 1 when available, else 0.

Note: Levels below 3 and the unlock cheat always pass.

### story_pageTick

```c
static void story_pageTick(PageInfo *page);
```

Ticks the story level select page.

Parameters:

- `page`: Page being ticked.

### challengechr_pageDraw

```c
void challengechr_pageDraw(PageInfo *page);
```

Draws the challenge character page.

Parameters:

- `page`: Page being drawn.

### challengechr_pageTick

```c
void challengechr_pageTick(PageInfo *page);
```

Ticks the challenge character page.

Parameters:

- `page`: Page being ticked.

### challenge_pageDraw

```c
void challenge_pageDraw(PageInfo *page);
```

Draws the challenge select page with its records.

Parameters:

- `page`: Page being drawn.

### challenge_pageTick

```c
static void challenge_pageTick(PageInfo *page);
```

Ticks the challenge select page.

Parameters:

- `page`: Page being ticked.

### statistics_pageDraw

```c
void statistics_pageDraw(PageInfo *page);
```

Draws the statistics page with its categories and the favorites of a player.

Parameters:

- `page`: Page being drawn.

### statistics_pageDrawInfo

```c
void statistics_pageDrawInfo(int left, int right, u32 colour, LifeStats *stats, int type, int category, int player);
```

Draws one statistics panel with the figures of a player.

Parameters:

- `left`: Left edge in pixels.
- `right`: Right edge in pixels.
- `colour`: Packed color of the panel.
- `stats`: Lifetime stats to show.
- `type`: Kind of panel to draw.
- `category`: Category of figures to list.
- `player`: Player whose stats are shown.

Note: The row step is 11 pixels in eu and a different value elsewhere.

### statistics_pageTick

```c
void statistics_pageTick(PageInfo *page);
```

Ticks the statistics page and its player and category choices.

Parameters:

- `page`: Page being ticked.

### gametype_pageDraw

```c
void gametype_pageDraw(PageInfo *page);
```

Draws the game type page.

Parameters:

- `page`: Page being drawn.

### gametype_pageTick

```c
void gametype_pageTick(PageInfo *page);
```

Ticks the game type page and shows the hint of the focused item.

Parameters:

- `page`: Page being ticked.

### makesignonmenu

```c
void makesignonmenu(void);
```

Builds the profile list menu from the profiles in the main list.

### signonplr_pageDraw

```c
void signonplr_pageDraw(PageInfo *input);
```

Draws the sign on page of one player with the profile list and the delete confirmation.

Parameters:

- `input`: Page being drawn.

### signonplr_pageTick

```c
void signonplr_pageTick(PageInfo *page);
```

Ticks the sign on page of one player, handling profile choice, creation and delete.

Parameters:

- `page`: Page being ticked.

### signon_pageDrawBefore

```c
void signon_pageDrawBefore(PageInfo *page);
```

Draws the background and the secondary players of the sign on page.

Parameters:

- `page`: Page being drawn.

### soZoomStart

```c
void soZoomStart(int player);
```

Starts the zoom of the sign on page into the split screen layout.

Parameters:

- `player`: Player index.

Note: The layout constants differ for eu.

### soZoomGfx

```c
void soZoomGfx(void);
```

Draws the zoom frame of the sign on page.

Note: The frame edges differ for eu.

### signon_pageDrawAfter

```c
void signon_pageDrawAfter(void);
```

Draws the zoom frame or the delete message of the sign on page.

### signon_pageTick

```c
void signon_pageTick(PageInfo *page);
```

Ticks the main sign on page, which steps through load, update and delete for each player.

Parameters:

- `page`: Page being ticked.

### nplayers_pageGfx

```c
void nplayers_pageGfx(PageInfo *page);
```

Draws the player count page.

Parameters:

- `page`: Page being drawn.

### nplayers_pageTick

```c
void nplayers_pageTick(PageInfo *page);
```

Ticks the player count page, which follows the number of connected controllers.

Parameters:

- `page`: Page being ticked.

### setlastgamemodepage

```c
void setlastgamemodepage(void);
```

Restores the menu tree position of the last game mode played.

### setStatsUpdatePage

```c
int setStatsUpdatePage(void);
```

Starts the stats update page when a profile needs saving.

Returns: 1 when the page was started, else 0.

### statsupdate_pageDraw

```c
void statsupdate_pageDraw(PageInfo *page);
```

Draws the stats update page and its message.

Parameters:

- `page`: Page being drawn.

### statsupdate_pageTick

```c
void statsupdate_pageTick(PageInfo *page);
```

Ticks the stats update page, which saves the profiles and then moves on.

Parameters:

- `page`: Page being ticked.

### goodiesGetMisc

```c
int goodiesGetMisc(void);
```

Collects the miscellaneous unlock flags, such as the last weapon set and challenge mode.

Returns: Bit mask of the unlocked items.

### goodiesGetLevels

```c
int goodiesGetLevels(void);
```

Collects the unlocked levels.

Returns: Bit mask with one bit per level number.

### goodiesGetAvailableChrs

```c
void goodiesGetAvailableChrs(u8 *buf);
```

Collects the available characters into a bit set.

Parameters:

- `buf`: Receives the bit set of three words.

### goodiesGetPlayableChrs

```c
void goodiesGetPlayableChrs(u8 *buf);
```

Collects the playable characters into a bit set.

Parameters:

- `buf`: Receives the bit set of three words.

### goodiesGetBotSets

```c
int goodiesGetBotSets(void);
```

Collects the unlocked bot sets.

Returns: Bit mask with the bot sets at bits 9 to 16.

### frontmpgStoreGoodies

```c
void frontmpgStoreGoodies(void);
```

Saves the current set of unlocks so a later call can detect new ones.

### frontmpgNewGoodies

```c
int frontmpgNewGoodies(void);
```

Tells whether anything was unlocked since the last store.

Returns: 1 when there is a new unlock, else 0.

### getNextGoodieString

```c
char *getNextGoodieString(void);
```

Gets the announcement text for the next new unlock and records it as seen.

Returns: Text of the announcement, or null when none is new.

### goodieMessage

```c
void goodieMessage(char *msg);
```

Starts or cancels the unlock announcement.

Parameters:

- `msg`: Text to show, or null to cancel.

### goodieMessageGfx

```c
void goodieMessageGfx(int frame, u32 color);
```

Draws the unlock announcement with a fade.

Parameters:

- `frame`: Frame count since it began.
- `color`: Packed color.

Note: Timing assumes 50 frames per second in eu and 60 in the other versions.

### goodies_pageGfx

```c
void goodies_pageGfx(void);
```

Draws the unlock announcement page.

Note: Timing constants differ for eu.

### goodies_pageTick

```c
void goodies_pageTick(void);
```

Ticks the unlock announcement page and steps to the next one.

Note: Timing constants differ for eu.

### frontmpgSetGoodiesPage

```c
void frontmpgSetGoodiesPage(void);
```

Shows the unlock announcement page with the next announcement.

### demoplaybackTick

```c
void demoplaybackTick(void);
```

Counts idle time in the menu and starts a demo when it runs out.

Note: The idle time is 4500 frames in eu and 5400 elsewhere, and any button press resets it.

### frontmpgMake

```c
void frontmpgMake(void);
```

Sets the multiplayer front end up at boot.

### frontmpgPreload

```c
void frontmpgPreload(void);
```

Queues the assets of the front end and its stage props.

### frontmpgReset

```c
void frontmpgReset(void);
```

Sets up the front end state for a new visit, including colors and the starting page.

### frontmpgEnd

```c
void frontmpgEnd(void);
```

Deletes the stage props at the end of the front end.

### frontmpgSetFlags

```c
void frontmpgSetFlags(int flags);
```

Sets flag bits of the multiplayer front end.

Parameters:

- `flags`: Flag bits to set.

### settingsToMenus

```c
void settingsToMenus(void);
```

Copies the saved display setting into the menu variable.

### menusToSettings

```c
void menusToSettings(void);
```

Copies the menu variable into the saved display setting.

### frontmpgStartGame

```c
void frontmpgStartGame(void);
```

Builds the game parameters from the front end choices and starts the match.

### animStopImmediately

```c
void animStopImmediately(void);
```

Stops the character animations of all players and returns them to a rest pose.

### animTick

```c
void animTick(PageInfo *page);
```

Advances the stage character animation and its sound for the current player.

Parameters:

- `page`: Page being ticked.

---

## Related

- Uses: [front_mpg_layout](../../include/front_mpg_layout.md)
- Used By: none
- Related Blobs: none
