<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../mapmaker/mmfile.md) | [Up](../../Home.md) | [Next](../mem/mem.md)

# mcard

Source: `src/mcard/mcard.c`

## Data

### struct Mat4i

```c
struct Mat4i
```

Four RGBA colours as integers.

Behavior:

- Holds the corner colours that makeIconSys copies to icon.sys.

### struct Mat3x4f

```c
struct Mat3x4f
```

Three four component float vectors.

Behavior:

- Holds the light directions and light colours that makeIconSys copies to icon.sys.

### struct Vec4f

```c
struct Vec4f
```

One four component float vector.

Behavior:

- Holds the ambient colour that makeIconSys copies to icon.sys.

## Functions

### makeIconSys

```c
void makeIconSys(int type);
```

Fills the icon.sys record that describes a save folder to the console browser.

Behavior:

- Clears mkdir_iconsys, then writes the PS2D magic, the title and icon file name of the save type, line break offset 26, transparency 48 and the shared background and light values.

Parameters:

- `type`: 0 for the options save, any other value for the map save.

### mcardIconClusters

```c
int mcardIconClusters(int type);
```

Counts the card clusters that the icon files of a save occupy.

Behavior:

- Rounds iconfilesize[type] up to 1 KiB and adds one cluster. Changes nothing.

Parameters:

- `type`: Save type, 0 or 1. Not range checked. mcardReset MUST have loaded the sizes.

Returns: Number of 1 KiB clusters.

Note: us-1.1 counts the rounded icon size three times, the other builds once.

### mcardMake

```c
void mcardMake(void);
```

Initialises the memory card library at boot.

Behavior:

- Calls sceMcInit.

### mcardReset

```c
void mcardReset(void);
```

Loads the save icons and puts the card state machine to idle.

Behavior:

- Sets iconfilename, loads both icon files from the host paths into iconfiledata and iconfilesize with fileLoad, and sets mcardstate to 0. mcardresult is left as it is.

### mcardEnd

```c
void mcardEnd(void);
```

Shutdown hook of the memory card module.

Behavior:

- Does nothing.

### mcardTick

```c
void mcardTick(void);
```

Pointer hazard: Buffers and pointers given to the start functions MUST stay valid until mcardstate is 0.

Advances the pending memory card command by one non blocking step.

Behavior:

- Acts on mcardstate: card scan, format, entry space query, file exists, folder create or check with icon writes, file read, file write or delete. Issues sceMc calls, polls them with sceMcSync and writes the caller's result arrays. A finished command sets mcardstate to 0 and mcardresult to its code.

Note: Codes: 1 done, 2 short read, 3 failure, 4 mostly library result -10 or below, 5 no entry, 6 and 7 mostly library results -2 and -3. The exact mapping differs per step. A library call that is rejected at once gives 3, except sceMcGetInfo, which is retried after a sync when positive.

### mcunformat

```c
void mcunformat(void);
```

Erases the format of the selected card and blocks until done.

Behavior:

- Calls sceMcUnformat on port and slot, then waits in sceMcSync. The result is discarded and mcardstate and mcardresult are not changed.

### mcardCheckCards

```c
void mcardCheckCards(void *cards, void *frees, void *states);
```

Starts a scan that reports what is in each card slot.

Behavior:

- Stores the three array pointers, sets mcardstate to 1 and mcardresult to 0. mcardTick then queries each entry whose cards value is 1, indexed port * 4 + slot.

Invariants:

- The arrays MUST stay valid until the scan ends.

Parameters:

- `cards`: Array of 8 ints. On entry 1 marks a slot to query. On exit 3 is a card of another type than 2, 4 a formatted type 2 card, 5 an unformatted one, 1 none found.
- `frees`: Array of 8 ints that receives the free clusters of formatted type 2 cards, or null.
- `states`: Array of 8 ints that receives 0, 1, 2 or 3 for query result 0, -1, -2 or any other, or null.

### mcardSelectCard

```c
void mcardSelectCard(int p, int s);
```

Selects the card that later commands act on.

Behavior:

- Writes port and slot. Starts nothing.

Parameters:

- `p`: Port number, 0 or 1.
- `s`: Multitap slot number, 0 to 3.

### mcardFormat

```c
void mcardFormat(void);
```

Starts a format of the selected card.

Behavior:

- Sets mcardresult to 0 and mcardstate to 6. mcardTick issues the format.

### mcardGetEntSpace

```c
void mcardGetEntSpace(char *path, int *ret);
```

Starts a query of the space left for directory entries at a path on the selected card.

Behavior:

- Stores both pointers, sets mcardstate to 8 and mcardresult to 0.

Parameters:

- `path`: Card path. The pointer is kept, so it MUST stay valid until mcardTick issues the call.
- `ret`: Receives the sceMcGetEntSpace result when it is 0 or more.

### mcardMkdir

```c
void mcardMkdir(int type, int overwrite, int copyprot);
```

Starts the creation of a save folder and the writing of its icon files.

Behavior:

- Builds mkdir_iconsys, copies the folder name to mkdir_dirname, stores the options, clears getdir_flags, sets mcardstate to 14 and mcardresult to 0. mcardTick makes the folder and writes icon.sys and the icon file.

Parameters:

- `type`: 0 for the options save, 1 for the map save. It indexes the icon arrays unchecked.
- `overwrite`: Nonzero to reuse an existing folder and rewrite missing or wrong sized icon files.
- `copyprot`: Nonzero to set the file info of a newly created folder to attribute 47.

### mcardCheckDir

```c
void mcardCheckDir(int type);
```

Starts a check of a save folder that also restores its missing or wrong sized icon files.

Behavior:

- Builds mkdir_iconsys, copies the folder name to mkdir_dirname, clears getdir_flags, sets mcardstate to 16 and mcardresult to 0. mcardTick lists the folder and writes icon.sys and the icon file when needed.

Parameters:

- `type`: 0 for the options save, 1 for the map save. It indexes the icon arrays unchecked.

### mcardFileExists

```c
void mcardFileExists(const char *name);
```

Pointer hazard: name MUST fit in 128 bytes with its NUL, the copy is unchecked.

Starts a test that a file can be opened on the selected card.

Behavior:

- Copies name to exists_filename, sets mcardresult to 0 and mcardstate to 10. mcardTick opens the file for reading and closes it.

Parameters:

- `name`: Card path, copied.

### mcardFileRead

```c
void mcardFileRead(const char *name, void *buf, int len, int seek);
```

Pointer hazard: name MUST fit in 128 bytes with its NUL, the copy is unchecked.

Starts a read of part of a file on the selected card.

Behavior:

- Copies name to read_filename, stores the request, sets mcardstate to 32 and mcardresult to 0. mcardTick opens, seeks, reads and closes, setting result_read_len.

Parameters:

- `name`: Card path, copied.
- `buf`: Destination of at least len bytes. MUST stay valid until the command ends.
- `len`: Number of bytes to read.
- `seek`: Byte offset from the start of the file. No seek is made when 0 or less.

### mcardFileWrite

```c
void mcardFileWrite(const char *name, void *buf, int len, int overwrite, int seek);
```

Pointer hazard: name MUST fit in 128 bytes with its NUL, the copy is unchecked.

Starts a write of data into a file on the selected card.

Behavior:

- Copies name to write_filename, stores the request, sets mcardstate to 40 and mcardresult to 0. mcardTick opens, seeks, writes and closes.

Parameters:

- `name`: Card path, copied.
- `buf`: Data to write. MUST stay valid until the command ends.
- `len`: Number of bytes to write.
- `overwrite`: Nonzero opens for writing only, zero also creates the file (flags 2 or 514).
- `seek`: Byte offset from the start of the file. No seek is made when 0 or less.

### mcardFileDelete

```c
void mcardFileDelete(const char *name);
```

Pointer hazard: name MUST fit in 128 bytes with its NUL, the copy is unchecked.

Starts the deletion of a file on the selected card.

Behavior:

- Copies name to delete_filename, sets mcardresult to 0 and mcardstate to 48.

Parameters:

- `name`: Card path, copied.

### mcardGetResult

```c
int mcardGetResult(void);
```

Reports the outcome of the last card command.

Behavior:

- Returns mcardresult. Changes nothing.

Returns: 0 while a command runs, else the result code set by mcardTick (1 is success).

### memcardFileSize

```c
int memcardFileSize(int size);
```

Gives the stored size of a save payload with its version and CRC words.

Behavior:

- Adds 8 to size. Changes nothing.

Parameters:

- `size`: Payload size in bytes.

Returns: size + 8.

### memcardFileAlloc

```c
void *memcardFileAlloc(int size);
```

Allocates the buffer that holds a save file.

Behavior:

- Calls memAlloc with size + 8 rounded up to a multiple of 16.

Parameters:

- `size`: Payload size in bytes.

Returns: The memAlloc result.

### memcardFileMakeCRC

```c
void memcardFileMakeCRC(char *buf, int version, int size);
```

Pointer hazard: size MUST be a multiple of 4, or the CRC word is stored unaligned.

Stamps a save buffer with its version and the CRC of its payload.

Behavior:

- Writes version to the first word and the crcCalc of the size bytes at buf + 4 to the word at buf + 4 + size.

Parameters:

- `buf`: Save buffer of at least size + 8 bytes, word aligned.
- `version`: Version word of the save format.
- `size`: Payload size in bytes.

### memcardFileCheck

```c
int memcardFileCheck(char *buf, int version, int size);
```

Checks that a save buffer has the expected version and an intact payload.

Behavior:

- Compares the first word with version, then crcCheck of the payload with the word at buf + 4 + size. Changes nothing.

Parameters:

- `buf`: Save buffer of at least size + 8 bytes, word aligned.
- `version`: Expected version word.
- `size`: Payload size in bytes. MUST be a multiple of 4.

Returns: 1 when version and CRC match, else 0.

---

## Related

- Uses: [game_libc](../../include/game_libc.md), [include/mcard](../../include/mcard.md), [mm_files](../../include/mm_files.md)
- Used By: none
- Related Blobs: none
