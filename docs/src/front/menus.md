<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mcseq.md) | [Up](../../Home.md) | [Next](textbox.md)

# menus

Source: `src/front/menus.c`

## Data

None.

## Functions

### makebox

```c
void makebox(MenusBox *b, short x, short y, short w, short h, unsigned short id, unsigned char flags, void (*gfx)(void *));
```

Describes one clickable, drawable widget in a single call.

Behavior:

- Zeroes the box and then stores the geometry, id, flags and draw function. `item` and `text` stay zero.

Parameters:

- `b`: Box to fill.
- `x`: Left edge relative to the window.
- `y`: Top edge relative to the window.
- `w`: Width in pixels.
- `h`: Height in pixels.
- `id`: Id used for focus and lookup.
- `flags`: Box flags. Flag 1 hides the box from the pointer.
- `gfx`: Draw function called with the box, or null.

### stdDrawmenuitemtext

```c
void stdDrawmenuitemtext(MenusBox *b);
```

Draws the label of a menu row so that its state is visible at a glance.

Behavior:

- Prints the text outlined at the box position, colored for selected (flag 0x80), disabled (flag 0x40), highlighted (pulsing with `flashalpha`) or normal. The back item, id 0x8000, gets a controller glyph in front. Items with flag 0x100 use the big font.

Parameters:

- `b`: Box of the item. Its `text` MUST be a string.

Note: A normal font item leaves `menuitem_normalfont` selected. Only a big font item restores the earlier font.

### drawSlider

```c
void drawSlider(int x, int y, int value, int max, int enabled);
```

Shows a numeric setting as a partly filled bar.

Behavior:

- Draws a dark backing, a bright bar up to the value and a darker rest, and dims the whole bar when disabled. The bar is 40 percent of the window width and 3 percent of its height.

Parameters:

- `x`: Left edge in screen pixels.
- `y`: Top edge in screen pixels.
- `value`: Value above the minimum.
- `max`: Span of the setting. It MUST NOT be 0.
- `enabled`: Non zero when the slider can be changed.

### drawMenuitem

```c
void drawMenuitem(void *arg);
```

Renders one menu row: its label and, for settings, the current value or slider.

Behavior:

- Skips items with flag 0x200. A value item, flag 4, draws a slider with flag 8, otherwise the value text right aligned with left and right arrows unless disabled. The arrows pulse when highlighted and brighten while that direction is held.

Parameters:

- `arg`: The `MenusBox` of the item.

Note: The slider does not add the window origin, unlike the text.
Note: Outside US 1.1 the arrow spacing measures the current value once per choice instead of each choice label, so the left arrow can move as the value changes.

### stdMenugetmargins

```c
void stdMenugetmargins(MenusMenuItem *it, int n, short x, short *margins);
```

Finds how far a group of menu rows reaches sideways, for sizing its frame.

Behavior:

- Measures each label, or 100 pixels without one, at least 300 for value items, at its horizontal offset from `x`. It uses the current font and changes only `margins`.

Parameters:

- `it`: First item of the run.
- `n`: Number of items.
- `x`: Left origin of the menu.
- `margins`: Receives the smallest left edge and the largest right edge.

### stdMenuitemmake

```c
void stdMenuitemmake(MenusBox *b, short *p, MenusMenuItem *it);
```

Turns a menu item into the box that will draw it at the given place.

Behavior:

- Measures the label, widens value items to 300 pixels, shifts the back item left by 32 and centers items with flag 0x10. It then fills the box with `drawMenuitem` as its draw function, the item and the translated label.

Parameters:

- `b`: Box to fill.
- `p`: Position as x and y. It is not changed.
- `it`: Item to place. It MUST outlive the box.

### stdMenulistmake

```c
int stdMenulistmake(MenusBox *start, MenuList *menu);
```

Lays out the visible rows of a scrolling list.

Behavior:

- Makes a box for each row from the current player's first visible row, up to the row count of the list, spaced by the current font height.

Invariants:

- The boxes MUST have room for the visible rows.

Parameters:

- `start`: First box to fill.
- `menu`: List to lay out.

Returns: Number of boxes used.

### stdMenumake

```c
int stdMenumake(MenusBox *b, MenusMenu *m);
```

Pointer hazard: The number of boxes is not checked against the room behind `b`.

Lays out every row of a menu for this frame.

Behavior:

- Creates a box for each plain item and for the visible rows of each list. Items with flag 0x20 sit below the previous one, others at their own offset from the menu origin, and sliders take an extra line. The font is restored.

Parameters:

- `b`: First box to fill.
- `m`: Menu to lay out. Its first plain item MUST NOT use flag 0x20.

Returns: Number of boxes used.

### menuitem

```c
MenusMenuItem *menuitem(MenusMenu *m, unsigned short id);
```

Resolves a focus id to its menu item, looking inside lists as well.

Behavior:

- Searches in menu order. A list entry itself never matches, only its rows.

Parameters:

- `m`: Menu to search.
- `id`: Item id.

Returns: The first matching item, or null.

### menuitemGetSelect

```c
MenusMenuItem *menuitemGetSelect(MenusMenu *m);
```

Finds which item currently carries the chosen mark.

Behavior:

- Searches the items and list rows for flag 0x80. It has no side effects.

Parameters:

- `m`: Menu to search.

Returns: The first marked item, or null.

### menuitemSelect

```c
void menuitemSelect(MenusMenu *m, unsigned short id);
```

Makes one item the only chosen one of a menu.

Behavior:

- Clears flag 0x80 on every marked item and then sets it on the item with `id`, if there is one.

Parameters:

- `m`: Menu to change.
- `id`: Id of the item to mark.

### menuitemHighlight

```c
void menuitemHighlight(MenusPage *p);
```

Remembers which row has the focus so it can be drawn pulsing.

Behavior:

- Stores the item of the focused box in `highlightitem` for the current player, or 0 when nothing is focused.

Parameters:

- `p`: Page whose `curbox` is read.

### isinlist

```c
MenuList *isinlist(MenusMenu *m, unsigned short id);
```

Tells whether a focused row belongs to a scrolling list, and to which one.

Behavior:

- Searches only the rows of list entries. It has no side effects.

Parameters:

- `m`: Menu to search.
- `id`: Item id.

Returns: The containing list, or null when the id is a plain item or unknown.

### stdMenutick

```c
void stdMenutick(MenusPage *p, MenusMenu *m);
```

Pointer hazard: A list whose row count exceeds its item count stores a negative first row, which wraps in its byte field.

Gives a menu page its standard controls: moving focus, changing settings, choosing and going back.

Behavior:

- Follows the item links on direction pulses and scrolls lists to keep the focus visible. Left and right change a value item through `gvSetValue`. Cross on the `menujoy` pad marks a selectable list row or opens the page of a link item, and Triangle follows the back item 0x8000.

Parameters:

- `p`: Page being ticked. Nothing happens while its `curbox` is 0.
- `m`: Menu shown on the page.

Note: Cross never activates the back item itself.

---

## Related

- Uses: [menus_layout](../../include/menus_layout.md), [include/text](../../include/text.md)
- Used By: none
- Related Blobs: none
