<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_dialogs.md) | [Up](../../Home.md) | [Next](mm_main.md)

# mm_draw

Source: `src/mapmaker/mm_draw.c`

## Data

None.

## Functions

### mmDrawRect

```c
void mmDrawRect(int x1, int y1, int x2, int y2, int col);
```

Fills an area given in map coordinates so callers need not convert to the screen themselves.

Behavior:

- Converts both corners through the view origin, scale and window offset and queues a float rectangle in the display list.

Parameters:

- `x1`: left edge in map units (fixed point, 0x200000 per cell)
- `y1`: top edge in map units
- `x2`: right edge in map units
- `y2`: bottom edge in map units
- `col`: packed RGBA fill colour

### mmDrawLine

```c
void mmDrawLine(int x1, int y1, int x2, int y2, int col);
```

Draws a line between two map positions.

Behavior:

- Converts both ends to whole screen pixels through the view origin, scale and window offset and queues the line in the display list.

Parameters:

- `x1`: start X in map units
- `y1`: start Y in map units
- `x2`: end X in map units
- `y2`: end Y in map units
- `col`: packed line colour

Note: The window X origin is pinned to register $11 to keep the original code.

### mmFindBoundaries

```c
void mmFindBoundaries(void);
```

Measures the area the placed objects cover so the view can be framed on them.

Behavior:

- Sets min_x, max_x, min_y, max_y from every object in mapobjects, including the size of tiles, then max_w and max_h to the spans and min_w and min_h to 128.

Note: With an empty map the minima stay at INT_MAX, the maxima at INT_MIN and the spans are meaningless.

### fdivInline

```c
static __inline__ int fdivInline(int a, int b);
```

Divides two fixed point values without letting the quotient overflow.

Behavior:

- Pure; returns the saturated limit, signed by the operands, when the magnitude of a divided by 16384 reaches that of b.

Parameters:

- `a`: dividend, 16.16 fixed point
- `b`: divisor, 16.16 fixed point; 0 saturates

Returns: quotient in 16.16 fixed point, or the int limit

### mmCenterMap

```c
void mmCenterMap(void);
```

Frames the view on the middle of the map at the standard zoom.

Behavior:

- Refreshes the map bounds, sets a view 0x2000000 wide with a height taken from the window shape, centres it on the bounds and recomputes both conversion scales.

### mmInitView

```c
void mmInitView(void);
```

Gives the map view its window and a default position on the map origin.

Behavior:

- Copies the window rectangle into w_x, w_y, w_w and w_h, refreshes the map bounds, sets a view 0x2000000 wide centred on the origin and recomputes both conversion scales.

### mmPanWindow

```c
void mmPanWindow(int dx, int dy);
```

Scrolls the map view.

Behavior:

- Adds the offset to m_x and m_y and updates m_x2 and m_y2. It does not limit the result.

Parameters:

- `dx`: X offset in map units
- `dy`: Y offset in map units

### mmDrawItems

```c
void mmDrawItems(FbObj *o);
```

Pointer hazard: An item whose pad slot is not in the tile pad block reads past that block.

Marks on the 2D view where the items of a tile sit, so they can be seen while editing.

Behavior:

- Draws image 14 in the item colour at each item's pad, rotated with the tile. Pads outside the height band of the edit level are skipped.

Parameters:

- `o`: tile object whose items are drawn, MUST NOT be null

Note: The code pins several values to fixed registers to match the original.

### mmFindPlug

```c
TileDoor *mmFindPlug(FbObj *o, TileDoor *src, int x, int z, int level);
```

Finds the door of a tile that joins onto a given door, which tells whether a doorway is connected.

Behavior:

- Matches doors on the same axis (direction parity), cell, level and width. While editflags bit 16 is set, o is treated as held and placed at the cursor. Writes nothing.

Parameters:

- `o`: tile object to search, MUST NOT be null
- `src`: door to match
- `x`: map cell X of the door
- `z`: map cell Z of the door
- `level`: absolute level of the door

Returns: the matching door in the tile of o, or null

### mmDrawTile

```c
void mmDrawTile(int x, int z, FbTile *t, int col, FbObj *o);
```

Draws one tile on the 2D view in the colours that show its editing state.

Behavior:

- Fills the occupied cells, outlines the outer walls of the edit level and marks unconnected doors. With no menu page open it also draws item markers in item mode, or the light swatch in light mode.

Parameters:

- `x`: map X of the tile origin
- `z`: map Z of the tile origin
- `t`: tile shape to draw, already rotated
- `col`: colour scheme: 0 normal, 1 highlighted, 2 placement allowed, 3 placement refused, 4 lassoed, 5 lassoed and highlighted, 6 other level
- `o`: object the tile belongs to, supplying its level, items and light

Note: Door checks call mmCellBits, which updates mmcellobject and editflags.

### mmDrawGrid

```c
void mmDrawGrid(void);
```

Draws the cell grid behind the tiles and dims the ground outside the buildable area.

Behavior:

- Draws a line every cell (0x200000) across the view, fainter as more cells are visible, and shades everything beyond 0x2800000 from the origin on each axis.

### mmDrawRooms

```c
void mmDrawRooms(void);
```

Draws the placed tiles so the edit level stands out above the reference level.

Behavior:

- Draws on screen tiles that reach otherlevel dimmed, then those that reach editlevel with highlight and lasso colours. editflags bit 0x800000 is set for the second pass and cleared after it.

### mmDrawUsedObject

```c
void mmDrawUsedObject(void);
```

Previews the held objects under the cursor before they are placed.

Behavior:

- Draws every held tile snapped to the grid, coloured by whether placement is allowed and the map is within budget. Changes no object.

### mmDrawPad

```c
void mmDrawPad(int x, int y);
```

Shows what each of the four face buttons does in the current context.

Behavior:

- Draws the four button icons and any non null button_text prompt. While editflags bit 0x100000 is set the bottom prompt also shows the light colour swatch and, for light type 2 and up, its phase icon.

Parameters:

- `x`: screen X of the pad centre
- `y`: screen Y of the pad centre

### mmDrawLasso

```c
void mmDrawLasso(void);
```

Outlines the area being lasso selected.

Behavior:

- Draws a flashing rectangle from lasso_x, lasso_y to the map position under the cursor.

### mmDraw2DView

```c
void mmDraw2DView(void);
```

Renders the top down map with whatever is being dragged over it.

Behavior:

- Draws the grid and tiles, then, with no menu page open, the lasso while editflags bit 0x40 is set or else the held objects. Changes the display list blend mode.

Note: The blend mode numbers differ between the US 1.1 build and the others.

### mmDrawLevelBox

```c
void mmDrawLevelBox(void);
```

Shows which of the seven levels is being edited.

Behavior:

- Draws a stack of boxes for levels -3 to 3 with the edit and other levels highlighted, the overlap warning level flashing while editflags bit 0x400 is set, and an image above and below.

### mmDrawPopup

```c
void mmDrawPopup(char *label, int x1, int y1, int x2, int y2, int col, char *value, int icon);
```

Shows a framed one line panel about the highlighted object.

Behavior:

- Draws the frame and the label; when value is given it also right aligns the value and draws the icon after it.

Parameters:

- `label`: text at the left
- `x1`: left edge in screen pixels
- `y1`: top edge
- `x2`: right edge
- `y2`: bottom edge
- `col`: frame fill colour
- `value`: right side text, may be null
- `icon`: image index, used only when value is given

Note: An empty asm statement pins the value X to keep the original code.

### mmDrawMemFree

```c
void mmDrawMemFree(int x, int y);
```

Shows how much of the map budget is left.

Behavior:

- Draws a bar for mapcost against the 5000 limit and its label. Over budget the bar changes colour and flashes; the label turns the warning colour when placed plus held cost exceeds 5000.

Parameters:

- `x`: left edge of the bar in screen pixels
- `y`: top edge of the bar

### mapmakerGfx

```c
void mapmakerGfx(void);
```

Draws the whole map editor screen for one frame.

Behavior:

- Draws the 2D view and, with no menu page open, the level box, highlight popup and zoomed tile, mode title, budget bar and button pad. Stops after the 2D view while editflags has 0x4000 or 0x8 set.

Note: The zoomed tile box sits at different rows in the EU build.

### floatMul

```c
int floatMul(int a, int b);
```

Multiplies two 16.16 fixed point values through the 64 bit product.

Behavior:

- Pure apart from using the hi and lo registers.

Parameters:

- `a`: first factor
- `b`: second factor

Returns: the product shifted right by 16, cut to 32 bits

Note: Despite the name no floating point is involved.

### floatDiv

```c
int floatDiv(int a, int b);
```

Divides two 16.16 fixed point values without letting the quotient overflow.

Behavior:

- Pure; saturates, signed by the operands, when the magnitude of a divided by 16384 reaches that of b.

Parameters:

- `a`: dividend
- `b`: divisor; 0 saturates

Returns: quotient in 16.16 fixed point, or the int limit

Note: Despite the name no floating point is involved.

---

## Related

- Uses: [mm_draw_layout](../../include/mm_draw_layout.md), [include/mm_menus](../../include/mm_menus.md)
- Used By: none
- Related Blobs: none
