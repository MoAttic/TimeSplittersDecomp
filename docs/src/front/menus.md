<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mcseq.md) | [Up](../../Home.md) | [Next](textbox.md)

# menus

Source: `src/front/menus.c`

## Data

### struct MenuChoice

```c
struct MenuChoice
```

No docblock yet.

### struct MenuVariable

```c
struct MenuVariable
```

No docblock yet.

## Functions

### makebox

```c
void makebox(MenusBox *b, short x, short y, short w, short h, unsigned short id, unsigned char flags, void (*gfx)(void *));
```

Initializes a front end box.

Parameters:

- `b`: MenusBox to fill.
- `x`: Left edge.
- `y`: Top edge.
- `w`: Width.
- `h`: Height.
- `id`: MenusBox id.
- `flags`: MenusBox flags.
- `gfx`: Draw function of the box.

### stdDrawmenuitemtext

```c
void stdDrawmenuitemtext(MenusBox *b);
```

Draws the text of a menu item with the font and color of its state.

Parameters:

- `b`: MenusBox of the item.

### drawSlider

```c
void drawSlider(int x, int y, int value, int max, int enabled);
```

Draws a slider bar for a value.

Parameters:

- `x`: Left edge in pixels.
- `y`: Top edge in pixels.
- `value`: Current value.
- `max`: Largest value.
- `enabled`: Non zero when the slider can be changed.

### drawMenuitem

```c
void drawMenuitem(void *arg);
```

MenusBox draw function of a menu item, which draws its text and variable value.

Parameters:

- `arg`: MenusBox of the item.

### stdMenugetmargins

```c
void stdMenugetmargins(MenusMenuItem *it, int n, short x, short *margins);
```

Finds the left and right extent of a run of menu items.

Parameters:

- `it`: First item.
- `n`: Number of items.
- `x`: Left origin.
- `margins`: Receives the smallest and largest edge.

### stdMenuitemmake

```c
void stdMenuitemmake(MenusBox *b, short *p, MenusMenuItem *it);
```

Creates the box of one menu item and advances the layout cursor.

Parameters:

- `b`: MenusBox to fill.
- `p`: Layout cursor, advanced past the item.
- `it`: Item to place.

### stdMenulistmake

```c
int stdMenulistmake(MenusBox *start, MenuList *menu);
```

Creates the boxes of a menu list.

Parameters:

- `start`: First box to use.
- `menu`: List to lay out.

Returns: Number of boxes used.

### stdMenumake

```c
int stdMenumake(MenusBox *b, MenusMenu *m);
```

Creates the boxes of a whole menu.

Parameters:

- `b`: First box to use.
- `m`: MenusMenu to lay out.

Returns: Number of boxes used.

### menuitem

```c
MenusMenuItem *menuitem(MenusMenu *m, unsigned short id);
```

Finds a menu item by id, searching inside lists too.

Parameters:

- `m`: MenusMenu to search.
- `id`: Item id.

Returns: The item, or null when none matches.

### menuitemGetSelect

```c
MenusMenuItem *menuitemGetSelect(MenusMenu *m);
```

Finds the item of a menu that is marked as selected.

Parameters:

- `m`: MenusMenu to search.

Returns: The selected item, or null.

### menuitemSelect

```c
void menuitemSelect(MenusMenu *m, unsigned short id);
```

Marks one item as selected and clears the mark on others.

Parameters:

- `m`: MenusMenu to change.
- `id`: Id of the item to select.

### menuitemHighlight

```c
void menuitemHighlight(MenusPage *p);
```

Records the item under the focus of a page as the highlighted one.

Parameters:

- `p`: MenusPage to read.

### isinlist

```c
MenuList *isinlist(MenusMenu *m, unsigned short id);
```

Finds the list of a menu that holds an item.

Parameters:

- `m`: MenusMenu to search.
- `id`: Item id.

Returns: The list, or null when the item is not in a list.

### stdMenutick

```c
void stdMenutick(MenusPage *p, MenusMenu *m);
```

Standard tick of a menu page, which moves the focus and edits the focused item.

Parameters:

- `p`: MenusPage being ticked.
- `m`: MenusMenu of the page.

---

## Related

- Uses: [menus_layout](../../include/menus_layout.md), [include/text](../../include/text.md)
- Used By: none
- Related Blobs: none
