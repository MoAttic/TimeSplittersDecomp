<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_draw.md) | [Up](../../Home.md) | [Next](mm_menus.md)

# mm_main

Source: `src/mapmaker/mm_main.c`

## Data

None.

## Functions

### mmCheckObject

```c
MmObj *mmCheckObject(int x, int z);
```

Finds which tile of the edit level occupies a map position.

Behavior:

- Returns the first tile in mapobjects that reaches editlevel and has a set cell at the position; occupancy is read from the lowest level of the rotated tile. Writes nothing.

Parameters:

- `x`: map X in fixed point, 0x200000 per cell
- `z`: map Z in fixed point

Returns: the tile object, or null

### mmCellBits

```c
int mmCellBits(int x, int z);
```

Reads the wall bits of whatever occupies a map position, counting the held tiles while the view is drawn.

Behavior:

- Stores the object found, or null, in mmcellobject. A placed tile clears editflags bit 0x10; a held tile, searched only while bit 0x800000 is set, sets it.

Parameters:

- `x`: map X in fixed point, 0x200000 per cell
- `z`: map Z in fixed point

Returns: cell bits of the edit level, or 0 if nothing is there

### mmObjectUnderCursor

```c
MmObj *mmObjectUnderCursor(void);
```

Finds what the cursor is pointing at.

Behavior:

- Searches mapobjects for the held object's kind, or for kinds 1 and 2 when nothing is held. Only tiles have an extent, so only tiles on the edit level with a set cell can match. Writes nothing.

Returns: the object under the cursor, or null

### mmCheckPlacement

```c
int mmCheckPlacement(void);
```

Decides whether the held tiles may be dropped at the cursor.

Behavior:

- Fails if a held tile leaves the area within 0x2800000 of the origin or covers an occupied cell. An overlap also sets warnlevel and editflags bit 0x400. editlevel is restored before returning.

Returns: 1 if every held tile fits, otherwise 0

### mmFindLassoed

```c
void mmFindLassoed(void);
```

Selects the tiles that the lasso rectangle touches.

Behavior:

- Once the box reaches 0x40000 units on either axis, sets editflags bit 0x20, rewrites flags bit 0 of every object for tiles on the edit level with an occupied cell in the box, and sets lassocount.

### mmClearLassoed

```c
void mmClearLassoed(void);
```

Drops the lasso selection.

Behavior:

- Clears flags bit 0 on every placed object and zeroes lassocount.

### mmCenterFlyingObj

```c
void mmCenterFlyingObj(void);
```

Re-anchors the held tiles so they hang centred on the cursor.

Behavior:

- Subtracts the middle of their bounding box, rounded down to a whole cell, from every held position. Does nothing unless the head of usedobj is a tile.

### mmDeleteAllMarked

```c
void mmDeleteAllMarked(void);
```

Removes the whole selection from the map in one undoable step.

Behavior:

- Saves an undo copy, frees every placed object whose flags are not 0 and zeroes lassocount.

### mmDoCopy

```c
void mmDoCopy(int cut);
```

Original bug: Cutting a selection saves a second undo copy after its items were moved out, so undo restores those tiles without items.

Pointer hazard: Running out of objects while copying a selection writes through a null pointer.

Picks up the object under the cursor, or the whole selection if that object is lassoed, for pasting elsewhere.

Behavior:

- Saves an undo copy, replaces the held chain with copies positioned relative to the cursor and edit level, and on cut moves the items into the copies and frees the sources. Does nothing with nothing under the cursor.

Parameters:

- `cut`: nonzero to move the objects, 0 to duplicate them

### mmDoPaste

```c
int mmDoPaste(void);
```

Drops the held objects onto the map at the cursor on the edit level.

Behavior:

- Saves an undo copy, places a copy of each held object one at a time, moving its items, then frees the held chain.

Returns: 1 on success, including when the object pool runs out part way, or 0 if a placement exceeds a map limit

Note: On failure the objects already placed stay on the map and the rest of the selection is discarded.

### mmSetTileLight

```c
void mmSetTileLight(MmTileLight *t, u8 r, u8 g, int light);
```

Gives a tile its lighting.

Behavior:

- Stores the light type, phase and colour in the object record.

Parameters:

- `t`: tile object viewed as a light record, MUST NOT be null
- `r`: light type
- `g`: light phase
- `light`: packed light colour

### mmSetLightFromRGB

```c
void mmSetLightFromRGB(u32 col);
```

Loads an existing light colour into the colour picker.

Behavior:

- Converts the three upper bytes of col (red highest) and writes lighthue in degrees 0 to 360, lightsaturation and lightvolume.

Parameters:

- `col`: packed colour with channels of 0 to 0x7f above the low byte

Note: Bit 7 of each channel is ignored.

### mmClearMap

```c
void mmClearMap(void);
```

Starts an empty, unnamed map.

Behavior:

- Refills the object and item pools, empties mapname, mapdesc and mapobjects and clears highlightobj and nummapobjects.

### mmClampView

```c
void mmClampView(void);
```

Keeps the view from scrolling away from the buildable area.

Behavior:

- Pans so that the view centre lies within 0x2800000 of the origin on each axis.

### mmMapViewHelp

```c
void mmMapViewHelp(void);
```

Tells the player what the buttons do right now on the map view.

Behavior:

- Fills button_text and mmcursor from the edit mode, lasso, held objects and object under the cursor, and sets editflags bit 0x100000 only over an object in light mode. Prompts not chosen keep their old value.

Note: The caller MUST clear button_text first. The texts are fixed strings in the US 1.1 build and language entries otherwise.

### mmClampMouse

```c
void mmClampMouse(int *rect);
```

Holds the cursor inside an allowed screen area.

Behavior:

- Limits front->mouse_x and front->mouse_y to the rectangle.

Parameters:

- `rect`: min Y, max Y, min X and max X in 16.16 screen units

### mmUpdateMapCost

```c
void mmUpdateMapCost(void);
```

Keeps the budget figures and the over budget flag current.

Behavior:

- Sets mapcost and flyingobjcost and sets editflags bit 0x400000 when their sum exceeds 5000, clearing it otherwise.

### confirmPasteTileNoItems

```c
int confirmPasteTileNoItems(void);
```

Handles the answer to the warning that a paste would break an item group limit.

Behavior:

- Button 0x40 strips the items of the held objects, restores the saved cursor position and pastes; button 0x10 frees the held objects.

Returns: 1 when confirmed, 2 when cancelled, 0 while waiting

Note: A failure of the paste itself is not reported.

### mapmakerTick

```c
void mapmakerTick(void);
```

Advances the map editor by one frame of player input.

Behavior:

- Handles the menus, mode and level changes, lasso, placing, rotating, deleting, copying, item and light editing, scrolling, zooming, the zoomed tile preview and button help. Does nothing while editflags has 0x4000 or 0x8 set.

### mmWriteChunk

```c
int mmWriteChunk(u8 *base, int off, int a, int b);
```

Pointer hazard: The buffer size is not checked.

Appends a chunk header to a map file being built.

Behavior:

- Stores the tag and size as two words at base plus off.

Parameters:

- `base`: start of the file buffer
- `off`: byte offset, a multiple of 4
- `a`: chunk tag
- `b`: chunk data size in bytes

Returns: offset just past the header

### mmMakeSeals

```c
int mmMakeSeals(MmObj *o);
```

Works out which doors of a tile lead nowhere and so must be sealed in the built level.

Behavior:

- Sets a bit for every door with no matching plug on the far side. Each check calls mmCellBits, which updates mmcellobject and editflags.

Parameters:

- `o`: placed tile object

Returns: mask with bit n set when door n needs a seal

Note: editlevel is left at the level of the last door, so the caller MUST save and restore it.

### mmCheckGameModes

```c
int mmCheckGameModes(int flags);
```

Finds which game modes the map can host from the items placed on its tiles.

Behavior:

- Counts item types 1 to 8, 14 and 15. When flags names an unmet requirement it opens a message; only the last one found is shown.

Parameters:

- `flags`: requirements to report: 1 exactly one item of type 14, 2 two or more of the type pairs (n, n + 4), 0x10 those pairs and an item of type 15

Returns: mode mask: always 4, plus 1, 2 and 0x10 for the requirements met

### mmCalcFileSize

```c
int mmCalcFileSize(void);
```

Predicts how large the map will be when saved.

Behavior:

- Adds 36 bytes per tile and 4 per item to 204 bytes of headers; writes nothing.

Returns: file size in bytes

### mmSaveMapFile

```c
int mmSaveMapFile(void *buf, int flag);
```

Pointer hazard: Neither the buffer size nor the pad slot search is bounds checked.

Serialises the map for saving to a card or keeping as the undo copy.

Behavior:

- Writes the file header, map information, one record per tile followed by its items, and an end chunk. Without flag it also drops the held objects and clears the unsaved bit 0x1000.

Parameters:

- `buf`: output buffer of at least mmCalcFileSize() bytes
- `flag`: nonzero for an undo backup

Returns: bytes written, or 0 when the map is empty

Note: Each item pad position is rotated but the result is not written.

### mmLoadMapFile

```c
int mmLoadMapFile(void *buf, int flag);
```

Original bug: A tile rejected by the map limits is never returned to the pool.

Pointer hazard: Chunk sizes and tile types are trusted, so buf MUST be well formed.

Replaces the current map with one read from a file image.

Behavior:

- Clears the map, then restores tileset, tune, name, description, tiles, lights and items, terminating the two strings in buf. Without flag it also picks the lowest level to edit and clears editflags 0x1100.

Parameters:

- `buf`: map file image
- `flag`: nonzero for an undo restore, which keeps the edit levels

Returns: 1 on success, 0 if the header is not valid, leaving the map empty

### mmBackupMap

```c
int mmBackupMap(void);
```

Pointer hazard: The size is checked only after the map has been written.

Takes the snapshot that undo returns to.

Behavior:

- Saves the map into mmtempbuffer, or zeroes the buffer for an empty map, and updates the undo bit 0x100 and unsaved bit 0x1000 of editflags.

Returns: 0 if the saved size reaches 8189 bytes, otherwise 1

### mmUndoMap

```c
void mmUndoMap(void);
```

Puts the map back as it was at the last snapshot.

Behavior:

- Loads mmtempbuffer over the map, clears the undo bit 0x100 and sets the unsaved bit 0x1000.

### mapmakerMake

```c
void mapmakerMake(void);
```

Prepares the map editor's long lived storage.

Behavior:

- Allocates and zeroes the 8192 byte mmtempbuffer from pool 2, clears editflags and builds the dialogs.

### mapmakerPreload

```c
void mapmakerPreload(void);
```

Gets the editor's assets loaded before it starts.

Behavior:

- Queues the zoomed tile, zoom box, GUI and built in map files.

### mapmakerReset

```c
void mapmakerReset(void);
```

Enters the map editor, resuming the map held in the undo buffer if there is one.

Behavior:

- Sets up the directory, menus, tiles, object pools, view, cursor and camera mode, and reloads mmtempbuffer when it holds a map, keeping the unsaved bit.

### mapmakerEnd

```c
void mapmakerEnd(void);
```

Exit hook for the map editor; it has nothing to release.

Behavior:

- Does nothing.

---

## Related

- Uses: [mm_main_layout](../../include/mm_main_layout.md)
- Used By: none
- Related Blobs: none
