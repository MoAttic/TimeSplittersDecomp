<!-- cakeunbake:generated, do not edit by hand -->

[Prev](MmTiles) | [Up](Home) | [Next](Mcard)

# Mmfile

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

No docblock yet.

### mmfilePreloadBuiltinMaps

```c
void mmfilePreloadBuiltinMaps(void);
```

No docblock yet.

### mmfileLoadBuiltinMap

```c
int mmfileLoadBuiltinMap(int n);
```

No docblock yet.

### mmfileGetInfo

```c
void *mmfileGetInfo(void *buf);
```

No docblock yet.

### mmfileGetItemCount

```c
int mmfileGetItemCount(void *buf, int type);
```

No docblock yet.

### mmfileDirSize

```c
int mmfileDirSize(void);
```

No docblock yet.

### mmfileMaxSize

```c
int mmfileMaxSize(void);
```

No docblock yet.

### mmfileDirReset

```c
void mmfileDirReset(void);
```

No docblock yet.

### mmfileReset

```c
void mmfileReset(void);
```

No docblock yet.

### mmfileOffset

```c
int mmfileOffset(int block);
```

No docblock yet.

### mmfileDirLoaded

```c
void mmfileDirLoaded(void *buf);
```

No docblock yet.

### mmfileGetFreeBlock

```c
int mmfileGetFreeBlock(void);
```

No docblock yet.

### mmfileEntryNew

```c
int mmfileEntryNew(MapDirEntry *entry);
```

No docblock yet.

### mmfileEntryDelete

```c
void mmfileEntryDelete(int idx);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
