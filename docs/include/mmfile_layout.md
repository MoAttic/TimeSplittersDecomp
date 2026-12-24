<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_types.md) | [Up](../Home.md) | [Next](move_layout.md)

# mmfile_layout

Source: `include/mmfile_layout.h`

## Data

### struct BuiltinMap

```c
struct BuiltinMap
```

One sample map shipped with the game: its display name and file.

Behavior:

- builtinmaps is a static table of ten (plus an empty last entry on one version). The files are preloaded and copied to the map buffer when chosen.

### struct FileDirSlot

```c
struct FileDirSlot
```

The map directory entry under the field names mmfile.c uses; the record is MapDirEntry.

Behavior:

- mmfileEntryNew copies one of these into the directory and mmfileGetFreeBlock reads the block of each.

Note: The field names do not match MapDirEntry: the word called size holds the save time, and the byte size is in reserved26.

### struct FileDirTable

```c
struct FileDirTable
```

Pointer hazard: mmfileGetFreeBlock uses each entry's block as an index into a 100 byte array without checking it.

The map directory as mmfile.c manipulates it; the same memory as MapDir.

Behavior:

- mapdir1 points to one allocated by mmfileReset for the level, with room for 800 KiB of block data after it on level 103.

Note: mmfileDirSize is 4016, four bytes more than the structure.

### struct FileMagicHeader

```c
struct FileMagicHeader
```

The eight bytes that open a saved map image.

Behavior:

- mmfileLoadBuiltinMap, mmfileGetInfo and mmfileGetItemCount reject an image unless both words match; the built in loader clears magic when they do not.

### struct MapFile

```c
struct MapFile
```

A whole saved map image of 8192 bytes, used to bound the walk over its chunks.

Behavior:

- The chunk readers cast the map buffer to this type and stop when they reach tail. The buffer belongs to the caller.

### struct FileMagicChunk

```c
struct FileMagicChunk
```

Pointer hazard: size comes from the file and is added to the read pointer without a range check other than the loop condition.

Header of one tagged chunk in a saved map image.

Behavior:

- The readers in mmfile.c step from chunk to chunk by size.

### struct MapFileObject

```c
struct MapFileObject
```

A 36-byte saved tile record, read only for its item count.

Behavior:

- mmfileGetItemCount steps over the tile list with it; numitems item records follow each tile. The full record is MapTile.

### struct MapFileItem

```c
struct MapFileItem
```

A four-byte saved item record that follows its tile.

Behavior:

- mmfileGetItemCount compares type with the wanted item type; the same record is MapItem when a map is saved or loaded.

### struct FilePreloadReq

```c
struct FilePreloadReq
```

Pointer hazard: The copy length is not checked against the 8188 bytes of the map buffer that were cleared for it.

View of a preload entry used to copy a built in map.

Behavior:

- mmfileLoadBuiltinMap gets it from preloadGetFile and copies loaded bytes from arg into the map buffer; the entry and data are owned by the preload system.

## Functions

None.

---

## Related

- Uses: none
- Used By: [mmfile](../src/mapmaker/mmfile.md)
- Related Blobs: none
