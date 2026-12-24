<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ingame.md) | [Up](../Home.md) | [Next](joy_layout.md)

# ingame_layout

Source: `include/ingame_layout.h`

## Data

### struct MenuPage

```c
struct MenuPage
```

Partial view of a front end page as the in game menu sees it, exposing only the focused item id.

Behavior:

- The pages belong to the front end; the in game code receives them in page tick and draw callbacks and never allocates them. Some ticks also reach the box array and box count behind this view through an int pointer.

### struct IgmItem

```c
struct IgmItem
```

Definition of one in game menu page as stored under a tab: its tick callback and the item focused on entry.

Behavior:

- Instances are static data (pause_page, setup_page and others) referenced by IgmParms items and pending and by the link items of control menus. mainPageTick calls them; nothing allocates or frees them.

Note: ingamemenuReset also addresses mainsetupmenu_items through this type, where the halfword at padA is the menu item flags and not page data.

### struct IgmPlayer

```c
struct IgmPlayer
```

View of a player record as used by the in game menus: control profile, live button bindings and death state.

Behavior:

- Overlays the 1820 byte entries of the players array, usually through currentplayer. The record and the profile it points to are owned elsewhere.

Invariants:

- The size is 1820 bytes, so indexing the players array through this type is valid.

### struct IngameGameParms

```c
struct IngameGameParms
```

View of the global match setup (curgameparms) with the challenge number, game type and result flags the in game menu uses.

Behavior:

- Overlays the statically allocated curgameparms filled during game setup. The menu reads it and sets result bits in flags when the match is ended.

### struct GameVar

```c
struct GameVar
```

Editable option value of an in game menu, with its range, value labels, change callback and slider placement.

Behavior:

- Static instances in data plus the gv_controls array, which the custom controls page clears and rebuilds. The menu code changes value through gvSetValue. The display table is borrowed static data.

### struct IgmWindow

```c
struct IgmWindow
```

View of the active screen window used to lay out in game menu text in pixels.

Behavior:

- Overlays the single static window that windowSet and windowRestart maintain. The menu code only reads it.

### struct IgmFront

```c
struct IgmFront
```

View of a player's front end state as the in game menu uses it: navigation input bits, repeat amount and page stack depth.

Behavior:

- Overlays a FrontDef of the front end, reached through the front pointer or frontGet. ingamemenuStart and ingamemenuClear reset fields in it; the storage is static and owned by the front end.

### struct IgmFont

```c
struct IgmFont
```

View of the current font exposing the line height used to space menu text.

Behavior:

- Reached through curfont, which the text module points at one of its static fonts. Read only in the menu code.

### struct ControlItem

```c
struct ControlItem
```

Pointer hazard: var is a GameVar pointer or a page pointer depending on flags; callers MUST check flags and the item kind before using it.

One item of an in game control menu: its label, focus id, behaviour flags, linked variable or page and the neighbours for navigation.

Behavior:

- Entries of static menu data such as controlsmenu_items. customcontrols_makemenu (inline setupControlItems on US 1.1) fills flags and var of the custom control entries each time it runs. Nothing is freed.

Invariants:

- An id of 0x8000 marks the back item, which also terminates the walk over controlsmenu_items.

### struct ControlList

```c
struct ControlList
```

Scrolling list block inside an in game menu: item count, visible row count, per player scroll position and the items.

Behavior:

- Static menu data, located by isinlist. ingameMenutick updates the scroll position; the custom controls page adjusts the visible row count and layout halfwords through the raw controls_list array.

### struct RankChr

```c
struct RankChr
```

View of a character record holding the name, colour, team and per opponent score counts shown in the rankings table.

Behavior:

- Overlays the 4624 byte entries of the chrinfo array, and is reached from a player's prop. The records are owned by the character system; the rankings code only reads them.

Invariants:

- The size is 4624 bytes and drawRankingsTable uses it as the chrinfo stride.

### struct RankProp

```c
struct RankProp
```

View of a player's prop used only to reach its character record for the rankings table.

Behavior:

- Obtained from the current player record; the prop and record are owned elsewhere.

### struct SetupMenu

```c
struct SetupMenu
```

Header of a standard menu (item count and layout origin) used for the in game setup and preferences menus.

Behavior:

- Static data (setup_menu, prefs_menu) with the menu items following at byte 16, consumed by ingameMenutick and stdMenumake. The page ticks rewrite the x origin each frame.

### struct IgmChallenge

```c
struct IgmChallenge
```

View of a challenge definition exposing its title and description texts for the in game challenge page.

Behavior:

- Returned by challengeGetSetup and owned by the challenge tables; read only.

### struct IgmStats

```c
struct IgmStats
```

View of a player's saved statistics used to show the best result of the current challenge.

Behavior:

- Returned by statsGetPlayer and owned by the statistics module; the menu only reads it.

### struct DscLevel

```c
struct DscLevel
```

Best completion times of one story level as laid out inside the save data.

Behavior:

- Elements of DscStats levels; the game end code writes the times and the story completed screen reads them.

Invariants:

- The stride is 36 bytes.

### struct DscStats

```c
struct DscStats
```

View of the save statistics exposing the story level best times.

Behavior:

- Returned by statsGet and owned by the statistics module; read only here.

### struct EscortState

```c
struct EscortState
```

View of the escorted character's prop exposing the value that reaches zero when the escort dies.

Behavior:

- The prop is owned by the prop system; the menu reads it when drawing a failed escort result.

### struct EscortInfo

```c
struct EscortInfo
```

Pointer hazard: drawEscortCompleted dereferences state without a null check when the objective was not completed.

View of the global escort pointer table, whose first entry is the escorted prop.

Behavior:

- Overlays the static escort array that the enemy code clears as five words. The pointed prop is not owned.

### struct DlsChr

```c
struct DlsChr
```

View of a character record exposing the kill count shown as the last stand score.

Behavior:

- Reached from the current player's prop; owned by the character system and read only here.

### struct DlsProp

```c
struct DlsProp
```

View of a player's prop used by the last stand screen to reach the character record.

Behavior:

- Borrowed from the current player record.

### struct DlsPlayer

```c
struct DlsPlayer
```

View of the current player record used by the last stand screen to reach the player's prop.

Behavior:

- Overlays the record behind currentplayer; nothing is owned.

## Functions

None.

---

## Related

- Uses: none
- Used By: [include/ingame](ingame.md), [src/menu/ingame](../src/menu/ingame.md)
- Related Blobs: none
