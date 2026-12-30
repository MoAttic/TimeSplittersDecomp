<!-- cakeunbake:generated, do not edit by hand -->

[Prev](fp_bit.md) | [Up](../Home.md) | [Next](front_mpg_layout.md)

# front_layout

Source: `include/front_layout.h`

## Data

### struct GVDisp

```c
struct GVDisp
```

One entry of a table that gives display text for particular values of a game variable.

Behavior:

- Static tables such as disp_onoff are searched by gvGetStringValue and gvDispIndex.

Invariants:

- A table ends with an entry whose disp_val is 0.

### struct FrontGameVar

```c
struct FrontGameVar
```

An adjustable setting with range, display rule and change callback, shown as a menu value or slider.

Behavior:

- Variables are defined by the menu modules. gvSetValue applies the range rule and calls onchange; gvGetStringValue formats the value.

### struct Box

```c
struct Box
```

One rectangle on a front end page: a selectable and drawable menu element.

Behavior:

- Page tick functions rebuild the boxes each frame in the player's box pool; frontFocusTick hit-tests them and frontGfx calls gfx.

### struct PageDef

```c
struct PageDef
```

The static description of a front end page: its callbacks and initially focused box.

Behavior:

- frontPageSet queues a definition; frontTick installs it in a page slot and runs tick, and frontGfx runs the draw callbacks.

### struct Page

```c
struct Page
```

Pointer hazard: Boxes of all pages share the player's pool of 128 and nothing checks the total.

An open page in a player's page stack.

Behavior:

- Each player owns four slots of the pages array. frontTick rebuilds numboxes and boxes each frame.

### struct FrontDef

```c
struct FrontDef
```

The complete front end state of one player: page stack, box pool, input flags and pointer.

Behavior:

- Four instances in frontdefs, cleared and linked to storage by frontReset. frontSet makes one current through the front pointer.

### struct MenuHeader

```c
struct MenuHeader
```

Header of a static menu: item count and screen origin. The items follow it directly in memory.

Behavior:

- stdMenumake and menutick read it as the head of a MenusMenu, whose first origin word packs x and y. Page ticks of the front end and of the pause menus change the origin or the count.

## Functions

None.

---

## Related

- Uses: none
- Used By: [front_mpg_layout](front_mpg_layout.md), [game_layout](game_layout.md), [include/ingame](ingame.md), [ingame_layout](ingame_layout.md), [mcseq_layout](mcseq_layout.md), [mm_main_layout](mm_main_layout.md), [mm_menus_layout](mm_menus_layout.md), [soundtool_layout](soundtool_layout.md), [textbox_layout](textbox_layout.md), [front](../src/front/front.md), [front_mpg](../src/front/front_mpg.md)
- Related Blobs: none
