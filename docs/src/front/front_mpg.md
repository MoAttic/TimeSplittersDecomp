<!-- cakeunbake:generated, do not edit by hand -->

[Prev](front.md) | [Up](../../Home.md) | [Next](frontfx.md)

# front_mpg

Source: `src/front/front_mpg.c`

## Data

### struct Box

```c
struct Box
```

Menu box as this unit reads it: one drawable row or widget on a page.

Behavior:

- Gives the menu pages the rectangle, focus id, item descriptor and label of a box laid out by `stdMenumake`. Pages use it to place highlight bars, arrows and text on a row.

### struct MenuBox

```c
struct MenuBox
```

Header of a scrolling list inside a menu, with its items following it in memory.

Behavior:

- `isinlist` returns it for the list that holds an item. `menutick` scrolls each player so that the focused item stays visible and records the selected row.

Invariants:

- The `FrontMpgMenuItem` array of the list MUST start right after the header.

### struct ChallengeScore

```c
struct ChallengeScore
```

Saved record of one challenge for one player.

Behavior:

- The challenge page shows the best score only once `completed` is non-zero.

### struct FrontStats

```c
struct FrontStats
```

Saved statistics of one player, as the front end pages read them.

Behavior:

- `statsGetPlayer` and `statsGet` return it. The story page reads best times from it and the statistics page reads the favorite character, level counts and lifetime totals.

## Functions

### setStates

```c
void setStates(int s);
```

Moves all four players to the same menu step at once.

Behavior:

- Sets every entry of `state`.

Parameters:

- `s`: Step: 1 initialise, 2 choose, 3 handicap or new name, 4 team or typing, 5 ready, 6 started. Only the low byte is kept.

### makemtreeTitle

```c
void makemtreeTitle(void);
```

Refreshes the heading shown at the top of the current menu.

Behavior:

- Rebuilds `mtreetitle` from the title of the current depth only. A null title leaves it empty.

### pageRoot

```c
void pageRoot(void);
```

Forgets the menu history so that a new branch starts at the top.

Behavior:

- Sets the depth `mtreepos` to 0. No page is changed.

### pageOut

```c
void pageOut(void);
```

Takes the player back one menu level.

Behavior:

- Stops the acting sounds, lowers the depth, requests the page recorded there and plays sound 142. At the root no page is requested and the depth becomes -1.

### pageIn

```c
void pageIn(PageInfo *page);
```

Records that the player went one menu level deeper, so Back returns to the same row.

Behavior:

- Raises the depth, clears the title there, stores the focused id as the first focus of the page being left and plays sound 143. It does not change the page.

Invariants:

- The caller requests the new page itself with `frontPageSet`.

Parameters:

- `page`: Page being left.

### pageSetTitle

```c
void pageSetTitle(void *title);
```

Gives the current menu level its heading.

Behavior:

- Stores the title at the current depth and rebuilds `mtreetitle`.

Parameters:

- `title`: Title string, or null for none. It MUST stay valid while the level is on the stack.

### pageSet

```c
void pageSet(void *title, void *def);
```

Registers the running page as the current menu level, so that Back can return to it.

Behavior:

- Stores the page definition and title at the current depth.

Parameters:

- `title`: Title string, or null for none. It MUST stay valid while the level is on the stack.
- `def`: Page definition of the running page.

### menutick

```c
static void menutick(PageInfo *page, MenuDef *m);
```

Gives the front end menus their controls: focus movement, value changes, choosing and going back.

Behavior:

- Follows item links on direction pulses, skipping items with flag 0x4000, scrolls lists, and changes values with Left and Right. Cross marks a selectable list row, or enters a link item through `pageIn`, where id 0x8000 goes back. Triangle calls `pageOut`. Sounds give feedback.

Parameters:

- `page`: Page being ticked. Nothing happens while nothing is focused.
- `m`: Menu shown on the page.

### pagebackgroundGfx

```c
static void pagebackgroundGfx(PageInfo *page);
```

Draws everything a menu page shares behind its own content.

Behavior:

- Draws the effects backdrop for the page kind, a highlight bar behind the focused row, the heading and, three levels deep with an active cheat, a blinking cheats warning. It records the focused item for highlighting and restores the font.

Parameters:

- `page`: Page being drawn.

### splitMessageStart

```c
void splitMessageStart(int idx, int val, const char *str);
```

Puts a dialog into one player's message slot.

Behavior:

- Copies the text and stores the kind. Nothing is drawn until `splitMessageDraw`.

Parameters:

- `idx`: Player slot, 0 to 3.
- `val`: Kind of the dialog. 0 means no dialog.
- `str`: Text with `^1` to `^4` button prompts. At most 255 characters are kept.

### splitMessageClear

```c
void splitMessageClear(int idx);
```

Dismisses the dialog of a player.

Behavior:

- Sets the kind of the slot to 0.

Parameters:

- `idx`: Player slot, 0 to 3.

### splitMessageDraw

```c
void splitMessageDraw(int idx);
```

Shows a player's dialog in a framed box across the middle of the screen.

Behavior:

- Draws nothing for an empty slot. Otherwise draws the zoom box frame and the text centered in it.

Parameters:

- `idx`: Player slot, 0 to 3.

### splitMessageTick

```c
int splitMessageTick(int idx);
```

Reads the answer to a dialog from the buttons its text offers.

Behavior:

- Scans the text for `^1` to `^4` and checks the matching new press: Circle, Cross, Triangle, Square. It does not clear the dialog.

Parameters:

- `idx`: Player slot, 0 to 3, also the pad read.

Returns: The prompt number pressed, 1 to 4, or 0 when none or there is no dialog.

### setWindow

```c
void setWindow(int player, int players, int draw);
```

Sets the screen area that belongs to one player in split screen menus.

Behavior:

- Sets the window to the full screen, a half or a quadrant and marks `window` narrow for two or more players. With a title shown the top strip is left out. For two players with drawing on, it also draws the window and loads a matching projection matrix into the display list.

Parameters:

- `player`: Player index, 0 to 3.
- `players`: Number of players, 1 to 4.
- `draw`: Non zero to draw the window and set the clip, zero to only set the bounds.

### splitpageDraw

```c
void splitpageDraw(PageInfo *page, PageDef40 *def);
```

Draws every player's pane of a split screen page.

Behavior:

- Draws the menus of players 1 upward in their panes, then selects player 0 with its window and calls the `draw` hook of `def`.

Parameters:

- `page`: Outer page being drawn.
- `def`: Definition of the per player page.

### splitpageTick

```c
void splitpageTick(PageInfo *page, PageDef40 *def);
```

Runs every player's pane of a split screen page for one frame.

Behavior:

- Calls the tick of `def` for player 0 in its pane, then `frontTick` for the other players, and leaves player 0 selected. It flags in `mpg.stateFlags` whether a title takes up the top strip.

Parameters:

- `page`: Outer page being ticked.
- `def`: Definition of the per player page.

### splitpageInit

```c
void splitpageInit(void *def);
```

Opens the per player page for every additional player.

Behavior:

- For players 1 upward it clears their dialog and pending focus, requests the page and turns off the pointer flags. Player 0 is left selected.

Parameters:

- `def`: Page definition to open.

### displayOffsetXOnChange

```c
void displayOffsetXOnChange(int *val);
```

Applies the horizontal screen position setting as soon as it changes.

Behavior:

- Writes the new DX value into the display registers of both frame buffers.

Parameters:

- `val`: Setting value. Each step moves the picture by 4 units from 676.

### musicVolumeOnChange

```c
void musicVolumeOnChange(void);
```

Applies the music volume setting as soon as it changes.

Behavior:

- Calls `musicSetFrontEndVolume`.

### cheatOption

```c
char *cheatOption(int idx);
```

Decides whether a menu shows the cheats prompt.

Behavior:

- Picks the localized prompt text, fixed on US 1.1. It has no side effects.

Parameters:

- `idx`: Non zero when any cheat is available.

Returns: The prompt text, or null when `idx` is 0.

### messageGetState

```c
static int messageGetState(int idx);
```

Reads whether a player's message box has been answered.

Behavior:

- Returns the stored result. It has no side effects.

Parameters:

- `idx`: Player index, 0 to 3.

Returns: 0 while the message is up, else the answer.

### messagePageDraw

```c
static void messagePageDraw(void);
```

Draws the message box of the current player.

Behavior:

- Draws the zoom box and, once it has finished opening, the message text.

### defaultmessagetick

```c
static int defaultmessagetick(int pad);
```

Provides the plain OK or Back dismissal for a message without its own handler.

Behavior:

- Reads the new presses of the pad. It has no side effects.

Parameters:

- `pad`: Player whose pad is read.

Returns: 1 on Cross or Triangle, else 0.

### messagePageTick

```c
static void messagePageTick(void);
```

Keeps a message box open until its handler reports an answer.

Behavior:

- Stores the handler result. When non zero it plays sound 140, drops the top page and clears that pad. Otherwise it keeps the box animating.

### frontStartMessage

```c
void frontStartMessage(int arg, unsigned char *text, int colour, int (*func)(int));
```

Pops a message box over the current menu.

Behavior:

- Copies the text into the current player's box, sizes a centered zoom box to it and pushes the message page on top of the open pages.

Parameters:

- `arg`: Player whose pad answers, passed to `func`.
- `text`: Message text. At most 1023 bytes are copied.
- `colour`: RGBA text color.
- `func`: Handler that returns non zero to close, or null for Cross or Triangle.

### getPlayerDialogTitle

```c
char *getPlayerDialogTitle(int player, const char *title);
```

Pointer hazard: The copy is not length checked.

Labels a dialog title with the player it concerns when several play.

Behavior:

- Copies the title into `sDialogTitle` and appends the player number with two or more players.

Parameters:

- `player`: Player index from 0.
- `title`: Base title.

Returns: The shared `sDialogTitle` buffer.

### getPlayerSignOnMessage

```c
char *getPlayerSignOnMessage(int player, const char *message);
```

Pointer hazard: Neither buffer is length checked.

Prefixes a sign on message with the player it concerns when several play.

Behavior:

- Builds the text in `sDialogMessage`, adding the player prefix with two or more players.

Parameters:

- `player`: Player index from 0.
- `message`: Message body, which MAY be `sDialogMessage` itself. It MUST be shorter than 256 bytes.

Returns: The shared `sDialogMessage` buffer.

### signonLoadRetry

```c
void signonLoadRetry(void *p);
```

Begins reading the sign on file from a memory card, keeping the current card if one is chosen.

Behavior:

- Starts `mcseqLoad` into `signon_buf` with tag 10, hands the player's pad to the card prompts, clears the loaded file id and marks a card operation as running.

Parameters:

- `p`: Player index passed as a pointer value.

### signonLoadStart

```c
void signonLoadStart(void *p);
```

Loads a sign on after letting the player choose the card afresh.

Behavior:

- Forgets the known cards and calls `signonLoadRetry`.

Parameters:

- `p`: Player index passed as a pointer value.

### corruptLoadMessage

```c
void corruptLoadMessage(int player);
```

Warns that the sign on file on the card is damaged.

Behavior:

- Shows a card message that accepts Cross or Triangle and sets retry flag 8 in `mpg.stateFlags`.

Parameters:

- `player`: Player index.

### signonLoadTick

```c
int signonLoadTick(int player);
```

Carries a sign on load to its end, showing what went wrong and offering retries.

Behavior:

- Polls the card sequencer. A valid file, by version and CRC, is added to the sign on list and `signonloadfileid` is set. Errors, empty or duplicate files raise card messages, and the answers retry or give up. When finished it closes the card window and clears the busy flag.

Parameters:

- `player`: Player index.

Returns: 0 while running, 1 when finished, 2 when the player gave up with fewer than two cards.

### signonUpdateStart

```c
void signonUpdateStart(int player);
```

Restarts the profile save sequence of a player from its first step.

Behavior:

- Resets `soupstate` and the retry flags and marks a card operation as running.

Parameters:

- `player`: Player index, not read.

### signonUpdateTick

```c
int signonUpdateTick(int player);
```

Writes a player's profile and statistics back to its memory card, or to a newly chosen one.

Behavior:

- Loads the sign on file, creates it if missing, checks that the profile still fits or is still there, updates the entry, recomputes the CRC and saves. Problems raise card messages that offer retry or cancel. It updates `signoninfo` and closes the card window when done.

Parameters:

- `player`: Player index.

Returns: 0 while running, 1 when finished, 2 when abandoned.

Note: Card slot 8 in `signoninfo` marks a profile that is not saved, and it finishes at once.

### signonDeleteStart

```c
void signonDeleteStart(int player);
```

Arms the sequence that removes a profile from a card.

Behavior:

- Resets `soupstate`, clears retry flag 8 and marks a card operation as running.

Parameters:

- `player`: Player index, not read.

### signonDeleteTick

```c
int signonDeleteTick(int player);
```

Removes the profile `signontodelete` from its memory card.

Behavior:

- Loads the sign on file, confirms the id and name match, deletes the entry and saves with a new CRC. Only after a good save does it call `signonDelete`. Messages report mismatches and failures.

Parameters:

- `player`: Player whose pad answers.

Returns: 0 while running, 1 when finished, 2 when abandoned.

### frontmpgGetGunComboNum

```c
int frontmpgGetGunComboNum(int idx);
```

Looks up which weapon fills a slot of the chosen weapon set.

Behavior:

- Reads the custom pack when the set is 0 and the preset otherwise. It has no side effects.

Parameters:

- `idx`: Slot in the set, 0 to 4.

Returns: Weapon combo number, or 0 for an empty slot.

### weaponsetAvail

```c
int weaponsetAvail(int set);
```

Tells whether a preset weapon set may be picked yet.

Behavior:

- Only set index 8 depends on an unlock. It has no side effects.

Parameters:

- `set`: Preset index from 0, one less than the menu value.

Returns: Non zero when available.

### weaponSetDec

```c
void weaponSetDec(void);
```

Steps the weapon set setting backward.

Behavior:

- Plays sound 141 and moves `gv_weaponset` to the previous available value, wrapping from 0, the custom set, to 9.

### weaponSetInc

```c
void weaponSetInc(void);
```

Steps the weapon set setting forward.

Behavior:

- Plays sound 141 and moves `gv_weaponset` to the next available value, wrapping from 9 to 0, the custom set.

### weaponsPageDraw

```c
void weaponsPageDraw(PageInfo *page);
```

Draws the weapon set screen: the five slots of the set and the list to choose from.

Behavior:

- Draws the shared background, the slots of the current set and the scrolling weapon list, with cursor and scroll arrows when editing the custom set.

Parameters:

- `page`: Page being drawn. Focus 1 is the list.

### checkNoGuns

```c
int checkNoGuns(void);
```

Stands where a check for an empty custom weapon set would go.

Behavior:

- Does nothing.

Returns: Always 0.

### weaponsPageTick

```c
void weaponsPageTick(PageInfo *page);
```

Lets the player pick a weapon set or build the custom one.

Behavior:

- Rebuilds the weapon list. Left and Right change the set. In the list, Cross adds the weapon to the first free of five slots, Square removes the last one and Triangle leaves. It lays out the page menu.

Parameters:

- `page`: Weapon set page.

### chrsetsPageDraw

```c
void chrsetsPageDraw(PageInfo *page);
```

Draws the bot setup screen with its character list and ten bot rows.

Behavior:

- Draws the set name, each bot with team, skill and active columns, the selectable characters, the cursors, legends and a warning when bots sit on a team the map does not allow.

Parameters:

- `page`: Page being drawn. Focus 2 is the list and 3 the bot grid.

### botsetInit

```c
void botsetInit(int set);
```

Fills the bot roster from the chosen preset or custom set.

Behavior:

- Copies ten character ids into `chrsel`. Team, skill and active are kept.

Parameters:

- `set`: Set index: 0 to 7 presets, 8 to 10 custom.

### chrsetDec

```c
void chrsetDec(void);
```

Steps the bot set setting backward.

Behavior:

- Plays sound 141 and moves `gv_chrset` to the previous value, wrapping from 0 to 10 and skipping locked presets.

### chrsetInc

```c
void chrsetInc(void);
```

Steps the bot set setting forward.

Behavior:

- Plays sound 141 and moves `gv_chrset` to the next value, wrapping from 10 to 0 and skipping locked presets.

### chrsetsPageTick

```c
void chrsetsPageTick(PageInfo *page);
```

Lets the player choose a bot set and edit its members, teams and skills.

Behavior:

- Rebuilds the character list and roster. Cross places, moves or cycles the focused cell, Square removes a bot, Circle copies the column value to all rows and Triangle backs out. Character changes are kept only for custom sets, which it writes back to `custombotsets`.

Parameters:

- `page`: Bot setup page.

### checkUnavailableThings

```c
void checkUnavailableThings(void);
```

Drops any stored choice that the signed on players have not unlocked.

Behavior:

- Resets the list cursors, removes a locked weapon and weapon set, falls back from a locked bot set and blanks locked characters in the custom sets.

### numAllowedTeams

```c
int numAllowedTeams(void);
```

Counts the teams that the chosen map and mode permit.

Behavior:

- Reads `mpg.allowedteams`. It has no side effects.

Returns: 0 to 4.

### checkAllowedTeams

```c
void checkAllowedTeams(void);
```

Works out which of the four teams the chosen mode and custom map can support.

Behavior:

- Allows all teams, then on a custom map removes teams lacking the start points or bases the mode requires. Mode 4 allows only the first two. It writes `mpg.allowedteams`.

### countBots

```c
int countBots(int team);
```

Counts the active bots that will take part.

Behavior:

- Counts filled, active rows of `chrsel` on allowed teams. It has no side effects.

Parameters:

- `team`: 0 for all, else team 1 to 4.

Returns: Number of bots.

### selectableTeam

```c
int selectableTeam(int team);
```

Keeps players from all landing on one side with nobody to fight.

Behavior:

- Allows a team when another team has a bot or player, or some player has not chosen yet. Modes 4 and 6 allow only team 1. It has no side effects.

Parameters:

- `team`: Team 1 to 4.

Returns: Non zero when a player may join it.

### onlyoneselectableteam

```c
int onlyoneselectableteam(void);
```

Detects that the team choice is forced, so the menu can skip it.

Behavior:

- Tests all four teams with `selectableTeam`. It has no side effects.

Returns: The single selectable team 1 to 4, or 0 when there are several or none.

### checkOkToGo

```c
int checkOkToGo(void);
```

Blocks the start of a match whose teams cannot work.

Behavior:

- Checks that opponents and team mates exist for the mode and that a custom map has starts for two teams. On failure it opens a message box.

Returns: 1 when the match may start, else 0.

### drawTeamPlayers

```c
void drawTeamPlayers(int team, int *x, int y);
```

Draws or counts the icons of the human players on a team.

Behavior:

- Considers players who have reached team choice, all of them without team play.

Parameters:

- `team`: Team 1 to 4, ignored without team play.
- `x`: Cursor, advanced 16 pixels per icon drawn, or by 1 per player when counting.
- `y`: Top edge in pixels, or negative to only count.

### drawTeamBots

```c
void drawTeamBots(int team, int *x, int y, int flag);
```

Draws or counts the icons of the bots on a team.

Behavior:

- Considers active bots, all of them without team play.

Parameters:

- `team`: Team 1 to 4, ignored without team play.
- `x`: Cursor, advanced 16 pixels per icon drawn, or by 1 per bot when counting.
- `y`: Top edge in pixels, or negative to only count.
- `flag`: Non zero to tint icons in the team color under team play.

### drawBotSet

```c
void drawBotSet(int x, int y);
```

Summarizes on the options page which bots will join.

Behavior:

- Prints whether there are bots and then one icon per bot. Draws nothing in mode 6.

Parameters:

- `x`: Left edge in pixels.
- `y`: Top edge in pixels.

### drawLittleGuys

```c
void drawLittleGuys(void);
```

Shows along the bottom of character select who is on which side.

Behavior:

- Draws player and bot icons on one bar, or one bar per allowed team, widening an overfull one. Draws nothing in mode 6.

### drawWarning

```c
void drawWarning(int x, int y, char *msg);
```

Draws a flashing warning line with its symbol.

Behavior:

- Draws image 36 and the text pulsing with `flashalpha`, then restores the font.

Parameters:

- `x`: Left edge in pixels.
- `y`: Top edge in pixels.
- `msg`: Warning text.

### audiovideoPageDraw

```c
void audiovideoPageDraw(PageInfo *page);
```

Shows screen edge markers while the player adjusts the picture position.

Behavior:

- Draws the shared background and, with the position row focused, flashing corner brackets and a border.

Parameters:

- `page`: Audio and video page.

### audiovideoPageTick

```c
void audiovideoPageTick(PageInfo *page);
```

Runs the audio and video settings page.

Behavior:

- Sets the heading, hides the volume rows of disabled music or sound and runs the menu.

Parameters:

- `page`: Audio and video page.

### tlhAdjustChrPosition

```c
void tlhAdjustChrPosition(CharProp *p);
```

Nudges certain preview characters so that they stand well in the picture.

Behavior:

- Offsets x and z for character ids 2, 27, 28, 62, 40, 46 and 60 and leaves others alone.

Parameters:

- `p`: Preview character.

### selectChar

```c
void selectChar(int player, int chr);
```

Swaps the 3D preview model of a player for another character.

Behavior:

- Deletes the old character, weapons and stage prop, freeing textures no other preview uses, then creates the new one with its idle animation in front of the camera.

Parameters:

- `player`: Player index, 0 to 3.
- `chr`: Character id.

### rotateChar

```c
void rotateChar(CharProp *p, float angle);
```

Turns a preview character to a fixed facing.

Behavior:

- Sets the angle of the prop and its character data and stops any spin.

Parameters:

- `p`: Preview character.
- `angle`: Heading in degrees.

### drawChar

```c
void drawChar(CharProp *p);
```

Renders a player's preview character with its weapons, prop and stage.

Behavior:

- Applies the model offset and facing, draws the opaque and then the translucent parts when visible, and adds the slide offset of the current player.

Parameters:

- `p`: Preview character of the current player.

Note: It changes the positions of the preview objects, which `animTick` undoes on the next frame.

### drawSelectCharArrows

```c
void drawSelectCharArrows(int y, char *text);
```

Draws the left and right arrows around a choice.

Behavior:

- Places the arrows around the screen center, wide enough for the text.

Parameters:

- `y`: Top of the row in pixels.
- `text`: Label between the arrows, or null for the default width.

### drawCharName

```c
void drawCharName(PageInfo *page, u16 id, char *name, int selected);
```

Prints a character name on a menu row.

Behavior:

- Centers the name at the box with `id`, flashing with arrows when selected. Draws nothing without such a box.

Parameters:

- `page`: Page that holds the box.
- `id`: Box id of the row.
- `name`: Name to print.
- `selected`: Non zero when the player can change it.

### chrplayerPageDraw

```c
void chrplayerPageDraw(PageInfo *page);
```

Draws one player's pane of character select.

Behavior:

- Draws the preview model, the focus bar and the name, handicap or team row that matches the player's step.

Parameters:

- `page`: Pane page.

### resetchrprops

```c
void resetchrprops(void);
```

Removes all preview characters when the front end is left.

Behavior:

- Frees their textures and props and resets the object textures.

### chrplayerPageTick

```c
void chrplayerPageTick(PageInfo *page);
```

Takes one player through character, handicap and team choice to ready.

Behavior:

- Steps `state` for the current player, saving character, handicap and team into the profile. Triangle steps back, and for player 0 at the first step leaves the page. When all are ready, player 0 starts the match with Cross or Start.

Parameters:

- `page`: Pane page.

### characterselectPageDraw

```c
void characterselectPageDraw(PageInfo *page);
```

Draws the split screen character select page.

Behavior:

- Draws the shared background and every player pane.

Parameters:

- `page`: Character select page.

### characterselectPageDrawAfter

```c
void characterselectPageDrawAfter(void);
```

Draws the team line up over the finished panes.

Behavior:

- Restores the full screen window and clip and calls `drawLittleGuys`.

### characterselectPageTick

```c
void characterselectPageTick(PageInfo *page);
```

Runs character select for all players of an arcade or challenge style match.

Behavior:

- On first entry it builds the panes and preview models, replacing unplayable profile characters. Each frame it allows the matching cheats and ticks the panes.

Parameters:

- `page`: Character select page.

### fxCreateStage

```c
void fxCreateStage(int player);
```

Places the pedestal that a player's preview character stands on.

Behavior:

- Creates prop 497 once per player and positions it in front of the camera.

Parameters:

- `player`: Player index, 0 to 3.

### fxSelectCharReset

```c
void fxSelectCharReset(void);
```

Returns the preview presentation of all players to rest.

Behavior:

- Resets slides, chosen characters, camera flashes, lights and acting sound handles.

### fxSelectCharLeft

```c
void fxSelectCharLeft(int story);
```

Chooses the previous character for the current player.

Behavior:

- Writes the profile character: the other story character, or the previous playable one in `characterorder` with wrapping.

Parameters:

- `story`: Non zero to toggle between the two characters of the story level.

### fxSelectCharRight

```c
void fxSelectCharRight(int story);
```

Chooses the next character for the current player.

Behavior:

- Writes the profile character: the other story character, or the next playable one in `characterorder` with wrapping.

Parameters:

- `story`: Non zero to toggle between the two characters of the story level.

### actingsoundStop

```c
void actingsoundStop(int idx);
```

Silences the voice of a preview character's performance.

Behavior:

- Stops the delayed sound of the player, if any, and clears the handle.

Parameters:

- `idx`: Player index, 0 to 3.

### fxSelectCharInit

```c
void fxSelectCharInit(int player, int chr);
```

Asks the preview to change to another character.

Behavior:

- Creates the first model at once. Later ones slide in from the side given by the Left flag of `front`. It stops the acting sound.

Invariants:

- `front` SHOULD be the front end of `player`.

Parameters:

- `player`: Player index, 0 to 3.
- `chr`: Character id wanted.

### fxSelectCharTick

```c
void fxSelectCharTick(int story);
```

Animates the sliding change of preview characters and the camera flash.

Behavior:

- Moves the current player's slide, swaps the model off screen and, while a direction stays held, keeps stepping faster through characters. It also advances the flash and tilts the preview light.

Parameters:

- `story`: Non zero for the two character story choice.

### fxSelectCharGfx

```c
void fxSelectCharGfx(void);
```

Draws the current player's preview with its camera flash.

Behavior:

- Calls `drawChar` and, while flashing outside level teardown, adds a white burst and closing black shutter bars.

### fxSelectCharFlashInit

```c
void fxSelectCharFlashInit(int idx);
```

Fires the camera flash that marks a character being confirmed or released.

Behavior:

- Arms the flash of the player and plays sound 146.

Parameters:

- `idx`: Player index, 0 to 3.

### gameoptionsMake

```c
void gameoptionsMake(void);
```

Sets the default match options of every game mode.

Behavior:

- Fills the 8 entries of `gmoptions` and resets the handicap, spawn gun and bag shooting settings.

### getGameModeOptions

```c
void getGameModeOptions(int idx);
```

Brings the remembered options of a mode into the menu settings.

Behavior:

- Applies the 8 stored values through `gvSetValue`, which runs their change handlers.

Parameters:

- `idx`: Game mode number, 0 to 7.

### storeGameModeOptions

```c
void storeGameModeOptions(int idx);
```

Remembers the current option settings for a mode.

Behavior:

- Copies the 8 menu values into `gmoptions`.

Parameters:

- `idx`: Game mode number, 0 to 7.

### arcadeoptionsPageDraw

```c
void arcadeoptionsPageDraw(PageInfo *page);
```

Draws the match options page.

Behavior:

- Draws the shared background and the bot summary.

Parameters:

- `page`: Options page.

### arcadeoptionsPageTick

```c
void arcadeoptionsPageTick(PageInfo *page);
```

Lets the player tune the chosen mode, its weapons and bots, and start.

Behavior:

- Builds the option rows of the mode, stores them, and cycles weapon and bot sets with Left and Right. Cross opens those pages or, like Start, goes to character select when `checkOkToGo` passes.

Parameters:

- `page`: Options page.

### cheatOnChange

```c
void cheatOnChange(int *val);
```

Keeps the set of switched on cheats consistent.

Behavior:

- Sets or clears the cheat bit in `selectedcheats`. Bits 0 and 1, 6 and 7, and 8 to 12 form groups where choosing one clears the others.

Parameters:

- `val`: Value field of the changed entry in `gv_cheats`.

### cheatsPageDraw

```c
void cheatsPageDraw(PageInfo *page);
```

Draws the cheats list page.

Behavior:

- Draws the shared background and, when the list is longer than its rows, pulsing scroll arrows.

Parameters:

- `page`: Cheats page.

### cheatsPageTick

```c
void cheatsPageTick(PageInfo *page);
```

Lets the player switch unlocked cheats on and off.

Behavior:

- Builds one toggle for each cheat that is unlocked and allowed in arcade or story, chosen by flag 0x40, and runs the menu.

Parameters:

- `page`: Cheats page.

### arcadeMmloadPageDraw

```c
void arcadeMmloadPageDraw(PageInfo *page);
```

Draws the custom map file browser.

Behavior:

- Draws its frame, dimmed unless on top, and with a list the focus bar, scroll arrows and the date and time of each card file.

Parameters:

- `page`: Map load page.

### arcadeMmloadPageTick

```c
void arcadeMmloadPageTick(PageInfo *page);
```

Lets the player load a custom map from a memory card or pick a built in one.

Behavior:

- Steps `mfstate`: read the card directory, list up to 10 maps, then load the chosen map into `mmtempbuffer` and check its CRC, magic and version. Square reloads and Triangle closes. Success sets flag 0x80, and failures show a message.

Parameters:

- `page`: Map load page.

### tilesetOnChange

```c
void tilesetOnChange(u16 *val);
```

Saves a new tile set choice into the loaded custom map.

Behavior:

- Writes the value into the map information in `mmtempbuffer`. Does nothing without a loaded map.

Parameters:

- `val`: Tile set value field.

### arcadePageDraw

```c
void arcadePageDraw(PageInfo *page);
```

Draws the arcade level choice with details of a custom map.

Behavior:

- Draws the shared background, the level name with arrows and, for a loaded custom map, its name and description. Draws only the background while the map browser is open.

Parameters:

- `page`: Arcade page.

### arcadePageTick

```c
void arcadePageTick(PageInfo *page);
```

Lets the player choose an arcade level and game mode, or load or edit a custom map.

Behavior:

- Cycles unlocked levels with Left and Right and lists the modes the level supports. Cross or Start opens the mode options, the map browser or the map editor level 103. Circle opens cheats.

Parameters:

- `page`: Arcade page.

### storychrselPageDraw

```c
void storychrselPageDraw(PageInfo *page);
```

Draws one player's pane of the story character choice.

Behavior:

- Draws the preview model and, while choosing, its name.

Parameters:

- `page`: Pane page.

### storychrselPageTick

```c
void storychrselPageTick(PageInfo *page);
```

Takes one player through the story character choice to ready.

Behavior:

- Left and Right swap the two characters of the level, Cross or Start confirms and Triangle backs out. When all are ready, player 0 starts the game.

Parameters:

- `page`: Pane page.

### storychrPageDraw

```c
void storychrPageDraw(PageInfo *page);
```

Draws the split screen story character page.

Behavior:

- Draws the shared background and every player pane.

Parameters:

- `page`: Story character page.

### storychrPageTick

```c
void storychrPageTick(PageInfo *page);
```

Runs character choice for a story game.

Behavior:

- On first entry it gives each player one of the two level characters and builds panes and previews. Each frame it allows the matching cheats and ticks the panes.

Parameters:

- `page`: Story character page.

### storyPageDraw

```c
void storyPageDraw(PageInfo *page);
```

Draws the story level choice with best times.

Behavior:

- Draws the level name, arrows and the best time of each of the three difficulties, solo for one player and co-op otherwise.

Parameters:

- `page`: Story page.

### storyDifficultyAvail

```c
int storyDifficultyAvail(int lvl, int diff);
```

Gates higher story difficulties behind completing the earlier group of levels.

Behavior:

- Levels 3 to 5 require levels 0 to 2 at that difficulty, and levels 6 to 8 require levels 3 to 5. It has no side effects.

Parameters:

- `lvl`: Story level index, 0 to 8.
- `diff`: Difficulty to test, 1 or 2 from the menu.

Returns: 1 when the difficulty may be played, else 0.

Note: The first three levels, and any level while `pcarray[0]` is set, always pass.

### storyPageTick

```c
static void storyPageTick(PageInfo *page);
```

Lets the player pick a story level and difficulty.

Behavior:

- Greys out locked difficulties, cycles available levels with Left and Right, opens cheats with Circle and, on Cross or Start on a difficulty, stores it in `gameparms` and goes to character choice.

Parameters:

- `page`: Story page.

### challengechrPageDraw

```c
void challengechrPageDraw(PageInfo *page);
```

Draws the fixed character a challenge is played as.

Behavior:

- Draws the background, the preview and, while choosing, the name without arrows.

Parameters:

- `page`: Challenge character page.

### challengechrPageTick

```c
void challengechrPageTick(PageInfo *page);
```

Confirms the start of a challenge with its preset character.

Behavior:

- Sets up the preview once. Player 0 confirms with Cross or Start twice to begin, and Triangle steps back or leaves.

Parameters:

- `page`: Challenge character page.

### challengePageDraw

```c
void challengePageDraw(PageInfo *page);
```

Draws the challenge choice with the best result so far.

Behavior:

- Draws the challenge title, arrows and the recorded score of player 0 or a placeholder.

Parameters:

- `page`: Challenge page.

### challengePageTick

```c
static void challengePageTick(PageInfo *page);
```

Lets the player pick a challenge.

Behavior:

- Cycles the available ones of the 27 challenges with Left and Right, shows the description and goes to the character page on Cross or Start.

Parameters:

- `page`: Challenge page.

### statisticsPageDraw

```c
void statisticsPageDraw(PageInfo *page);
```

Shows a player's lifetime statistics and favorite character.

Behavior:

- Picks the totals for the selected player and type, finds the most used character and draws the selected category.

Parameters:

- `page`: Statistics page.

Note: On equal use the later character wins.

### statisticsPageDrawInfo

```c
void statisticsPageDrawInfo(int left, int right, u32 colour, LifeStats *stats, int type, int category, int player);
```

Prints one category of statistic rows.

Behavior:

- Prints the general rows, such as play time, kills, favorite level and weapon, or the shooting, distance and award rows. Rows that do not apply to the type say so.

Parameters:

- `left`: X of the labels in pixels.
- `right`: Right edge of the values in pixels.
- `colour`: RGBA text color.
- `stats`: Totals to show.
- `type`: 0 overall, 1 story, 2 arcade, 3 challenge.
- `category`: 0 for the general rows, else the shooting rows.
- `player`: Player index for the per level counts.

### statisticsPageTick

```c
void statisticsPageTick(PageInfo *page);
```

Runs the statistics page selectors.

Behavior:

- Fills the player, type and category choices from the signed on players and runs the menu.

Parameters:

- `page`: Statistics page.

### gametypePageDraw

```c
void gametypePageDraw(PageInfo *page);
```

Draws the game type page.

Behavior:

- Draws the shared background.

Parameters:

- `page`: Game type page.

### gametypePageTick

```c
void gametypePageTick(PageInfo *page);
```

Lets the players pick story, arcade, challenge or the extra item.

Behavior:

- Greys out modes the player count does not allow and hides locked rows. It records the mode in `mpg.gamemode`, starts level 105 from the extra item, and on Triangle saves settings and goes back.

Parameters:

- `page`: Game type page.

### makesignonmenu

```c
void makesignonmenu(void);
```

Rebuilds the list of profiles the players can sign on with.

Behavior:

- Fills `somi` with new, load and every profile ordered by card slot, and `signonids` to match. Entries that are taken, pending deletion or blocked by a card operation are greyed out, as is new at 144 profiles.

### signonplrPageDraw

```c
void signonplrPageDraw(PageInfo *input);
```

Draws one player's sign on pane.

Behavior:

- Draws the heading or signed on name, the profile rows colored by card slot, the delete hint and arrow, and the keyboard while a name is typed.

Parameters:

- `input`: Pane page.

### signonplrPageTick

```c
void signonplrPageTick(PageInfo *page);
```

Takes one player from the profile list to signed on and ready.

Behavior:

- Steps `state`: list, typing a new name, ready. Cross signs on, creates or loads, Square requests deletion and Triangle backs out, leaving the page for player 0 when all are idle. Card work is only requested here through flags that `signonPageTick` serves.

Parameters:

- `page`: Pane page.

### signonPageDrawBefore

```c
void signonPageDrawBefore(PageInfo *page);
```

Draws the background and player panes of the sign on page.

Behavior:

- Skips the panes once everyone is ready.

Parameters:

- `page`: Sign on page.

### soZoomStart

```c
void soZoomStart(int player);
```

Begins the box that grows out of a player's pane into a dialog.

Behavior:

- Records the starting rectangle for the pane and arms 10 frames.

Parameters:

- `player`: Player whose pane it grows from.

### soZoomGfx

```c
void soZoomGfx(void);
```

Draws the growing dialog frame.

Behavior:

- Interpolates from the pane rectangle toward the dialog rectangle by the frames left and ends the animation after the last one.

### signonPageDrawAfter

```c
void signonPageDrawAfter(void);
```

Draws the sign on dialogs over the panes.

Behavior:

- Restores the full window, then draws the zoom animation or the pending delete or message dialog.

### signonPageTick

```c
void signonPageTick(PageInfo *page);
```

Serves the players' sign on requests one at a time and moves on when all are ready.

Behavior:

- Handles message, load, save and delete requests through the card sequences, rebuilds the profile list and ticks the panes. When everyone is ready it applies settings, combines statistics, drops locked choices and opens the game type page.

Parameters:

- `page`: Sign on page.

### nplayersPageGfx

```c
void nplayersPageGfx(PageInfo *page);
```

Draws the title screen.

Behavior:

- Draws the shared background with the logo.

Parameters:

- `page`: Title page.

### nplayersPageTick

```c
void nplayersPageTick(PageInfo *page);
```

Runs the title screen where the number of players is chosen.

Behavior:

- Greys out counts above the connected pads and waits for the logo intro. Cross or Start then fixes `frontmpg_numplayers` and opens sign on. It also runs the attract demo timer.

Parameters:

- `page`: Title page.

Note: Start on the current player's pad also calls `emPrintStats`.

### setlastgamemodepage

```c
void setlastgamemodepage(void);
```

Returns the players to the menu they started their last game from.

Behavior:

- From `mpg.lastMode` it requests the story, options, challenge or game type page and sets the menu depth. It clears the statistics pending flag.

Invariants:

- `mpg.lastMode` SHOULD be 2, 3, 4 or 6. Other values request no page.

### setStatsUpdatePage

```c
int setStatsUpdatePage(void);
```

Offers to save statistics when anyone plays with a profile kept on a card.

Behavior:

- Finds the first such player and opens the statistics save page for them.

Returns: 1 when the page was opened, 0 when nobody needs saving.

### statsupdatePageDraw

```c
void statsupdatePageDraw(PageInfo *page);
```

Draws the save statistics prompt.

Behavior:

- Draws the background and the pending dialog of `so_player`.

Parameters:

- `page`: Save statistics page.

### statsupdatePageTick

```c
void statsupdatePageTick(PageInfo *page);
```

Asks each card profile in turn whether to save and does the saving.

Behavior:

- Cross runs `signonUpdateTick` for the player and Triangle skips. After the last one it returns to the previous game menu.

Parameters:

- `page`: Save statistics page.

### goodiesGetMisc

```c
int goodiesGetMisc(void);
```

Encodes the miscellaneous unlocks as bits.

Behavior:

- Reads the current unlock state. It has no side effects.

Returns: Bit 0 for challenge mode, bit 1 for the extra weapon set.

### goodiesGetLevels

```c
int goodiesGetLevels(void);
```

Encodes the unlocked levels as bits.

Behavior:

- Tests levels 2 to 30. It has no side effects.

Returns: Bit n set when level n is available.

### goodiesGetAvailableChrs

```c
void goodiesGetAvailableChrs(u8 *buf);
```

Encodes which characters are available.

Behavior:

- Writes three words of bits indexed by position in `characterorder`.

Parameters:

- `buf`: Receives 12 bytes, word aligned.

### goodiesGetPlayableChrs

```c
void goodiesGetPlayableChrs(u8 *buf);
```

Encodes which characters are playable.

Behavior:

- Writes three words of bits indexed by position in `characterorder`.

Parameters:

- `buf`: Receives 12 bytes, word aligned.

### goodiesGetBotSets

```c
int goodiesGetBotSets(void);
```

Encodes the unlocked preset bot sets as bits.

Behavior:

- Tests the 8 presets. It has no side effects.

Returns: Bits 9 to 16 for presets 0 to 7.

### frontmpgStoreGoodies

```c
void frontmpgStoreGoodies(void);
```

Takes a snapshot of everything unlocked, to spot new unlocks later.

Behavior:

- Saves cheats, levels, bot sets, miscellaneous and character bits into the `goodies_` variables.

### frontmpgNewGoodies

```c
int frontmpgNewGoodies(void);
```

Tells whether anything was unlocked since the last snapshot.

Behavior:

- Compares the current state with the snapshot without changing it.

Returns: 1 when something differs, else 0.

### getNextGoodieString

```c
char *getNextGoodieString(void);
```

Announces unlocks one category at a time.

Behavior:

- Finds the first category that differs from the snapshot, updates that part of the snapshot and returns its message.

Returns: The announcement text, or null when nothing is left to report.

### goodieMessage

```c
void goodieMessage(char *msg);
```

Starts or clears an unlock announcement.

Behavior:

- With text it plays sound 145 and starts the timer at 1. With null it sets the timer to 0.

Parameters:

- `msg`: Text that stays valid while shown, or null. Its newlines are edited during drawing.

### goodieMessageGfx

```c
void goodieMessageGfx(int frame, u32 color);
```

Draws the announcement as it slides in, rests and slides out.

Behavior:

- Slides in from the right over the first second, rests, and leaves to the left during the fourth second. Lines are centered, and `~` or a backquote style them as in menu messages. Font and dither are restored.

Parameters:

- `frame`: Animation time in frames. 0 draws nothing.
- `color`: RGBA text color.

### goodiesPageGfx

```c
void goodiesPageGfx(void);
```

Draws the unlock screen.

Behavior:

- Draws the goodies backdrop, the announcement with a trail of 8 delayed copies and, for part of the timeline, a continue prompt.

### goodiesPageTick

```c
void goodiesPageTick(void);
```

Runs the unlock screen through every new announcement, then returns to the menus.

Behavior:

- Advances the timer by 2 per frame, holds at the middle until Cross, lets Cross hurry the slides, and fetches the next announcement. At the end it opens the statistics save page or the previous game menu.

### frontmpgSetGoodiesPage

```c
void frontmpgSetGoodiesPage(void);
```

Opens the unlock screen.

Behavior:

- Clears the player 0 dialog and busy flags, requests the page and starts the first announcement.

### demoplaybackTick

```c
void demoplaybackTick(void);
```

Starts an attract demo when nobody touches the title screen.

Behavior:

- Counts 90 seconds, restarted while any button of pad 0 is held. On expiry it starts the demo `curdemo`, which cycles 1 to 7.

### frontmpgMake

```c
void frontmpgMake(void);
```

Sets the front end choices to their defaults once at program start.

Behavior:

- Clears `mpg`, picks the default arcade level and bot roster, empties the custom bot sets, resets remembered focus and mode options.

Note: US 1.1 also builds the set name tables here.

### frontmpgPreload

```c
void frontmpgPreload(void);
```

Queues everything the front end level needs.

Behavior:

- Preloads effects, gui and zoom box art, the menu weapon and stage props and the built in maps.

### frontmpgReset

```c
void frontmpgReset(void);
```

Brings the front end up and opens the page that fits how the player got here.

Behavior:

- Resets menu art, colors, fonts and previews, allocates `signon_buf` and requests the title, unlock, statistics, game or arcade page according to `mpg.lastMode`.

### frontmpgEnd

```c
void frontmpgEnd(void);
```

Releases front end resources when the level ends.

Behavior:

- Calls `resetchrprops`.

### frontmpgSetFlags

```c
void frontmpgSetFlags(int flags);
```

Lets other code leave a request for the front end.

Behavior:

- ORs the bits into `mpg.stateFlags`.

Parameters:

- `flags`: Bits to set. 0x10000 asks to offer saving statistics.

### settingsToMenus

```c
void settingsToMenus(void);
```

Shows the stored screen position in the menu.

Behavior:

- Copies the first settings value into `gv_dispx`, which applies it to the display.

### menusToSettings

```c
void menusToSettings(void);
```

Keeps the screen position chosen in the menu.

Behavior:

- Copies the value of `gv_dispx` into the settings.

### frontmpgStartGame

```c
void frontmpgStartGame(void);
```

Turns the menu choices into game parameters and leaves for the match.

Behavior:

- Fills `gameparms` for story, challenge or arcade: level, mode, limits, rules, teams, players and bots. It records `mpg.lastMode`, snapshots the unlocks and calls `gameDeferedReset`.

Invariants:

- The sign on, game type and mode choices MUST be complete.

### animStopImmediately

```c
void animStopImmediately(void);
```

Freezes the preview characters as the match starts.

Behavior:

- Zeroes the animation speed of each player's character and stage prop and updates the prop matrices.

### animTick

```c
void animTick(PageInfo *page);
```

Acts out the preview performance of the current player's character.

Behavior:

- Undoes the slide offset, then on character pages plays idle or confirmed animations, spawns and removes weapons and props, flashes muzzles and starts the acting sound.

Invariants:

- The player's preview character and stage MUST exist.

Parameters:

- `page`: Page being ticked. Other pages only get the offset removed.

---

## Related

- Uses: [front_mpg_layout](../../include/front_mpg_layout.md), [game_libc](../../include/game_libc.md)
- Used By: none
- Related Blobs: none
