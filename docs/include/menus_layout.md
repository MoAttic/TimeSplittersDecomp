<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_layout.md) | [Up](../Home.md) | [Next](misc_layout.md)

# menus_layout

Source: `include/menus_layout.h`

## Data

### struct MenusMenuItem

```c
struct MenusMenuItem
```

Pointer hazard: stdMenutick does not check the item found for a dir id; every nonzero id in dir MUST name an item of the same menu.

One entry of a standard front end menu: caption, position, behaviour flags, attached data and focus neighbours.

Behavior:

- Items form the arrays inside MenusMenu and MenuList tables, which the code never allocates. stdMenuitemmake turns an item into a MenusBox that points back to it; menus.c changes only the selected flag.

### struct MenuList

```c
struct MenuList
```

Pointer hazard: stdMenutick stores numitems minus the visible row count into an unsigned byte at the last item; a list SHOULD have at least as many items as visible rows.

Scrolling sub-list of a menu: a fixed header followed by its items.

Behavior:

- Referenced by a menu item with flag 2 and expanded into boxes by stdMenulistmake. The table is not allocated by the code; scrolling and selection state are written back into its header.

### struct MenusMenu

```c
struct MenusMenu
```

Top level table of a standard menu: item count, origin and items.

Behavior:

- Input of stdMenumake, stdMenutick and the item search functions. The tables are not allocated by the code, and no C source in src/ calls stdMenumake or stdMenutick.

### struct MenusMenuFont

```c
struct MenusMenuFont
```

The start of a textFont record, down to the line height that menu layout needs.

Behavior:

- The type of the global curfont in menus.c, which the text module points at one of its textFont entries; menu layout advances rows by h.

### struct MenusWindow

```c
struct MenusWindow
```

The global screen window as menu code names it: the Window record with xshift and yshift for xwide and ywide.

Behavior:

- The type menus.h gives the global window, which window.c defines and fills. Menu code only reads it.

### struct MenusBox

```c
struct MenusBox
```

Laid out rectangle of one front end element with its focus id and draw callback.

Behavior:

- makebox clears and fills a box in storage supplied by the caller (the front end's box pool, rebuilt as pages tick). The front end uses the same records through its own Box type. Pointers inside are not owned.

### struct MenusPage

```c
struct MenusPage
```

One open page on a player's front end stack as the standard menu code sees it.

Behavior:

- A view of the front end's Page record, owned by the front end; stdMenutick moves curbox and menuitemHighlight reads it.

### struct MenusFrontDef

```c
struct MenusFrontDef
```

Per player front end state as the standard menu code sees it: player index and input flags.

Behavior:

- The type of the global front in menus.c, which frontSet points at one of four front end records. menus.c reads it and clears the direction bits after using them.

### struct menusMenuChoice

```c
struct menusMenuChoice
```

One value to caption pair of a menu variable's choice table.

Behavior:

- Elements of MenuVariable::choices; a zero label ends the table. drawMenuitem reads it to size the value column.

Note: Outside US 1.1, drawMenuitem measures the current value's text for every entry instead of each label.

### struct MenuVariable

```c
struct MenuVariable
```

An adjustable integer setting shown by a menu item, with its range, captions, change hook and drawing offsets.

Behavior:

- Referenced by items with flag 4. drawMenuitem reads it and stdMenutick changes it through gvSetValue, which clamps or wraps and calls onchange. The front end uses the same records as FrontGameVar; the code does not allocate them.

## Functions

None.

---

## Related

- Uses: none
- Used By: [menus](../src/front/menus.md)
- Related Blobs: none
