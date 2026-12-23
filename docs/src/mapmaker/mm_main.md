<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_draw.md) | [Up](../../Home.md) | [Next](mm_menus.md)

# mm_main

Source: `src/mapmaker/mm_main.c`

## Data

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

Finds the tile on the edit level that has a solid cell at a map position.

Parameters:

- `x`: Map x in fixed point.
- `z`: Map z in fixed point.

Returns: Tile object found, or null.

### mmCellBits

```c
int mmCellBits(int x, int z);
```

Reads the cell bits at a map position, from the placed tiles first. If none is found and a tile is held, the held tile is checked at the cursor.

Parameters:

- `x`: Map x in fixed point.
- `z`: Map z in fixed point.

Returns: Cell bits, or 0 if the cell is empty.

Note: Quirk: sets the held tile flag in the edit flags and stores the tile found in a global. Cells are 2 to the 21st units wide.

### mmObjectUnderCursor

```c
MmObj *mmObjectUnderCursor(void);
```

Finds the map object under the cursor. Looks for the same kind as the held object, otherwise tries the object kinds in order.

Returns: Object under the cursor, or null.

### mmCheckPlacement

```c
int mmCheckPlacement(void);
```

Checks whether the held tiles fit at the cursor. Fails outside the map bounds or on overlap with a placed cell, and then raises the overlap warning for that level.

Returns: 1 if placement is valid, otherwise 0.

### mmFindLassoed

```c
void mmFindLassoed(void);
```

Marks the tiles inside the lasso rectangle between the lasso start and the cursor. Does nothing while the box is smaller than a cell.

### mmClearLassoed

```c
void mmClearLassoed(void);
```

Clears the lasso mark of every object and resets the lasso count.

### mmCenterFlyingObj

```c
void mmCenterFlyingObj(void);
```

Recentres the held tiles around their bounding box, snapped to the cell grid. Does nothing unless the held object is a tile.

### mmDeleteAllMarked

```c
void mmDeleteAllMarked(void);
```

Saves an undo copy and frees every object that has a mark.

### mmDoCopy

```c
void mmDoCopy(int cut);
```

Copies the object under the cursor or the lassoed objects into the held list. Stores positions relative to the cursor.

Parameters:

- `cut`: Nonzero to move the items out and delete the source.

### mmDoPaste

```c
int mmDoPaste(void);
```

Places the held objects at the cursor on the edit level and then frees the held list.

Returns: 1 on success, 0 if a placement failed.

### mmSetTileLight

```c
void mmSetTileLight(MmTileLight *t, u8 r, u8 g, int light);
```

Sets the light fields of a tile.

Parameters:

- `t`: Tile light record.
- `r`: Red value.
- `g`: Green value.
- `light`: Packed light colour.

### mmSetLightFromRGB

```c
void mmSetLightFromRGB(u32 col);
```

Converts a packed colour into the hue, saturation and volume used by the colour picker.

Parameters:

- `col`: Packed RGBA colour.

Note: Quirk: the low bit of each channel is dropped before conversion.

### mmClearMap

```c
void mmClearMap(void);
```

Clears all objects, the map name and description and the highlight.

### mmClampView

```c
void mmClampView(void);
```

Pans the view back so its centre stays inside the map bounds.

### mmMapViewHelp

```c
void mmMapViewHelp(void);
```

Chooses the button help texts and cursor shape for the map view from the edit mode, the lasso and the object under the cursor.

Note: Quirk: the help strings are asm symbols in the early US build and language table entries in the later builds.

### mmClampMouse

```c
void mmClampMouse(int *rect);
```

Clamps the dialog mouse position into a rectangle.

Parameters:

- `rect`: Four values, min y, max y, min x and max x in fixed point.

### mmUpdateMapCost

```c
void mmUpdateMapCost(void);
```

Recomputes the cost of the map and of the held objects and raises the over limit flag above 5000.

### confirmPasteTileNoItems

```c
int confirmPasteTileNoItems(void);
```

Waits for the answer to the prompt about pasting a tile without its items. Confirm strips the items and pastes. Cancel drops the held tiles.

Returns: 1 when pasted, 2 when cancelled, 0 while waiting.

### mapmakerTick

```c
void mapmakerTick(void);
```

Runs one frame of the mapmaker. Reads the pad, drives the view, lasso, tile placement, item editing, copy and paste, undo, saving, the dialogs and the help text.

### mmWriteChunk

```c
int mmWriteChunk(u8 *base, int off, int a, int b);
```

Writes a two word chunk header into a file buffer.

Parameters:

- `base`: Start of the buffer.
- `off`: Byte offset to write at.
- `a`: First word, the chunk tag.
- `b`: Second word, the chunk size.

Returns: Offset after the header.

### mmMakeSeals

```c
int mmMakeSeals(MmObj *o);
```

Builds the mask of tile doors that need a seal. A door is sealed when no tile with a matching plug sits on the other side.

Parameters:

- `o`: Tile object.

Returns: Bit mask with one bit per door.

Note: Quirk: register pins fix the allocation, and it leaves the edit level changed.

### mmCheckGameModes

```c
int mmCheckGameModes(int flags);
```

Works out which game modes the map supports from its starts and special items. Shows a message for any mode named in flags that is missing.

Parameters:

- `flags`: Bits for the modes to warn about.

Returns: Bit mask of the supported modes.

### mmCalcFileSize

```c
int mmCalcFileSize(void);
```

Computes the size in bytes of the saved map file.

Returns: Size of the header, tiles and items.

### mmSaveMapFile

```c
int mmSaveMapFile(void *buf, int flag);
```

Writes the map into a buffer as header, tile and end chunks. Item positions are rotated by the tile direction.

Parameters:

- `buf`: Output buffer.
- `flag`: Nonzero for an undo backup, which keeps the held objects and the unsaved flag.

Returns: Number of bytes written, or 0 for an empty map.

### mmLoadMapFile

```c
int mmLoadMapFile(void *buf, int flag);
```

Clears the map and loads one from a buffer. Rebuilds tiles with their light and items, and picks the lowest level to edit.

Parameters:

- `buf`: Map file image.
- `flag`: Nonzero for an undo restore, which keeps the edit level.

Returns: 1 on success, 0 if the header is not valid.

### mmBackupMap

```c
int mmBackupMap(void);
```

Saves the map into the undo buffer.

Returns: 0 if the map does not fit, otherwise 1.

### mmUndoMap

```c
void mmUndoMap(void);
```

Restores the map from the undo buffer.

### mapmakerMake

```c
void mapmakerMake(void);
```

Allocates and clears the undo buffer and sets up the dialogs.

### mapmakerPreload

```c
void mapmakerPreload(void);
```

Queues the files the mapmaker needs.

### mapmakerReset

```c
void mapmakerReset(void);
```

Starts the mapmaker. Sets up the menu colours and loads the tiles, then restores a map from the undo buffer if one is there.

### mapmakerEnd

```c
void mapmakerEnd(void);
```

Ends the mapmaker. Does nothing.

---

## Related

- Uses: [mm_main_layout](../../include/mm_main_layout.md)
- Used By: none
- Related Blobs: none
