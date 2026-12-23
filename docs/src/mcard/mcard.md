<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../mapmaker/mmfile.md) | [Up](../../Home.md) | [Next](../mem/mem.md)

# mcard

Source: `src/mcard/mcard.c`

## Data

### struct sceMcIconSys

```c
struct sceMcIconSys
```

No docblock yet.

### struct CardDirEntry

```c
struct CardDirEntry
```

No docblock yet.

### struct Mat4i

```c
struct Mat4i
```

No docblock yet.

### struct Mat3x4f

```c
struct Mat3x4f
```

No docblock yet.

### struct Vec4f

```c
struct Vec4f
```

No docblock yet.

## Functions

### makeIconSys

```c
void makeIconSys(int type);
```

Builds the icon.sys record for a save type. Type 0 is the options save, any other the map save.

Parameters:

- `type`: Save type.

### mcardIconClusters

```c
int mcardIconClusters(int type);
```

Counts the memory card clusters that the icon files of a save take. The 1.1 build counts one extra copy of the icon data.

Parameters:

- `type`: Save type.

Returns: Number of 1 KiB clusters.

### mcardMake

```c
void mcardMake(void);
```

Initialises the memory card library.

### mcardReset

```c
void mcardReset(void);
```

Loads the icon files and returns the card state machine to idle.

### mcardEnd

```c
void mcardEnd(void);
```

Ends the memory card module. Does nothing.

### mcardTick

```c
void mcardTick(void);
```

Runs one step of the memory card state machine and posts the result of a finished command.

### mcunformat

```c
void mcunformat(void);
```

Unformats the selected card and waits for it.

### mcardCheckCards

```c
void mcardCheckCards(void *cards, void *frees, void *states);
```

Starts a scan of all cards.

Parameters:

- `cards`: Receives the card types.
- `frees`: Receives the free space of each card.
- `states`: Receives the state of each card.

### mcardSelectCard

```c
void mcardSelectCard(int p, int s);
```

Selects the card that later commands use.

Parameters:

- `p`: Port number.
- `s`: Slot number.

### mcardFormat

```c
void mcardFormat(void);
```

Starts a format of the selected card.

### mcardGetEntSpace

```c
void mcardGetEntSpace(char *path, int *ret);
```

Starts a query of the space an entry needs.

Parameters:

- `path`: Entry path.
- `ret`: Receives the space.

### mcardMkdir

```c
void mcardMkdir(int type, int overwrite, int copyprot);
```

Starts the creation of a save folder and writes its icon files.

Parameters:

- `type`: Save type.
- `overwrite`: Nonzero to allow replacing an existing folder.
- `copyprot`: Nonzero to mark the save copy protected.

### mcardCheckDir

```c
void mcardCheckDir(int type);
```

Starts a check of a save folder.

Parameters:

- `type`: Save type.

### mcardFileExists

```c
void mcardFileExists(const char *name);
```

Starts a check that a file exists on the card.

Parameters:

- `name`: File name.

### mcardFileRead

```c
void mcardFileRead(const char *name, void *buf, int len, int seek);
```

Starts a read of a file on the card.

Parameters:

- `name`: File name.
- `buf`: Destination buffer.
- `len`: Number of bytes.
- `seek`: Offset in the file.

### mcardFileWrite

```c
void mcardFileWrite(const char *name, void *buf, int len, int overwrite, int seek);
```

Starts a write of a file on the card.

Parameters:

- `name`: File name.
- `buf`: Data to write.
- `len`: Number of bytes.
- `overwrite`: Nonzero to allow replacing the file.
- `seek`: Offset in the file.

### mcardFileDelete

```c
void mcardFileDelete(const char *name);
```

Starts the deletion of a file on the card.

Parameters:

- `name`: File name.

### mcardGetResult

```c
int mcardGetResult(void);
```

Gets the result of the last command.

Returns: The result, 0 while it runs.

### memcardFileSize

```c
int memcardFileSize(int size);
```

Gets the size of a save file with its version and CRC words.

Parameters:

- `size`: Size of the payload.

Returns: The size plus 8.

### memcardFileAlloc

```c
void *memcardFileAlloc(int size);
```

Allocates a buffer for a save file, rounded to 16 bytes.

Parameters:

- `size`: Size of the payload.

Returns: The buffer.

### memcardFileMakeCRC

```c
void memcardFileMakeCRC(char *buf, int version, int size);
```

Stamps a save buffer with its version and the CRC of its payload.

Parameters:

- `buf`: Save buffer.
- `version`: Version word.
- `size`: Size of the payload.

### memcardFileCheck

```c
int memcardFileCheck(char *buf, int version, int size);
```

Checks a save buffer for the right version and CRC.

Parameters:

- `buf`: Save buffer.
- `version`: Expected version.
- `size`: Size of the payload.

Returns: Nonzero when the save is valid.

---

## Related

- Uses: [mm_files](../../include/mm_files.md)
- Used By: none
- Related Blobs: none
