<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../file/preload.md) | [Up](../../Home.md) | [Next](front_mpg.md)

# front

Source: `src/front/front.c`

## Data

None.

## Functions

### gvGetStringValue

```c
char *gvGetStringValue(FrontGameVar *gv);
```

Gets the display text of a game variable for its current value.

Parameters:

- `gv`: Game variable to describe.

Returns: Display text, or the number formatted as text when no display table applies.

### gvSetValue

```c
void gvSetValue(FrontGameVar *gv, int val);
```

Sets a game variable and clamps or wraps it into its range.

Parameters:

- `gv`: Game variable to change.
- `val`: New value.

Note: Out of range values clamp when flag 1 is set and wrap around otherwise.

### gvDispIndex

```c
int gvDispIndex(GVDisp *d, int val);
```

Finds the index of a value in a display table.

Parameters:

- `d`: Display table, ended by an entry with no text.
- `val`: Value to look up.

Returns: Index of the entry, or the table length when none matches.

### frontGetPageSize

```c
void frontGetPageSize(Page *p, int *rect);
```

Computes the bounding rectangle of the boxes of a page.

Parameters:

- `p`: Page to measure.
- `rect`: Receives left, top, right and bottom.

### frontGetBox

```c
Box *frontGetBox(Page *p, unsigned short id);
```

Finds a box of a page by id.

Parameters:

- `p`: Page to search.
- `id`: Box id.

Returns: The box, or null when the page has none with that id.

### frontControlsTick

```c
void frontControlsTick(int player);
```

Reads one player's controller and turns it into frontFront end movement and button events.

Parameters:

- `player`: Player index.

### frontMouseTick

```c
void frontMouseTick(void);
```

Moves the frontFront end pointer from the stick with a speed that builds up while held.

### frontFocusTick

```c
void frontFocusTick(Page *p);
```

Focuses the box of a page under the pointer.

Parameters:

- `p`: Page to test.

### frontRestart

```c
void frontRestart(void);
```

Clears the page stacks of all four frontFront end players.

### frontReset

```c
void frontReset(void);
```

Clears the frontFront end state and links each player to its page storage.

### frontSet

```c
void frontSet(int idx);
```

Selects the frontFront end of a player as the current one.

Parameters:

- `idx`: Player index.

### frontGet

```c
FrontDef *frontGet(int idx);
```

Gets the frontFront end of a player.

Parameters:

- `idx`: Player index.

Returns: Front end state of that player.

### frontTick

```c
void frontTick(void);
```

Per frame update of the current frontFront end, handling page changes, input and box ticks.

### frontGfx

```c
void frontGfx(void);
```

Draws the pages and boxes of the current frontFront end.

### frontEnd

```c
void frontEnd(void);
```

Clears the page stacks of all four frontFront end players at the end of the level.

### frontPageSet

```c
void frontPageSet(int idx, PageDef *page);
```

Requests a page change for the current frontFront end.

Parameters:

- `idx`: Index of the page slot.
- `page`: Definition of the page to show.

---

## Related

- Uses: [front_layout](../../include/front_layout.md)
- Used By: none
- Related Blobs: none
