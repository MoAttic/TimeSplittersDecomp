<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Inflate) | [Up](Home) | [Next](Front)

# Preload

Source: `src/file/preload.c`

## Data

### struct Preload

```c
struct Preload
```

No docblock yet.

### struct PreloadPass2

```c
struct PreloadPass2
```

No docblock yet.

### struct PreloadX

```c
struct PreloadX
```

No docblock yet.

## Functions

### preloadReset

```c
void preloadReset(void);
```

No docblock yet.

### preloadInsert

```c
void preloadInsert(Preload *e);
```

No docblock yet.

### preloadAddFile

```c
void preloadAddFile(void *name, void *arg);
```

No docblock yet.

### preloadAddOb

```c
void preloadAddOb(void *name, void *arg);
```

No docblock yet.

### preloadAddTexName

```c
void preloadAddTexName(void *name, void *arg);
```

No docblock yet.

### preloadAddTexNum

```c
void preloadAddTexNum(int num, void *arg);
```

No docblock yet.

### preloadGetFile

```c
Preload *preloadGetFile(void *name);
```

No docblock yet.

### preloadGetOb

```c
Preload *preloadGetOb(void *name);
```

No docblock yet.

### preloadGetTexName

```c
Preload *preloadGetTexName(void *name);
```

No docblock yet.

### preloadGetTexNum

```c
Preload *preloadGetTexNum(int num);
```

No docblock yet.

### preloadExec

```c
void preloadExec(void);
```

No docblock yet.

### preloadPass2Insert

```c
void preloadPass2Insert(PreloadPass2 *entry);
```

No docblock yet.

### preloadPass2AddTexNum

```c
void preloadPass2AddTexNum(int texnum, int arg1, int arg2);
```

No docblock yet.

### preloadPass2Exec

```c
void preloadPass2Exec(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
