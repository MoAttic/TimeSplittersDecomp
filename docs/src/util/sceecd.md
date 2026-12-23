<!-- cakeunbake:generated, do not edit by hand -->

[Prev](rtc.md) | [Up](../../Home.md) | [Next](screendump.md)

# sceecd

Source: `src/util/sceecd.c`

## Data

### struct sceCdRMode

```c
struct sceCdRMode
```

No docblock yet.

## Functions

### cd_read

```c
void cd_read(long long sectors, long long lsn, void *buf);
```

Reads sectors from the disc into a buffer, with 20 retries. Spin control is set to 1.

Parameters:

- `sectors`: Number of sectors.
- `lsn`: First sector.
- `buf`: Destination buffer.

### GetRootDirDetails

```c
void GetRootDirDetails(int *lba, int *sectors);
```

Gets the location of the disc root directory. Reads it from the volume descriptor on the first call and caches it.

Parameters:

- `lba`: Receives the first sector.
- `sectors`: Receives the length in sectors.

### SCEECdSearchFile

```c
int SCEECdSearchFile(int result[2], const char *path);
```

Looks up a path on the disc one component at a time.

Parameters:

- `result`: Receives the first sector and the size.
- `path`: Path on the disc.

Returns: Nonzero when the file is found.

### IsFileInDir

```c
int IsFileInDir(int *lba, int *sectors, const char *name);
```

Searches one directory for a file name.

Parameters:

- `lba`: First sector of the directory, updated to the entry found.
- `sectors`: Length in sectors, updated to the entry size.
- `name`: Name to look for.

Returns: Nonzero when found.

### makeInt

```c
int makeInt(int sector, int offset);
```

Reads an integer from a byte offset in the loaded sector buffer. Sectors outside the 12 sector window starting at 16 are read from disc first.

Parameters:

- `sector`: Sector number.
- `offset`: Byte offset in the sector.

Returns: The integer.

---

## Related

- Uses: [mm_files](../../include/mm_files.md)
- Used By: none
- Related Blobs: none
