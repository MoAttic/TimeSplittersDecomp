<!-- cakeunbake:generated, do not edit by hand -->

[Prev](MmDialogs) | [Up](Home) | [Next](MmMain)

# MmDraw

Source: `src/mapmaker/mm_draw.c`

## Data

### struct MmWindow

```c
struct MmWindow
```

No docblock yet.

### struct MmDrawFront

```c
struct MmDrawFront
```

No docblock yet.

### struct TileDoor

```c
struct TileDoor
```

No docblock yet.

### struct FbTile

```c
struct FbTile
```

No docblock yet.

### struct Item

```c
struct Item
```

No docblock yet.

### struct FbObj

```c
struct FbObj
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

No docblock yet.

### mmDrawLine

```c
void mmDrawLine(int x1, int y1, int x2, int y2, int col);
```

No docblock yet.

### mmFindBoundaries

```c
void mmFindBoundaries(void);
```

No docblock yet.

### fdiv_inline

```c
static __inline__ int fdiv_inline(int a, int b);
```

No docblock yet.

### mmCenterMap

```c
void mmCenterMap(void);
```

No docblock yet.

### mmInitView

```c
void mmInitView(void);
```

No docblock yet.

### mmPanWindow

```c
void mmPanWindow(int dx, int dy);
```

No docblock yet.

### mmDrawItems

```c
void mmDrawItems(FbObj *o);
```

No docblock yet.

### mmFindPlug

```c
TileDoor *mmFindPlug(FbObj *o, TileDoor *src, int x, int z, int level);
```

No docblock yet.

### mmDrawTile

```c
void mmDrawTile(int x, int z, FbTile *t, int col, FbObj *o);
```

No docblock yet.

### mmDrawGrid

```c
void mmDrawGrid(void);
```

No docblock yet.

### mmDrawRooms

```c
void mmDrawRooms(void);
```

No docblock yet.

### mmDrawUsedObject

```c
void mmDrawUsedObject(void);
```

No docblock yet.

### mmDrawPad

```c
void mmDrawPad(int x, int y);
```

No docblock yet.

### mmDrawLasso

```c
void mmDrawLasso(void);
```

No docblock yet.

### mmDraw2DView

```c
void mmDraw2DView(void);
```

No docblock yet.

### mmDrawLevelBox

```c
void mmDrawLevelBox(void);
```

No docblock yet.

### mmDrawPopup

```c
void mmDrawPopup(char *label, int x1, int y1, int x2, int y2, int col, char *value, int icon);
```

No docblock yet.

### mmDrawMemFree

```c
void mmDrawMemFree(int x, int y);
```

No docblock yet.

### mapmakerGfx

```c
void mapmakerGfx(void);
```

No docblock yet.

### FMul

```c
int FMul(int a, int b);
```

No docblock yet.

### FDiv

```c
int FDiv(int a, int b);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
