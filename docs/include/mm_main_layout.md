<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_files.md) | [Up](../Home.md) | [Next](mm_menus_layout.md)

# mm_main_layout

Source: `include/mm_main_layout.h`

## Data

### struct MmTileDef

```c
struct MmTileDef
```

Shape of one map editor tile in one rotation: cell grids and doors.

Behavior:

- Built-in tiles form the static tileset1 table; mmLoadTiles adds three rotated copies of each. Placed objects point to them and do not own them.

### struct MmObj

```c
struct MmObj
```

One object of an edited map as mm_main.c views it, in practice a placed tile; same record as MMObj.

Behavior:

- Allocated from the object pool and linked into mapobjects when placed, or into usedobj while carried on the cursor.

Invariants:

- A kind 1 object has a definition for every rotation in defs.

### struct MmTileLight

```c
struct MmTileLight
```

Light settings part of a placed tile.

Behavior:

- MmObj records are cast to it to set, save and load tile lighting.

### struct MmMainFront

```c
struct MmMainFront
```

Map editor view of the front end input state.

Behavior:

- The front global of the editor points to it; mm_main.c reads and clamps the pointer position and checks for an open dialog.

### struct MmLassoFront

```c
struct MmLassoFront
```

View of the pointer position as whole pixels.

Behavior:

- Overlays the same record as MmMainFront; the fields are the upper halves of mouse_x and mouse_y.

### struct MmMargins

```c
struct MmMargins
```

Rectangle limiting the editor pointer.

Behavior:

- mapmakerTick builds it on the stack, from the window or from the pagemargins global while a dialog is open, and passes it to mmClampMouse.

### struct MmItemN

```c
struct MmItemN
```

One item placed on a tile; same record as MMItem.

Behavior:

- Node of the list owned by MmObj.items, taken from the item pool.

### struct MapChunk

```c
struct MapChunk
```

Pointer hazard: mmSaveMapFile writes without a buffer limit, and mmBackupMap tests the 8 KB size only after writing. mmLoadMapFile follows sizes until the end tag without bounds checks.

Header of one chunk of a saved map.

Behavior:

- A map image is a start chunk (tag 0x1324626, size 114) followed by header (0x1324627), tile (0x1324628) and end (0x1324629) chunks.

### struct MapHeader

```c
struct MapHeader
```

Payload of the header chunk of a saved map.

Behavior:

- Written by mmSaveMapFile and read back by mmLoadMapFile inside the map buffer; lv code reads part of it through MmFileInfo.

### struct MapTile

```c
struct MapTile
```

36-byte saved record of one tile, followed by its item records.

Behavior:

- Stored in the tile chunk; the loader recreates the object with mmNewTile.

### struct MapItem

```c
struct MapItem
```

Saved record of one item on a tile.

Behavior:

- Follows its MapTile; the loader passes it to mmNewItem.

## Functions

None.

---

## Related

- Uses: [mm_types](mm_types.md)
- Used By: [lv](../src/lv/lv.md), [mm_main](../src/mapmaker/mm_main.md)
- Related Blobs: none
