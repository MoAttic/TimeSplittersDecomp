<!-- cakeunbake:generated, do not edit by hand -->

[Prev](rtc.md) | [Up](../../Home.md) | [Next](screendump.md)

# sceecd

Source: `src/util/sceecd.c`

## Data

### struct sceCdRMode

```c
struct sceCdRMode
```

The read mode handed to the CD drive for a sector read.

Behavior:

- cdRead fills CDmode, the one instance, before each sceCdRead call.

Invariants:

- `trycount` is the number of attempts allowed for the read. cdRead sets 20.
- `spindlctrl` is the spindle speed control. cdRead sets 1.
- `datapattern` selects the sector data layout. cdRead sets 0.
- `pad` fills the fourth byte. It is never set after the initial 0.

## Functions

### cdRead

```c
void cdRead(long long sectors, long long lsn, void *buf);
```

Reads disc sectors into memory and waits for the transfer to finish.

Behavior:

- Sets CDmode to 20 retries, spindle control 1 and data pattern 0, calls sceCdRead, then blocks in sceCdSync.

Parameters:

- `sectors`: Number of sectors to read.
- `lsn`: First logical sector.
- `buf`: Destination. It MUST hold all the sectors.

Note: The result of sceCdRead is not checked.

### getRootDirDetails

```c
void getRootDirDetails(int *lba, int *sectors);
```

Gets where the root directory of the disc is and how long it is.

Behavior:

- On the first call reads 11 sectors from sector 16 into loadbuf. Each call takes both values from the root record of the volume descriptor there.

Parameters:

- `lba`: Receives the first sector of the root directory.
- `sectors`: Receives its length in sectors.

### sceeCdSearchFile

```c
int sceeCdSearchFile(int result[2], const char *path);
```

Pointer hazard: Component length is not checked, so a longer name overruns a 16 byte stack buffer.

Looks up an absolute disc path one component at a time.

Behavior:

- Walks from the root directory through at most 8 backslash separated components, using the sectors held in loadbuf.

Parameters:

- `result`: Receives the first sector in result[0] and the byte size in result[1]. It is written only on success.
- `path`: Path that starts with a backslash. Each component MUST be shorter than 16 characters and match the disc record name exactly.

Returns: 1 when found, 0 when path does not start with a backslash, -1 when the last component is missing or empty sized, -2 when an earlier one is missing, -3 when there are more than 8 components.

### isFileInDir

```c
int isFileInDir(int *lba, int *sectors, const char *name);
```

Pointer hazard: The directory MUST lie in the sectors loaded from 16 on, or the walk reads outside loadbuf. Record names are copied into a 16 byte buffer without a length check.

Searches one directory held in loadbuf for a name.

Behavior:

- Walks the records of each sector of the directory and, on a match, replaces the directory location with the location of the entry. No disc access of its own.

Parameters:

- `lba`: First sector of the directory. Receives the first sector of the entry found.
- `sectors`: Directory length in sectors. Receives the entry size in bytes divided by 2048.
- `name`: Record name to match exactly.

Returns: The entry size in bytes, or 0 when not found.

### makeInt

```c
int makeInt(int sector, int offset);
```

Original bug: loadbuf holds 11 sectors but sector 27, the twelfth, passes the check and reads past its end.

Reads a little endian 32 bit integer from the volume sectors held in loadbuf.

Behavior:

- Indexes loadbuf, which starts at disc sector 16. No disc access.

Parameters:

- `sector`: Disc sector, 16 through 27.
- `offset`: Byte offset from the start of that sector.

Returns: The integer, or -1 when the sector is below 16 or above 27.

---

## Related

- Uses: [mm_files](../../include/mm_files.md)
- Used By: none
- Related Blobs: none
