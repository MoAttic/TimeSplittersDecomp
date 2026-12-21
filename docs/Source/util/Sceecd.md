<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Rtc) | [Up](Home) | [Next](Screendump)

# Sceecd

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

No docblock yet.

### GetRootDirDetails

```c
void GetRootDirDetails(int *lba, int *sectors);
```

No docblock yet.

### SCEECdSearchFile

```c
int SCEECdSearchFile(int result[2], const char *path);
```

No docblock yet.

### IsFileInDir

```c
int IsFileInDir(int *lba, int *sectors, const char *name);
```

No docblock yet.

### makeInt

```c
int makeInt(int sector, int offset);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
