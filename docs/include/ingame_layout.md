<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ingame.md) | [Up](../Home.md) | [Next](joy_layout.md)

# ingame_layout

Source: `include/ingame_layout.h`

## Data

### struct IgmItem

```c
struct IgmItem
```

Definition of one in game menu page as stored under a tab: its callbacks and the item focused on entry.

Behavior:

- Instances are static data (pause_page, setup_page and others) referenced by IgmParms items and pending and by the link items of control menus. mainPageTick calls tick and main_pageGfx calls the two draw callbacks; nothing allocates or frees them. The layout is that of a front end PageDef.

### struct GameVar

```c
struct GameVar
```

Editable option value of an in game menu, with its range, value labels, change callback and slider placement.

Behavior:

- Static instances in data plus the gv_controls array, which the custom controls page clears and rebuilds. The menu code changes value through gvSetValue. The display table is borrowed static data.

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

A challenge definition, from which the in game challenge page reads its title and description.

Behavior:

- Returned by challengeGetSetup and owned by the challenge tables; read only.

## Functions

None.

---

## Related

- Uses: [chr_layout](chr_layout.md), [credits_layout](credits_layout.md), [front_layout](front_layout.md), [game_layout](game_layout.md), [gui_layout](gui_layout.md), [hud_layout](hud_layout.md), [player_layout](player_layout.md), [prop_layout](prop_layout.md), [signon_layout](signon_layout.md)
- Used By: [include/ingame](ingame.md), [src/menu/ingame](../src/menu/ingame.md)
- Related Blobs: none
