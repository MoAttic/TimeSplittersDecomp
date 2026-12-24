<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_tiles.md) | [Up](../../Home.md) | [Next](../mcard/mcard.md)

# mmfile

Source: `src/mapmaker/mmfile.c`

## Data

None.

## Functions

### mmfileDirBuiltinMaps

```c
void mmfileDirBuiltinMaps(void);
```

Presents the ten built in maps as if they were a saved map directory.

Behavior:

- Sets the entry count of mapdir1 to 10 and copies each map name, cut to 31 characters and terminated, into the matching entry. Size and block fields keep their old values.

Note: Names come from the current language table, except in the US 1.1 build where they are fixed strings.

### mmfilePreloadBuiltinMaps

```c
void mmfilePreloadBuiltinMaps(void);
```

Gets the built in map files into memory ahead of time.

Behavior:

- Queues the first ten files of builtinmaps with the preloader.

### mmfileLoadBuiltinMap

```c
int mmfileLoadBuiltinMap(int n);
```

Pointer hazard: The loaded length is not checked against the buffer size.

Fetches a built in map as the working map image.

Behavior:

- Zeroes 8188 bytes of mmtempbuffer, copies the whole preloaded file over it and checks the magic 0x1324626 and version 114. On a bad header it clears the magic word in the buffer.

Parameters:

- `n`: built in map index, 0 to 9

Returns: 1 on success, 0 if the file was not preloaded or its header is not valid

### mmfileGetInfo

```c
void *mmfileGetInfo(void *buf);
```

Locates the map information chunk inside a map file image so callers can read the map settings.

Behavior:

- Walks the chunks after the file header until the info chunk (0x1324627), the end chunk (0x1324629) or byte 8188 of the image. Writes nothing.

Parameters:

- `buf`: map file image of at least 8188 bytes

Returns: pointer to the data of the info chunk, or 0 if the header is not valid or the chunk is missing

### mmfileGetItemCount

```c
int mmfileGetItemCount(void *buf, int type);
```

Counts how many items of one type a stored map holds without loading it.

Behavior:

- Walks the chunks of the image, takes the tile count from the info chunk and scans the items after each tile record. Writes nothing.

Parameters:

- `buf`: map file image of at least 8188 bytes
- `type`: item type to count

Returns: number of matching items, 0 if the header is not valid

Note: The info chunk MUST precede the tile chunk, otherwise no tile is scanned.

### mmfileDirSize

```c
int mmfileDirSize(void);
```

Gives the number of bytes the map directory occupies, both in memory and at the start of a map file.

Behavior:

- Returns a constant with no side effects.

Returns: 4016

### mmfileMaxSize

```c
int mmfileMaxSize(void);
```

Gives the largest size a map file can reach.

Behavior:

- Adds 100 blocks of 8 KiB to the directory size; no side effects.

Returns: 823216 bytes

### mmfileDirReset

```c
void mmfileDirReset(void);
```

Empties the map directory.

Behavior:

- Zeroes mmfileDirSize() bytes of mapdir1, including its used and entry counts.

### mmfileReset

```c
void mmfileReset(void);
```

Sets up a fresh map directory for the current level.

Behavior:

- Allocates mapdir1 from pool 1 and clears the directory part. On level 103 the allocation also has room for every data block.

### mmfileOffset

```c
int mmfileOffset(int block);
```

Turns a data block number into its position in the map file.

Behavior:

- Adds 8 KiB per block to the directory size; no side effects.

Parameters:

- `block`: block number, 0 based

Returns: byte offset from the start of the file

### mmfileDirLoaded

```c
void mmfileDirLoaded(void *buf);
```

Adopts a directory image that has just been read from storage.

Behavior:

- Copies mmfileDirSize() bytes over mapdir1 without validating them.

Parameters:

- `buf`: directory image of at least mmfileDirSize() bytes

### mmfileGetFreeBlock

```c
int mmfileGetFreeBlock(void);
```

Pointer hazard: An entry with a block of 100 or more writes past the local table.

Picks where the next saved map can be written.

Behavior:

- Marks the block of every directory entry and searches from block 0. Writes nothing to mapdir1.

Returns: the lowest unused block number, or 100 if all blocks are taken

### mmfileEntryNew

```c
int mmfileEntryNew(FileDirSlot *entry);
```

Records a new map in the directory.

Behavior:

- Copies the entry to the end of mapdir1 and raises its entry count.

Parameters:

- `entry`: record to copy, MUST NOT be null

Returns: index of the new entry, or -1 if the directory already holds 100

### mmfileEntryDelete

```c
void mmfileEntryDelete(int idx);
```

Pointer hazard: The shift uses memcpy on overlapping ranges and relies on it copying forwards.

Removes a map from the directory and closes the gap.

Behavior:

- Shifts the later entries down one place and lowers the entry count. Does nothing for an index out of range.

Parameters:

- `idx`: entry index; negative or out of range values are ignored

---

## Related

- Uses: [game_libc](../../include/game_libc.md), [mmfile_layout](../../include/mmfile_layout.md)
- Used By: none
- Related Blobs: none
