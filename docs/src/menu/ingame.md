<!-- cakeunbake:generated, do not edit by hand -->

[Prev](debugmenu.md) | [Up](../../Home.md) | [Next](menu.md)

# ingame

Source: `src/menu/ingame.c`

## Data

### struct IgmControlConfig

```c
struct IgmControlConfig
```

The saved control settings of a player, seen through the controls pointer of the player.

Behavior:

- controlOnChange writes a changed binding here as well while the custom layout is chosen.

Invariants:

- `preset` is the control layout number. 0 is the custom layout.
- `flags` holds option bits: 0x1 inverted look, 0x2 aim mode, 0x4 crouch mode, 0x8 look ahead, 0x10 vibration, 0x20 and 0x40 vibration mode, 0x80 auto aim.
- `bindings` is indexed by control number. Controls 10 through 17 hold a stick axis, 0 through 3, and the others a button mask.

### struct PageDef

```c
struct PageDef
```

The definition of a front end page as the in game menu declares it.

Behavior:

- challenge_page, story_page and main_page are its instances. The front end calls their functions each frame while the page is open.

Invariants:

- `tick` runs each frame to handle input.
- `draw` runs each frame before the boxes of the page are drawn.
- `param` sets the box selected when the page opens, in its low 16 bits. It is 0 or 1 here.
- `unkc` is the slot of a second draw call made after the boxes. It MUST be 0 or a function, and is 0 here.

### struct RankEntry

```c
struct RankEntry
```

One row of the in game scoreboard.

Behavior:

- drawRankingsTable fills one per character or team and bubbleSort orders pointers to them from the highest score down.

Invariants:

- `score` is the sort key: a kill count on tabs 1 and 2, or the team score on tab 3.
- `chr` is the character shown, on tab 3 the first one found on the team. It MUST NOT be null in a drawn row.

### struct ControlBox

```c
struct ControlBox
```

A menu draw box built on the stack for one row of the custom controls page.

Behavior:

- setupcontrols_pageGfx fills it with makebox, sets the item and passes it to drawMenuitem.

Invariants:

- `fields` is the 16 byte box header that makebox writes: position, size, id, flags and draw function.
- `item` is the menu item drawn. It MUST NOT be null.
- `flags` is the text slot of the box despite its name. It is set to 0 so drawMenuitem draws no label of its own.

### struct IgmDrawableItem

```c
struct IgmDrawableItem
```

A view of an in game menu item with its drawing functions.

Behavior:

- main_pageGfx reads it from the item of the current tab and calls draw, then overlay, skipping null ones.

Invariants:

- `tick` handles input and is called by mainPageTick. It MAY be null.
- `draw` draws the content of the item. It MAY be null.
- `title` is the id of the selected entry, copied to the page when the item becomes current.
- `padA` is the halfword after title. It is not read through this view.
- `overlay` draws on top after draw. It MAY be null.

## Functions

### topmenuTick

```c
void topmenuTick(MenuPage *page);
```

Switches tabs of the pause menu from the pad.

Behavior:

- Buttons 0x8000 and 0x2000 step left and right over the 10 tabs, skipping hidden ones, and play sound 140 on a change. Also advances the tab timer.

Parameters:

- `page`: Menu page being ticked, unused.

### topmenuGfx

```c
void topmenuGfx(MenuPage *page);
```

Draws the title bar of the pause menu for the current player.

Behavior:

- Prints the tab title with the player number filled in, or a press start prompt, then either a back hint inside a submenu or arrows to the other tabs.

Parameters:

- `page`: Menu page whose selected item is highlighted.

### inPage

```c
void inPage(int player, IgmItem *item);
```

Queues a submenu under a player's current tab.

Behavior:

- Sets it pending, plays sound 140 and raises the menu depth.

Parameters:

- `player`: Player index, 0 through 3.
- `item`: Page to show.

### outPage

```c
void outPage(int player, IgmItem *item);
```

Queues the page to go back to under a player's current tab.

Behavior:

- Sets it pending, plays sound 142 and lowers the menu depth.

Parameters:

- `player`: Player index, 0 through 3.
- `item`: Page to return to.

### ingameMenutick

```c
void ingameMenutick(MenuPage *page, void *menu);
```

Handles the pad on a list of menu items.

Behavior:

- Moves the cursor past disabled items, scrolls the list, changes the value of a slider with the pad, and on buttons 0x40 and 0x10 opens a submenu or goes back.

Parameters:

- `page`: Page holding the id of the selected item. Nothing happens when it is 0.
- `menu`: Menu that owns the items.

### drawRankingsTable

```c
void drawRankingsTable(int cur);
```

Draws a scoreboard of characters or teams, best first.

Behavior:

- Tab 1 counts each character's kills of this player, tab 2 this player's kills of each, both skipping zeros, and tab 3 ranks scores. Shows at most 8 rows, 10 in eu, fewer with several players, keeping this player's tab 3 row in view.

Parameters:

- `cur`: Tab being shown, 1 through 3.

### controlOnChange

```c
void controlOnChange(GameVar *var);
```

Applies a changed custom control option to the player's bindings.

Behavior:

- Turns the option value into a stick axis or a button mask and stores it, also in the saved profile controls while the custom layout is chosen.

Parameters:

- `var`: Changed variable, an entry of gv_controls.

### setupControlItems

```c
static inline void setupControlItems(void);
```

Binds the custom control menu items to the player's current bindings.

Behavior:

- Rebuilds one variable per control item with its value, range, display and change handler.

### customcontrols_makemenu

```c
void customcontrols_makemenu(void);
```

Binds the custom control menu items to the player's current bindings.

Behavior:

- Rebuilds one variable per control item with its value, range, display and change handler, then sets the visible row count from the screen mode.

### setupcontrols_pageGfx

```c
void setupcontrols_pageGfx(MenuPage *page);
```

Draws the visible rows of the custom controls page.

Behavior:

- Draws each row with its label and value and highlights the selected one. Versions other than us-1.1 rebind the items first.

Parameters:

- `page`: Page holding the id of the selected item.

### setupcontrols_pageTick

```c
void setupcontrols_pageTick(MenuPage *page);
```

Handles input on the custom controls page.

Behavior:

- Rebinds the items, blocks value changes unless the custom layout is chosen, restores the saved bindings on button 0x10 in the custom layout, and ticks the menu.

Parameters:

- `page`: Page being ticked.

### aimmode_onchange

```c
void aimmode_onchange(int *val);
```

Applies the aim mode option.

Behavior:

- Sets bit 0x2 of the player's control flags when the value is 0, else clears it.

Parameters:

- `val`: New option value, 0 or 1.

### crouchmode_onchange

```c
void crouchmode_onchange(int *val);
```

Applies the crouch mode option.

Behavior:

- Sets bit 0x4 of the player's control flags when the value is 0, else clears it.

Parameters:

- `val`: New option value, 0 or 1.

### lookahead_onchange

```c
void lookahead_onchange(int *val);
```

Applies the look ahead option.

Behavior:

- Sets bit 0x8 of the player's control flags when the value is nonzero, else clears it.

Parameters:

- `val`: New option value.

### invlook_onchange

```c
void invlook_onchange(int *val);
```

Applies the inverted look option.

Behavior:

- Sets bit 0x1 of the player's control flags when the value is nonzero, else clears it.

Parameters:

- `val`: New option value.

### config_onchange

```c
void config_onchange(u16 *val);
```

Applies a new control layout choice.

Behavior:

- Stores it in the player's controls and calls playerSetControls.

Parameters:

- `val`: Layout number.

### setup_vars

```c
void setup_vars(void);
```

Loads the control option variables from the current player.

Behavior:

- Sets the aim, crouch, look ahead, inverted look and layout variables.

### setup_pageGfx

```c
void setup_pageGfx(void);
```

Keeps the control options current while the page draws.

Behavior:

- Calls setup_vars.

### setup_pageTick

```c
void setup_pageTick(MenuPage *page);
```

Handles input on the control setup page.

Behavior:

- Reloads the variables, opens the custom controls page on button 0x40 when the custom layout is chosen, sizes the sliders for split screen and ticks the menu.

Parameters:

- `page`: Page being ticked.

### autoaim_onchange

```c
void autoaim_onchange(int *val);
```

Applies the auto aim option.

Behavior:

- Sets bit 0x80 of the player's control flags when the value is nonzero, else clears it.

Parameters:

- `val`: New option value.

### wpchange_onchange

```c
void wpchange_onchange(int *val);
```

Applies the weapon change option.

Behavior:

- Stores the value in the player's controls.

Parameters:

- `val`: New option value.

### vibration_onchange

```c
void vibration_onchange(int *val);
```

Applies the vibration option.

Behavior:

- Sets bit 0x10 of the player's control flags when the value is nonzero, else clears it.

Parameters:

- `val`: New option value.

### vibmode_onchange

```c
void vibmode_onchange(int *val);
```

Applies the vibration mode option.

Behavior:

- Encodes 0 through 3 as none, 0x40, 0x20 or 0x60 in the player's control flags. Other values store none.

Parameters:

- `val`: New option value, 0 through 3.

### prefs_vars

```c
void prefs_vars(void);
```

Loads the preference variables from the current player.

Behavior:

- Sets the auto aim, weapon change, vibration and vibration mode variables.

### prefs_pageGfx

```c
void prefs_pageGfx(void);
```

Keeps the preferences current while the page draws.

Behavior:

- Calls prefs_vars.

### prefs_pageTick

```c
void prefs_pageTick(MenuPage *page);
```

Handles input on the preferences page.

Behavior:

- Reloads the variables, disables the vibration mode item while vibration is off, sizes the sliders for split screen and ticks the menu.

Parameters:

- `page`: Page being ticked.

### confirmendgame_pageTick

```c
void confirmendgame_pageTick(MenuPage *page);
```

Handles the end game confirmation page.

Behavior:

- On button 0x40, item 1 closes this player's menu and item 2 closes every menu, marks the level failed and completes it. Without it, ticks the menu.

Parameters:

- `page`: Page being ticked.

### endgame_pageTick

```c
void endgame_pageTick(MenuPage *page);
```

Handles the end game page.

Behavior:

- Titles the item for a normal or map maker game. Button 0x40 returns a map maker test by ending the level, else opens the confirmation page.

Parameters:

- `page`: Page being ticked.

### drawStats

```c
void drawStats(void);
```

Draws the current player's match statistics.

Behavior:

- Calls statsCalc, then lists three counts that depend on game type 2 or not, the accuracy and the share held in stat 18.

### drawAwards

```c
void drawAwards(void);
```

Draws the current player's awards and most used weapon.

Behavior:

- Centers each award text and the weapon of stat 43, or a none line when that is 0.

### drawRetryQuit

```c
void drawRetryQuit(int y);
```

Draws the quit and restart prompts.

Behavior:

- Prints the two lines centered in the menu colors.

Parameters:

- `y`: Top of the first line in pixels.

### tickRetryQuit

```c
void tickRetryQuit(void);
```

Restarts or quits a finished level on player 1's input.

Behavior:

- While gamestate is 4, button 0x40 of pad 0 restarts and 0x10 quits.

### challenge_pageGfx

```c
void challenge_pageGfx(void);
```

Draws the challenge page of the pause menu.

Behavior:

- In play shows the title and description. Afterwards shows the result, the new or current score or the failure message, the best score and the retry prompts.

### challengePageTick

```c
static void challengePageTick(void);
```

Handles input on the challenge page.

Behavior:

- Calls tickRetryQuit.

### mainsetup_pageTick

```c
static void mainsetup_pageTick(MenuPage *page);
```

Handles input on the main setup page.

Behavior:

- Ticks the setup menu and scrolls it.

Parameters:

- `page`: Page being ticked.

### drawPause

```c
void drawPause(void);
```

Draws the paused notice in the middle of the screen.

Behavior:

- Prints it in a font sized for the number of local players.

### pause_pageGfx

```c
void pause_pageGfx(void);
```

Draws the pause page.

Behavior:

- Calls drawPause.

### pause_pageTick

```c
void pause_pageTick(void);
```

Takes no input on the pause page.

Behavior:

- Does nothing.

### drawStoryCompleted

```c
void drawStoryCompleted(void);
```

Draws the story result of a completed level.

Behavior:

- Shows the time taken, marked as a new best for this player or followed by the saved best for the difficulty, solo or co-op.

### StoryGetBriefing

```c
const char *StoryGetBriefing(void);
```

Gets the mission briefing of the current story level.

Behavior:

- Selects by level number. No side effects.

Returns: The briefing text, or null for a level with none.

### drawStoryNotCompleted

```c
void drawStoryNotCompleted(void);
```

Pointer hazard: The level MUST have a briefing while in play, or null text is drawn.

Draws the story page while a level is unfinished or lost.

Behavior:

- A living player in play sees the briefing and the time so far. Otherwise shows game over, with retry prompts for player 1 after a failure and a waiting line for others.

### story_pageGfx

```c
void story_pageGfx(void);
```

Draws the story page.

Behavior:

- Calls drawStoryCompleted for a living player of a completed level, else drawStoryNotCompleted.

### storyPageTick

```c
static void storyPageTick(void);
```

Fails a story level when its players are dead and handles the retry input.

Behavior:

- Sets the failed flag and completes the level once the first two players, or the only one, are dead. After that, player 1 restarts with button 0x40 or quits with 0x10.

### drawEscortCompleted

```c
void drawEscortCompleted(void);
```

Draws the result of an escort level.

Behavior:

- Shows the win or loss line, a line when the escort died, and the retry prompts for player 1.

### drawEscortNotCompleted

```c
void drawEscortNotCompleted(void);
```

Draws nothing for an unfinished escort level.

Behavior:

- Does nothing.

### drawLastStand

```c
void drawLastStand(void);
```

Draws the Last Stand page.

Behavior:

- In play shows the objective. Afterwards shows game over, the player's kills and the retry prompts for player 1.

Note: Leaves its own font selected.

### scores_pageGfx

```c
void scores_pageGfx(void);
```

Draws the scores page for the game type.

Behavior:

- Game type 4 draws the escort page, 6 the Last Stand page and any other the rankings of the current tab.

### scores_pageTick

```c
static void scores_pageTick(void);
```

Handles input on the scores page.

Behavior:

- In escort and Last Stand, player 1 gets tickRetryQuit.

### main_pageGfx

```c
void main_pageGfx(MenuPage *page);
```

Draws the whole in game menu of the current player.

Behavior:

- Dims the screen when paused or finished, then draws either the waiting prompt or the title bar, the statistics, awards or ranking tabs and the current item.

Parameters:

- `page`: Menu page being drawn.

### mainPageTick

```c
static void mainPageTick(MenuPage *page);
```

Runs the in game menu of the current player each frame.

Behavior:

- Applies queued pages and tab changes, ticks the tab bar and the current page, and closes the menu on its exit buttons.

Parameters:

- `page`: Menu page being ticked.

### ingamemenuPreload

```c
void ingamemenuPreload(void);
```

Loads the images the in game menu needs.

Behavior:

- Calls guiPreload.

### ingamemenuRestart

```c
void ingamemenuRestart(void);
```

Resets the in game menu for a new level.

Behavior:

- Restarts the GUI, sets the item colors and fonts, clears all four menu states and the pausing player.

### ingamemenuReset

```c
void ingamemenuReset(void);
```

Resets the in game menu and flags its first setup item.

Behavior:

- Sets bits 0x240 of that item and calls ingamemenuRestart.

### ingamemenuRoot

```c
void ingamemenuRoot(int player);
```

Chooses the tabs of a player's menu and the one it opens on.

Behavior:

- Hides tabs by game type, challenge and level state, marks a finished player and whether the menu may be closed, and picks the starting tab.

Parameters:

- `player`: Player index, 0 through 3.

### setRootPages

```c
void setRootPages(int player);
```

Restores the root page of each tab of a player's menu.

Behavior:

- Sets the page of every tab, drops queued pages and zeroes the depth.

Parameters:

- `player`: Player index, 0 through 3.

### ingamemenuStart

```c
void ingamemenuStart(int player);
```

Opens the in game menu for a player.

Behavior:

- Marks it open, builds its tabs and pages and pushes the main page on the player's front end.

Parameters:

- `player`: Player index, 0 through 3.

### ingamemenuPause

```c
void ingamemenuPause(int player);
```

Pauses the game and opens the menu for every player.

Behavior:

- Plays sound 222, records the pausing player, puts the others in the waiting state and stops the game clock.

Parameters:

- `player`: Index of the player who paused.

### ingamemenuClear

```c
void ingamemenuClear(int player);
```

Closes a player's in game menu.

Behavior:

- Empties the player's page stack and clears the open and waiting bits.

Parameters:

- `player`: Player index, 0 through 3.

### ingamemenuExit

```c
void ingamemenuExit(int player);
```

Handles a player leaving the in game menu.

Behavior:

- While paused or on a finished screen, toggles the player's waiting state, and otherwise closes the menu. Clears the player's pad.

Parameters:

- `player`: Player index, 0 through 3.

### ingamemenuCheckUnpause

```c
void ingamemenuCheckUnpause(void);
```

Resumes play or leaves the level once every player is waiting.

Behavior:

- Ends a pause and restarts the clock, or quits a finished level when gamestate is 4.

### ingamemenuEnd

```c
void ingamemenuEnd(void);
```

Holds the place of in game menu shutdown.

Behavior:

- Does nothing.

---

## Related

- Uses: [include/ingame](../../include/ingame.md), [ingame_layout](../../include/ingame_layout.md)
- Used By: none
- Related Blobs: none
