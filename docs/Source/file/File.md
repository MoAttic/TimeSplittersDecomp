<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Enemy) | [Up](Home) | [Next](Inflate)

# File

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

No docblock yet.

### packfileLoad

```c
void packfileLoad(const char *name, int level, int flags);
```

No docblock yet.

### packfileSeek

```c
PackEntry *packfileSeek(const char *name);
```

No docblock yet.

### fileGetMem

```c
void *fileGetMem(const char *name);
```

No docblock yet.

### pause

```c
void pause(void);
```

No docblock yet.

### fileGetSector

```c
int fileGetSector(const char *name);
```

No docblock yet.

### fileSize

```c
int fileSize(const char *name);
```

No docblock yet.

### fileLoad

```c
void *fileLoad(const char *name, int flags, int *psize);
```

No docblock yet.

### fileLoadTo

```c
int fileLoadTo(const char *name, void *dst, int size);
```

No docblock yet.

### fileSave

```c
void fileSave(const char *name, void *src, int size);
```

No docblock yet.

### fileCopy

```c
void fileCopy(const char *src, const char *dst);
```

No docblock yet.

### packfileMake

```c
void packfileMake(void);
```

No docblock yet.

### packfileRestart

```c
void packfileRestart(void);
```

No docblock yet.

### packfileReset

```c
void packfileReset(void);
```

No docblock yet.

### packfileEnd

```c
void packfileEnd(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
