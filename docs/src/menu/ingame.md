<!-- cakeunbake:generated, do not edit by hand -->

[Prev](debugmenu.md) | [Up](../../Home.md) | [Next](menu.md)

# ingame

Source: `src/menu/ingame.c`

## Data

### struct IgmParms

```c
struct IgmParms
```

No docblock yet.

### struct SavedControls

```c
struct SavedControls
```

No docblock yet.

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

Tick of the top level pause menu, which reads the player's input and moves between tabs.

Parameters:

- `page`: Menu page being ticked.

### topmenuGfx

```c
void topmenuGfx(MenuPage *page);
```

Draws the tab bar and title of the top level pause menu for the current player.

Parameters:

- `page`: Menu page being drawn.

### inPage

```c
void inPage(int player, IgmItem *item);
```

Opens a submenu page for a player and plays the forward sound.

Parameters:

- `player`: Player index.
- `item`: Page to show under the current tab.

### outPage

```c
void outPage(int player, IgmItem *item);
```

Returns a player to an earlier menu page and plays the back sound.

Parameters:

- `player`: Player index.
- `item`: Page to show under the current tab.

### ingame_menutick

```c
void ingame_menutick(MenuPage *page, void *menu);
```

Tick of an in game menu page, which handles up, down and select on its list of control items.

Parameters:

- `page`: Menu page being ticked.
- `menu`: Menu that owns the page.

### drawRankingsTable

```c
void drawRankingsTable(int cur);
```

Draws the match rankings table of all characters sorted by score.

Parameters:

- `cur`: Index of the sort column or tab being shown.

### controlOnChange

```c
void controlOnChange(GameVar *var);
```

Applies the effect of a changed controller option variable.

Parameters:

- `var`: Option variable that changed.

### setupControlItems

```c
static inline void setupControlItems(void);
```

Builds the items of the controls menu page.

---

## Related

- Uses: [ingame_layout](../../include/ingame_layout.md)
- Used By: none
- Related Blobs: none
