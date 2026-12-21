<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Dl) | [Up](Home) | [Next](Image)

# Em

Source: `src/em/em.c`

## Data

### struct TexSize

```c
struct TexSize
```

No docblock yet.

### struct TexPage

```c
struct TexPage
```

No docblock yet.

### struct TexBuf

```c
struct TexBuf
```

No docblock yet.

### struct EmImage

```c
struct EmImage
```

No docblock yet.

## Functions

### emResetTexBuffer

```c
void emResetTexBuffer(int idx);
```

No docblock yet.

### emCreateTexBuffer

```c
void emCreateTexBuffer(int idx, int start, int count, int maxtex);
```

No docblock yet.

### emSelectTexBuffer

```c
void emSelectTexBuffer(int idx);
```

No docblock yet.

### emRestart

```c
void emRestart(void);
```

No docblock yet.

### emReset

```c
void emReset(void);
```

No docblock yet.

### emPrintStats

```c
void emPrintStats(void);
```

No docblock yet.

### emGetNextPos

```c
int emGetNextPos(int *tex, int palette, int unused);
```

No docblock yet.

### GSBufferWidth

```c
int GSBufferWidth(int *tex);
```

No docblock yet.

### sjeGsExecLoadImage

```c
int sjeGsExecLoadImage(void *packet, void *data);
```

No docblock yet.

### emLoadTexture

```c
void emLoadTexture(int id, char *name, void *params);
```

No docblock yet.

### emLoadTextureAddr

```c
void emLoadTextureAddr(int a0, int a1, int *outid);
```

No docblock yet.

### emLoadTextureNum

```c
void emLoadTextureNum(int num, u8 *tex, int *outid);
```

No docblock yet.

### emLoadTextureName

```c
void emLoadTextureName(char *name, void *tex, int *outid);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
