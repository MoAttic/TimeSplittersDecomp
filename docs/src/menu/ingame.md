<!-- cakeunbake:generated, do not edit by hand -->

[Prev](debugmenu.md) | [Up](../../Home.md) | [Next](menu.md)

# ingame

Source: `src/menu/ingame.c`

## Data

### struct IgmControlConfig

```c
struct IgmControlConfig
```

No docblock yet.

### struct PageDef

```c
struct PageDef
```

No docblock yet.

### struct RankEntry

```c
struct RankEntry
```

No docblock yet.

### struct ControlBox

```c
struct ControlBox
```

No docblock yet.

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

---

## Related

- Uses: [include/ingame](../../include/ingame.md), [ingame_layout](../../include/ingame_layout.md)
- Used By: none
- Related Blobs: none
