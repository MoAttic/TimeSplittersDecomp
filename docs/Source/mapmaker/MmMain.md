<!-- cakeunbake:generated, do not edit by hand -->

[Prev](MmDraw) | [Up](Home) | [Next](MmMenus)

# MmMain

Source: `src/mapmaker/mm_main.c`

## Data

### struct TileDoor

```c
struct TileDoor
```

No docblock yet.

### struct MmTileDef

```c
struct MmTileDef
```

No docblock yet.

### struct MmObj

```c
struct MmObj
```

No docblock yet.

### struct MmTileLight

```c
struct MmTileLight
```

No docblock yet.

### struct MmMainFront

```c
struct MmMainFront
```

No docblock yet.

### struct MmLassoFront

```c
struct MmLassoFront
```

No docblock yet.

### struct MmMargins

```c
struct MmMargins
```

No docblock yet.

### struct MmItemN

```c
struct MmItemN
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

### struct MapChunk

```c
struct MapChunk
```

No docblock yet.

### struct MapHeader

```c
struct MapHeader
```

No docblock yet.

### struct MapTile

```c
struct MapTile
```

No docblock yet.

### struct MapItem

```c
struct MapItem
```

No docblock yet.

## Functions

### mmCheckObject

```c
MmObj *mmCheckObject(int x, int z);
```

No docblock yet.

### mmCellBits

```c
int mmCellBits(int x, int z);
```

No docblock yet.

### mmObjectUnderCursor

```c
MmObj *mmObjectUnderCursor(void);
```

No docblock yet.

### mmCheckPlacement

```c
int mmCheckPlacement(void);
```

No docblock yet.

### mmFindLassoed

```c
void mmFindLassoed(void);
```

No docblock yet.

### mmClearLassoed

```c
void mmClearLassoed(void);
```

No docblock yet.

### mmCenterFlyingObj

```c
void mmCenterFlyingObj(void);
```

No docblock yet.

### mmDeleteAllMarked

```c
void mmDeleteAllMarked(void);
```

No docblock yet.

### mmDoCopy

```c
void mmDoCopy(int cut);
```

No docblock yet.

### mmDoPaste

```c
int mmDoPaste(void);
```

No docblock yet.

### mmSetTileLight

```c
void mmSetTileLight(MmTileLight *t, u8 r, u8 g, int light);
```

No docblock yet.

### mmSetLightFromRGB

```c
void mmSetLightFromRGB(u32 col);
```

No docblock yet.

### mmClearMap

```c
void mmClearMap(void);
```

No docblock yet.

### mmClampView

```c
void mmClampView(void);
```

No docblock yet.

### mmMapViewHelp

```c
void mmMapViewHelp(void);
```

No docblock yet.

### mmClampMouse

```c
void mmClampMouse(int *rect);
```

No docblock yet.

### mmUpdateMapCost

```c
void mmUpdateMapCost(void);
```

No docblock yet.

### confirmPasteTileNoItems

```c
int confirmPasteTileNoItems(void);
```

No docblock yet.

### mapmakerTick

```c
void mapmakerTick(void);
```

No docblock yet.

### mmWriteChunk

```c
int mmWriteChunk(u8 *base, int off, int a, int b);
```

No docblock yet.

### mmMakeSeals

```c
int mmMakeSeals(MmObj *o);
```

No docblock yet.

### mmCheckGameModes

```c
int mmCheckGameModes(int flags);
```

No docblock yet.

### mmCalcFileSize

```c
int mmCalcFileSize(void);
```

No docblock yet.

### mmSaveMapFile

```c
int mmSaveMapFile(void *buf, int flag);
```

No docblock yet.

### mmLoadMapFile

```c
int mmLoadMapFile(void *buf, int flag);
```

No docblock yet.

### mmBackupMap

```c
int mmBackupMap(void);
```

No docblock yet.

### mmUndoMap

```c
void mmUndoMap(void);
```

No docblock yet.

### mapmakerMake

```c
void mapmakerMake(void);
```

No docblock yet.

### mapmakerPreload

```c
void mapmakerPreload(void);
```

No docblock yet.

### mapmakerReset

```c
void mapmakerReset(void);
```

No docblock yet.

### mapmakerEnd

```c
void mapmakerEnd(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
