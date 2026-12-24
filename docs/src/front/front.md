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

Produces the text a menu shows for the current value of a setting.

Behavior:

- Looks the value up in the display table of the variable and returns the matching label, translated when it is a text id below 1246 (not on US 1.1). Without a match it formats the number with the suffix, if any. Fixed point variables, flag 2, print as 16.16 decimals.

Parameters:

- `gv`: Setting to describe. Its display table, if present, ends with a zero label.

Returns: A label or formatted string. A formatted string comes from `vafmt`, so callers MUST use or copy it before formatting again.

### gvSetValue

```c
void gvSetValue(FrontGameVar *gv, int val);
```

Changes a setting while keeping it inside its allowed range.

Behavior:

- Clamps to `min` or `max` when flag 1 is set and otherwise jumps to the opposite end. It stores the value and then calls `onchange`, if set, with the previous value, even when nothing changed.

Parameters:

- `gv`: Setting to change.
- `val`: Requested value, in the units of the variable.

### gvDispIndex

```c
int gvDispIndex(GVDisp *d, int val);
```

Locates a value in a display table, for code that needs its position in the list.

Behavior:

- Scans the table in order until the zero label. It has no side effects.

Parameters:

- `d`: Display table that ends with a zero label.
- `val`: Value to look for.

Returns: Index of the first matching entry, or -1 when none matches.

### frontGetPageSize

```c
void frontGetPageSize(Page *p, int *rect);
```

Measures the area that the widgets of a page cover, so a frame can be drawn around them.

Behavior:

- Takes the union of the rectangles of all boxes on the page. It changes only `rect`.

Parameters:

- `p`: Page to measure.
- `rect`: Receives left, top, right and bottom, four ints. A page without boxes gives 2000, 2000, -1, -1.

### frontGetBox

```c
Box *frontGetBox(Page *p, unsigned short id);
```

Looks up the widget of a page that carries a given id.

Behavior:

- Scans the boxes of the page in order. It has no side effects.

Parameters:

- `p`: Page to search.
- `id`: Box id.

Returns: The first matching box, or null when the page has none. The pointer is valid only until the next `frontTick` rebuilds the boxes.

### frontControlsTick

```c
void frontControlsTick(int player);
```

Converts one player's d-pad and left stick into held directions and auto repeating menu presses.

Behavior:

- Updates `front->flags`: bits 0x40 to 0x200 mark up, down, left and right held, and bits 0x4 to 0x20 pulse on the first frame and then every 13 frames. It also grows `front->repeat_timer` downward for left and up and upward for right and down, for faster slider steps. The stick is ignored while flag 2 gives it to the pointer.

Invariants:

- `front` MUST be the front end of `player`.

Parameters:

- `player`: Player index, 0 to 3.

Note: The repeat counter is zeroed whenever left and right are released and the stick is near the center.

### frontMouseTick

```c
void frontMouseTick(void);
```

Lets the first player's left stick drive an on screen pointer.

Behavior:

- Acts only when flag 2 of `front` is set. It moves `mouse_x` and `mouse_y`, in 16.16 pixels, by the stick times a speed that starts at 4 and ramps to 8 while held. Vertical movement is half as fast.

Note: The pointer position is not clamped to the screen.

### frontFocusTick

```c
void frontFocusTick(Page *p);
```

Moves menu focus to whatever the pointer is over.

Behavior:

- Sets `curbox` to the id of the first box that contains the pointer and lacks flag 1, or to 0xffff when there is none.

Parameters:

- `p`: Page whose boxes are tested.

### frontRestart

```c
void frontRestart(void);
```

Closes every open front end page for all four players.

Behavior:

- Zeroes the page count and pending page request of each entry in `frontdefs`.

### frontReset

```c
void frontReset(void);
```

Builds the four per player front end states from scratch.

Behavior:

- Clears `frontdefs`, gives each player 4 page slots and 128 boxes of the shared pools, selects player 0 and then calls `frontRestart`.

### frontSet

```c
void frontSet(int idx);
```

Chooses which player's front end the menu code works on.

Behavior:

- Points `front` at the state of that player.

Parameters:

- `idx`: Player index, 0 to 3. It is not range checked.

### frontGet

```c
FrontDef *frontGet(int idx);
```

Gives access to a player's front end without making it current.

Behavior:

- Returns the address of the entry. It has no side effects.

Parameters:

- `idx`: Player index, 0 to 3. It is not range checked.

Returns: Front end state of that player.

### frontTick

```c
void frontTick(void);
```

Pointer hazard: Pages of one player share 128 boxes and nothing checks for overflow.

Runs one frame of the current player's menus: page changes, input and widget layout.

Behavior:

- Applies a pending `frontPageSet`, moves the pointer for player 0, reads controls and calls the tick of each open page from the top down, which rebuilds its boxes. After each tick it clears the player's input, so only the top page reacts. With flag 1 set it then focuses the box under the pointer.

Invariants:

- `frontSet` MUST have selected the player.

### frontGfx

```c
void frontGfx(void);
```

Draws the current player's open menus from the bottom page to the top.

Behavior:

- For each page it calls the `init` hook, which draws beneath, then every box draw function, then the `draw` hook. Last it calls `onDraw` with the focused box of the top page, or null when the pointer is off or no page is open.

### frontEnd

```c
void frontEnd(void);
```

Leaves no menu page open when the front end level is torn down.

Behavior:

- Zeroes the page count and pending page request of all four players.

### frontPageSet

```c
void frontPageSet(int idx, PageDef *page);
```

Asks the current player's menus to show a different page.

Behavior:

- Records the request in `front`. The next `frontTick` installs the page in that slot with focus on its first box. A later request before then replaces this one.

Parameters:

- `idx`: Page slot, 0 to 3. A new page is added only when it equals the open page count, otherwise the slot is replaced.
- `page`: Page definition, which MUST stay valid while the page is open. Null drops a pending request.

Note: Replacing a lower slot does not close the pages above it.

---

## Related

- Uses: [front_layout](../../include/front_layout.md)
- Used By: none
- Related Blobs: none
