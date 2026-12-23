<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_tiles.md) | [Up](../../Home.md) | [Next](../mcard/mcard.md)

# mmfile

Source: `src/mapmaker/mmfile.c`

## Data

### struct BuiltinMap

```c
struct BuiltinMap
```

No docblock yet.

### struct MapDirEntry

```c
struct MapDirEntry
```

No docblock yet.

### struct MapDir

```c
struct MapDir
```

No docblock yet.

### struct MapHeader

```c
struct MapHeader
```

No docblock yet.

### struct MapFile

```c
struct MapFile
```

No docblock yet.

### struct MapChunk

```c
struct MapChunk
```

No docblock yet.

### struct MapFileObject

```c
struct MapFileObject
```

No docblock yet.

### struct MapFileItem

```c
struct MapFileItem
```

No docblock yet.

### struct Preload

```c
struct Preload
```

No docblock yet.

## Functions

### mmfileDirBuiltinMaps

```c
void mmfileDirBuiltinMaps(void);
```

Fills the map directory with the names of the ten built in maps.

Note: Quirk: names come from the language table, except in the early US build where they are fixed strings.

### mmfilePreloadBuiltinMaps

```c
void mmfilePreloadBuiltinMaps(void);
```

Queues the ten built in map files for loading.

### mmfileLoadBuiltinMap

```c
int mmfileLoadBuiltinMap(int n);
```

Copies a preloaded built in map into the temporary map buffer and checks its header.

Parameters:

- `n`: Built in map index.

Returns: 1 on success, 0 if the file is missing or the header is not valid.

### mmfileGetInfo

```c
void *mmfileGetInfo(void *buf);
```

Finds the header chunk of a map file image.

Parameters:

- `buf`: Map file image.

Returns: Pointer to the header data, or null.

### mmfileGetItemCount

```c
int mmfileGetItemCount(void *buf, int type);
```

Counts the items of one type in a map file image.

Parameters:

- `buf`: Map file image.
- `type`: Item type to count.

Returns: Number of matching items, or 0 for an invalid image.

### mmfileDirSize

```c
int mmfileDirSize(void);
```

Gives the size of the map directory in bytes.

Returns: 4016.

### mmfileMaxSize

```c
int mmfileMaxSize(void);
```

Gives the size of the largest map file, the directory plus 800 KiB of block data.

Returns: Size in bytes.

### mmfileDirReset

```c
void mmfileDirReset(void);
```

Clears the map directory.

### mmfileReset

```c
void mmfileReset(void);
```

Allocates the map directory, with room for block data on level 103, and clears it.

### mmfileOffset

```c
int mmfileOffset(int block);
```

Gives the file offset of a data block. Blocks are 8 KiB and follow the directory.

Parameters:

- `block`: Block number.

Returns: Byte offset.

### mmfileDirLoaded

```c
void mmfileDirLoaded(void *buf);
```

Copies a loaded directory image into the map directory.

Parameters:

- `buf`: Directory image.

### mmfileGetFreeBlock

```c
int mmfileGetFreeBlock(void);
```

Finds the first data block no directory entry uses.

Returns: Block number, or 100 if all are used.

### mmfileEntryNew

```c
int mmfileEntryNew(MapDirEntry *entry);
```

Appends a directory entry.

Parameters:

- `entry`: Entry to copy in.

Returns: Index of the new entry, or -1 if the directory is full at 100 entries.

### mmfileEntryDelete

```c
void mmfileEntryDelete(int idx);
```

Removes a directory entry and shifts the later ones down. Ignores an index out of range.

Parameters:

- `idx`: Entry index.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
