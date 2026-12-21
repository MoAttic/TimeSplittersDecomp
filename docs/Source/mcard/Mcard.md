<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Mmfile) | [Up](Home) | [Next](Mem)

# Mcard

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

No docblock yet.

### mcardIconClusters

```c
int mcardIconClusters(int type);
```

No docblock yet.

### mcardMake

```c
void mcardMake(void);
```

No docblock yet.

### mcardReset

```c
void mcardReset(void);
```

No docblock yet.

### mcardEnd

```c
void mcardEnd(void);
```

No docblock yet.

### mcardTick

```c
void mcardTick(void);
```

No docblock yet.

### mcunformat

```c
void mcunformat(void);
```

No docblock yet.

### mcardCheckCards

```c
void mcardCheckCards(void *cards, void *frees, void *states);
```

No docblock yet.

### mcardSelectCard

```c
void mcardSelectCard(int p, int s);
```

No docblock yet.

### mcardFormat

```c
void mcardFormat(void);
```

No docblock yet.

### mcardGetEntSpace

```c
void mcardGetEntSpace(char *path, int *ret);
```

No docblock yet.

### mcardMkdir

```c
void mcardMkdir(int type, int overwrite, int copyprot);
```

No docblock yet.

### mcardCheckDir

```c
void mcardCheckDir(int type);
```

No docblock yet.

### mcardFileExists

```c
void mcardFileExists(const char *name);
```

No docblock yet.

### mcardFileRead

```c
void mcardFileRead(const char *name, void *buf, int len, int seek);
```

No docblock yet.

### mcardFileWrite

```c
void mcardFileWrite(const char *name, void *buf, int len, int overwrite, int seek);
```

No docblock yet.

### mcardFileDelete

```c
void mcardFileDelete(const char *name);
```

No docblock yet.

### mcardGetResult

```c
int mcardGetResult(void);
```

No docblock yet.

### memcardFileSize

```c
int memcardFileSize(int size);
```

No docblock yet.

### memcardFileAlloc

```c
void *memcardFileAlloc(int size);
```

No docblock yet.

### memcardFileMakeCRC

```c
void memcardFileMakeCRC(char *buf, int version, int size);
```

No docblock yet.

### memcardFileCheck

```c
int memcardFileCheck(char *buf, int version, int size);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
