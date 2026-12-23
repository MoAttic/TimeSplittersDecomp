<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../enemy/enemy.md) | [Up](../../Home.md) | [Next](inflate.md)

# file

Source: `src/file/file.c`

## Data

### struct PackFile

```c
struct PackFile
```

No docblock yet.

### struct PackEntry

```c
struct PackEntry
```

No docblock yet.

### struct PackHdr

```c
struct PackHdr
```

No docblock yet.

## Functions

### fileLoadCD

```c
void fileLoadCD(int sector, void *dst, int size);
```

Reads bytes from the disc by sector into memory, retrying on errors. Reads whole 2048 byte sectors first, then the remainder.

Parameters:

- `sector`: First sector to read.
- `dst`: Destination buffer.
- `size`: Number of bytes to read.

### packfileLoad

```c
void packfileLoad(const char *name, int level, int flags);
```

Opens a pack file from disc, reads its table and registers it for lookups.

Parameters:

- `name`: Disc path of the pack file.
- `level`: Nonzero when the pack belongs to the level and is dropped at level end.
- `flags`: Memory allocation flags for the table.

### packfileSeek

```c
PackEntry *packfileSeek(const char *name);
```

Looks up a file name in the loaded packs. Names that start with the host prefix are not searched in the packs.

Parameters:

- `name`: File name.

Returns: The pack entry, or null when absent.

### fileGetMem

```c
void *fileGetMem(const char *name);
```

Gets the address of a file that is already resident in a pack. Null for a file that is compressed or not aligned to 16.

Parameters:

- `name`: File name.

Returns: The address, or null.

### pause

```c
void pause(void);
```

Pauses. Does nothing.

### fileGetSector

```c
int fileGetSector(const char *name);
```

Gets the disc sector where a pack file starts.

Parameters:

- `name`: File name.

Returns: The sector, or 0 when the file is not in a pack.

### fileSize

```c
int fileSize(const char *name);
```

Gets the size of a file, from the pack table or from the host. A compressed pack entry reports its inflated size plus 256.

Parameters:

- `name`: File name.

Returns: The size in bytes, or a negative value when absent.

### fileLoad

```c
void *fileLoad(const char *name, int flags, int *psize);
```

Allocates a buffer for a file and loads it.

Parameters:

- `name`: File name.
- `flags`: Memory allocation flags.
- `psize`: Receives the size when not null.

Returns: The buffer, or null when the file is empty or absent.

### fileLoadTo

```c
int fileLoadTo(const char *name, void *dst, int size);
```

Loads a file into a buffer, inflating it when the pack entry is compressed.

Parameters:

- `name`: File name.
- `dst`: Destination buffer.
- `size`: Size of the destination buffer.

Returns: The number of bytes loaded, or 0 when the file is absent.

### fileSave

```c
void fileSave(const char *name, void *src, int size);
```

Writes a buffer to a host file. Quirk: exits the program when the file cannot be opened.

Parameters:

- `name`: File name.
- `src`: Data to write.
- `size`: Number of bytes.

### fileCopy

```c
void fileCopy(const char *src, const char *dst);
```

Copies a file through a 4 MiB buffer allocated on first use.

Parameters:

- `src`: Source file name.
- `dst`: Destination file name.

### packfileMake

```c
void packfileMake(void);
```

Loads the four always resident packs, MISC, BG, OB and SFX.

### packfileRestart

```c
void packfileRestart(void);
```

Restarts the pack module. Does nothing.

### packfileReset

```c
void packfileReset(void);
```

Loads the front end pack when the level is the front end level 102.

### packfileEnd

```c
void packfileEnd(void);
```

Drops the packs of the level unless the level is only restarting.

---

## Related

- Uses: [game_libc](../../include/game_libc.md), [mm_files](../../include/mm_files.md)
- Used By: none
- Related Blobs: none
