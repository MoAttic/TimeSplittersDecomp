<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../enemy/enemy.md) | [Up](../../Home.md) | [Next](inflate.md)

# file

Source: `src/file/file.c`

## Data

### struct PackFile

```c
struct PackFile
```

One registered pack file.

Behavior:

- packfileLoad fills it; packfileSeek searches the directory of each.

### struct PackEntry

```c
struct PackEntry
```

One file in a pack directory.

Behavior:

- A 60 byte directory record, matched by name.

### struct PackHdr

```c
struct PackHdr
```

The first 12 bytes of a pack file.

Behavior:

- packfileLoad checks the magic and takes the directory size from it.

## Functions

### fileLoadCD

```c
void fileLoadCD(int sector, void *dst, int size);
```

Reads bytes from the disc into memory, starting at a sector and retrying until it succeeds.

Behavior:

- Flushes the data cache, reads whole 2048 byte sectors into dst in runs of up to 10240, then reads the tail through oneblockbuffer, copies it and writes back the data cache for it. Sets rmode. Blocks until done and prints each error.

Parameters:

- `sector`: First disc sector to read.
- `dst`: Destination buffer of at least size bytes.
- `size`: Number of bytes to read.

Note: A read that keeps failing retries forever.

### packfileLoad

```c
void packfileLoad(const char *name, int level, int flags);
```

Pointer hazard: The directory of a disc-only pack is read from the sector holding its start, so it MUST be sector aligned.

Opens a pack file on disc and registers its directory for name lookups.

Behavior:

- Searches the disc until the file is found and checks the P4CK header. A level pack is read whole into the pool flags, else only the directory is read into the eternal pool. Appends to packfiles and counts level pool packs in numlevelpackfiles. Exits when a permanent pack is loaded after a level pool pack.

Parameters:

- `name`: Disc path such as cdrom0:\PAK\MISC.PAK;1. The first 7 characters are skipped for the disc search.
- `level`: Nonzero to keep the whole pack in memory.
- `flags`: Memory pool, 1 for level or 2 for eternal.

Note: Returns silently when 8 packs are registered, the header is bad or the directory exceeds 0x3C000 bytes. A missing file loops forever.
Note: A disc-only pack stores an uninitialized value in its handle field.

### packfileSeek

```c
PackEntry *packfileSeek(const char *name);
```

Original bug: Names are compared word by word and the compare stops at a zero word of the entry, so an entry whose name length is a multiple of 4 also matches any longer name that begins with it.

Looks up a file name in the registered packs.

Behavior:

- Checks the last found entry first, then every pack directory in load order. On a match stores the entry in remember and its pack in pakfilefound.

Parameters:

- `name`: File name. A name that compares at or above "host0:" has its first 6 characters skipped.

Returns: The pack entry, or null when absent.

Note: The 6 character skip is an ordering test, not a prefix test.

### fileGetMem

```c
void *fileGetMem(const char *name);
```

Gets the address of a file that is already resident in a memory pack.

Behavior:

- Looks the name up with packfileSeek and returns a pointer into the pack. Loads nothing.

Parameters:

- `name`: File name.

Returns: The address, or null when the file is absent, compressed, not at a 16 byte aligned offset or in a pack that is not held in memory.

### pause

```c
void pause(void);
```

Marks a point after a file operation when displayallfileops is set.

Behavior:

- Does nothing.

### fileGetSector

```c
int fileGetSector(const char *name);
```

Gets the disc sector where a packed file starts.

Behavior:

- Looks the name up with packfileSeek, which updates remember and pakfilefound.

Parameters:

- `name`: File name.

Returns: The disc sector, or 0 when the file is not in a pack.

### fileSize

```c
int fileSize(const char *name);
```

Gets the size of a file from the pack directories or else from the host.

Behavior:

- Looks up the packs first. Otherwise opens the file read only, seeks to its end and closes it.

Parameters:

- `name`: File name.

Returns: Size in bytes, or -1 when the file cannot be opened. A compressed pack entry reports its inflated size plus 256.

### fileLoad

```c
void *fileLoad(const char *name, int flags, int *psize);
```

Pointer hazard: A file that exists only on the host gets a buffer that fileLoadTo does not fill.

Allocates a buffer for a file and loads it.

Behavior:

- Sizes the file with fileSize, allocates that rounded up to 16 with memAllocAlign64 and fills it with fileLoadTo.

Parameters:

- `name`: File name.
- `flags`: Memory pool, 0 local, 1 level or 2 eternal.
- `psize`: Receives the fileSize result when not null.

Returns: The buffer, or null when the size is 0 or negative.

Note: For a compressed entry *psize includes the 256 bytes of slack.

### fileLoadTo

```c
int fileLoadTo(const char *name, void *dst, int size);
```

Pointer hazard: A stored entry is copied at its full size whatever size says. Disc reads drop the low 11 bits of the entry offset.

Loads a packed file into a buffer, inflating it when it is compressed.

Behavior:

- Reads the entry from disc with fileLoadCD. A compressed entry is staged at the end of dst and inflated to its start with fileInflate. Only packs are searched, not the host.

Parameters:

- `name`: File name.
- `dst`: Destination buffer.
- `size`: Capacity of dst in bytes. Used only to place the staging data of a compressed entry.

Returns: Bytes loaded, or 0 when no pack holds the file.

### fileSave

```c
void fileSave(const char *name, void *src, int size);
```

Writes a buffer to a host file.

Behavior:

- Opens the file for writing with create and truncate, writes and closes it. Calls exit(0) when the open fails.

Parameters:

- `name`: File name.
- `src`: Data to write.
- `size`: Number of bytes.

Note: The write result is not checked.

### fileCopy

```c
void fileCopy(const char *src, const char *dst);
```

Original bug: fileSize finds host files but fileLoadTo reads only packs, so copying a host-only file writes stale buffer bytes to dst.

Pointer hazard: Neither the malloc result nor the 4 MiB limit is checked.

Copies a file through a shared 4 MiB buffer.

Behavior:

- Allocates copybuffer with malloc on first use, loads src with fileLoadTo and writes it to dst with fileSave. Does nothing more when the size of src is 0 or negative.

Parameters:

- `src`: Source file name.
- `dst`: Destination file name.

### packfileMake

```c
void packfileMake(void);
```

Registers the four always resident packs.

Behavior:

- Resets numpackfiles and loads the directories of MISC, BG, OB and SFX into the eternal pool with packfileLoad.

### packfileRestart

```c
void packfileRestart(void);
```

Restarts the pack module.

Behavior:

- Does nothing.

### packfileReset

```c
void packfileReset(void);
```

Loads the packs of a new level.

Behavior:

- Clears numlevelpackfiles and, on the front end level 102, loads FRONTEND.PAK into the level pool.

### packfileEnd

```c
void packfileEnd(void);
```

Drops the level pool packs.

Behavior:

- Unless restart is set, clears the remember lookup cache and removes numlevelpackfiles entries from the end of the pack list.

---

## Related

- Uses: [game_libc](../../include/game_libc.md), [mm_files](../../include/mm_files.md)
- Used By: none
- Related Blobs: none
