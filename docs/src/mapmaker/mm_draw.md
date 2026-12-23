<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_dialogs.md) | [Up](../../Home.md) | [Next](mm_main.md)

# mm_draw

Source: `src/mapmaker/mm_draw.c`

## Data

### struct MmWindow

```c
struct MmWindow
```

No docblock yet.

### struct TilePad

```c
struct TilePad
```

No docblock yet.

### struct PadBlock

```c
struct PadBlock
```

No docblock yet.

### struct LightType

```c
struct LightType
```

No docblock yet.

## Functions

### mmDrawRect

```c
void mmDrawRect(int x1, int y1, int x2, int y2, int col);
```

Fills a rectangle given in map coordinates by converting it to window coordinates.

Parameters:

- `x1`: Left edge in map units.
- `y1`: Top edge in map units.
- `x2`: Right edge in map units.
- `y2`: Bottom edge in map units.
- `col`: Fill colour.

### mmDrawLine

```c
void mmDrawLine(int x1, int y1, int x2, int y2, int col);
```

Draws a line given in map coordinates by converting it to window coordinates.

Parameters:

- `x1`: Start X in map units.
- `y1`: Start Y in map units.
- `x2`: End X in map units.
- `y2`: End Y in map units.
- `col`: Line colour.

Note: The window X origin is pinned to register $11 to keep the original code.

### mmFindBoundaries

```c
void mmFindBoundaries(void);
```

Computes the bounding box of every placed object, counting the full size of tiles. Also sets the minimum view size to 128.

### fdiv_inline

```c
static __inline__ int fdiv_inline(int a, int b);
```

Inline 16.16 fixed point divide that saturates to the int limits when the result would overflow.

Parameters:

- `a`: Dividend.
- `b`: Divisor.

Returns: Quotient in 16.16 fixed point.

### mmCenterMap

```c
void mmCenterMap(void);
```

Centres the view on the map bounds at the standard zoom and recomputes the map to window scale factors.

### mmInitView

```c
void mmInitView(void);
```

Takes the window rectangle, then sets the view to the standard zoom centred on the origin and recomputes the scale factors.

### mmPanWindow

```c
void mmPanWindow(int dx, int dy);
```

Moves the view by a map space offset.

Parameters:

- `dx`: X offset in map units.
- `dy`: Y offset in map units.

### mmDrawItems

```c
void mmDrawItems(FbObj *o);
```

Draws a marker for each pad item of a tile on the 2D view. Only pads on the edited level are shown, and the pad position is rotated by the tile rotation.

Parameters:

- `o`: Tile object whose items are drawn.

Note: The code pins several values to fixed registers to match the original.

### mmFindPlug

```c
TileDoor *mmFindPlug(FbObj *o, TileDoor *src, int x, int z, int level);
```

Looks in a tile for a door that meets a given door. The doors must run the same way, sit on the same cell and level, and have the same width. In drag mode the tile position follows the cursor.

Parameters:

- `o`: Tile object to search.
- `src`: Door to match.
- `x`: Cell X to match.
- `z`: Cell Z to match.
- `level`: Level to match.

Returns: The matching door, or null.

### mmDrawTile

```c
void mmDrawTile(int x, int z, FbTile *t, int col, FbObj *o);
```

Draws one tile on the 2D view. It fills the cells, outlines the walls of the edited level, draws unmatched doors, and in item or light mode adds the pad markers or the light box.

Parameters:

- `x`: Map X of the tile origin.
- `z`: Map Z of the tile origin.
- `t`: Tile shape to draw, already rotated.
- `col`: Colour scheme, 0 to 6.
- `o`: Owning object.

### mmDrawGrid

```c
void mmDrawGrid(void);
```

Draws the grid lines at 0x200000 intervals and shades the area beyond the allowed map limit. The line brightness fades as more cells fit in view.

### mmDrawRooms

```c
void mmDrawRooms(void);
```

Draws tiles on the other level dimmed, then the edited level with highlight and flag colours. The edit flag 0x800000 is set while the edited level is drawn.

### mmDrawUsedObject

```c
void mmDrawUsedObject(void);
```

Draws the held object chain under the cursor, snapped to the grid. The colour shows whether the placement is allowed.

### mmDrawPad

```c
void mmDrawPad(int x, int y);
```

Draws the four button prompts of the pad and their text. The bottom prompt also shows the light colour and phase when light editing is on.

Parameters:

- `x`: Centre X of the pad.
- `y`: Base Y of the pad.

### mmDrawLasso

```c
void mmDrawLasso(void);
```

Draws the selection rectangle between the lasso start and the cursor.

### mmDraw2DView

```c
void mmDraw2DView(void);
```

Draws the grid, the tiles, and then the lasso or the held object when no menu page is open. The blend mode numbers differ between the US 1.1 build and the others.

### mmDrawLevelBox

```c
void mmDrawLevelBox(void);
```

Draws the seven level indicator boxes with the edited, other and warning levels highlighted.

### mmDrawPopup

```c
void mmDrawPopup(char *label, int x1, int y1, int x2, int y2, int col, char *value, int icon);
```

Draws a framed popup with a label and an optional value and icon at the right.

Parameters:

- `label`: Text at the left.
- `x1`: Left edge.
- `y1`: Top edge.
- `x2`: Right edge.
- `y2`: Bottom edge.
- `col`: Fill colour.
- `value`: Right side text, may be null.
- `icon`: Image index drawn after the value.

Note: An empty asm statement pins the value X to keep the original code.

### mmDrawMemFree

```c
void mmDrawMemFree(int x, int y);
```

Draws the map memory bar and its label. The bar turns to the warning colours and flashes when the map is over budget.

Parameters:

- `x`: Left edge of the bar.
- `y`: Top edge of the bar.

### mapmakerGfx

```c
void mapmakerGfx(void);
```

Main map maker draw. It renders the 2D view, and when no menu is open adds the level box, the light info popup, the tile zoom box, the mode text, the memory bar and the pad. Returns early while a message or menu flag is set. The zoom box rows differ in the EU build.

### FMul

```c
int FMul(int a, int b);
```

16.16 fixed point multiply using the MIPS multiply with the hi and lo registers.

Parameters:

- `a`: First factor.
- `b`: Second factor.

Returns: The product shifted right by 16.

### FDiv

```c
int FDiv(int a, int b);
```

16.16 fixed point divide that saturates to the int limits on overflow.

Parameters:

- `a`: Dividend.
- `b`: Divisor.

Returns: Quotient in 16.16 fixed point.

---

## Related

- Uses: [mm_draw_layout](../../include/mm_draw_layout.md)
- Used By: none
- Related Blobs: none
