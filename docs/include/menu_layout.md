<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mcseq_layout.md) | [Up](../Home.md) | [Next](menus_layout.md)

# menu_layout

Source: `include/menu_layout.h`

## Data

### struct MenuMenuItem

```c
struct MenuMenuItem
```

Pointer hazard: xref or yref MUST be set when the alignment mode uses the end of the reference range, since the reference size is otherwise uninitialised.

One row of an in-game or debug menu: its label, screen placement and action.

Behavior:

- The items are static data stored directly after their Menu header. menuStart lays each one out once, replacing the relative offsets with positions; menuTick runs the action of the focused item.

### struct Menu

```c
struct Menu
```

Pointer hazard: menuStart does not check the stack depth, so at most ten menus MAY be open at once.

Header of a menu page; its items follow it directly in memory.

Behavior:

- Static data passed to menuStart, which pushes a pointer on a ten-entry stack without copying. The focus is kept in the menu between openings.

### struct MenuPlayer

```c
struct MenuPlayer
```

View of the current player with the controller number and aiming crosshair.

Behavior:

- Reached through currentplayer by the menu code; read only there.

### struct MenuWindow

```c
struct MenuWindow
```

View of the screen window record used to place menus.

Behavior:

- The window module owns the single global; the menu code only reads it.

Note: The member names do not follow the window module: y is its right edge, yoff its top edge, xoff its half width and w2 its half height.

## Functions

None.

---

## Related

- Uses: none
- Used By: [menu](../src/menu/menu.md)
- Related Blobs: none
