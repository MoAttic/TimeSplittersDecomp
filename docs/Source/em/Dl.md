<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Chr) | [Up](Home) | [Next](Em)

# Dl

Source: `src/em/dl.c`

## Data

### struct DmaTag

```c
struct DmaTag
```

No docblock yet.

### struct TexBufEntry

```c
struct TexBufEntry
```

No docblock yet.

### struct TexBuf

```c
struct TexBuf
```

No docblock yet.

### struct ClipTagVif

```c
struct ClipTagVif
```

No docblock yet.

### struct BlendVif

```c
struct BlendVif
```

No docblock yet.

### struct DlGsFrame

```c
struct DlGsFrame
```

No docblock yet.

## Functions

### dlFinish

```c
void dlFinish(void);
```

No docblock yet.

### dlSelectTextureKick

```c
void dlSelectTextureKick(int idx);
```

No docblock yet.

### dlLoadTexture

```c
void dlLoadTexture(int base, int stride, int format, int width, int height, void *data);
```

No docblock yet.

### dlSetClipTag

```c
void dlSetClipTag(int id);
```

No docblock yet.

### dlSetZB

```c
int dlSetZB(int mode);
```

No docblock yet.

### dlLabel

```c
void dlLabel(u32 label);
```

No docblock yet.

### dlSetDitherMatrix

```c
int dlSetDitherMatrix(int mode);
```

No docblock yet.

### dlSetFixedRGBA

```c
void dlSetFixedRGBA(u32 rgba);
```

No docblock yet.

### dlSetBlend

```c
int dlSetBlend(int mode);
```

No docblock yet.

### dlSetClip

```c
void dlSetClip(int x1, int y1, int x2, int y2);
```

No docblock yet.

### dlClearFB

```c
void dlClearFB(int x1, int y1, int x2, int y2, int rgba);
```

No docblock yet.

### dlSetFBMSK

```c
void dlSetFBMSK(int fbmsk);
```

No docblock yet.

### dlFillRectangle

```c
void dlFillRectangle(int x1, int y1, int x2, int y2, int rgba);
```

No docblock yet.

### dlFillRectangleFloat

```c
void dlFillRectangleFloat(int rgba, float x1, float y1, float x2, float y2);
```

No docblock yet.

### dlDrawPoint

```c
void dlDrawPoint(int x, int y, int rgba);
```

No docblock yet.

### dlDrawLine

```c
void dlDrawLine(int x1, int y1, int x2, int y2, int rgba);
```

No docblock yet.

### dlDrawTriangleStrip

```c
void dlDrawTriangleStrip(int *v, int count, int textured);
```

No docblock yet.

### dlTextureRectangle

```c
void dlTextureRectangle(int x1, int y1, int x2, int y2, int u1, int v1, int u2, int v2, int col);
```

No docblock yet.

### dlTextureRectangleFloat

```c
void dlTextureRectangleFloat(float x1, float y1, float x2, float y2, int u1, int v1, int u2, int v2, int col);
```

No docblock yet.

### dlPushDmaTag

```c
void dlPushDmaTag(DmaTag *tag);
```

No docblock yet.

### dlPopDmaTag

```c
void dlPopDmaTag(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
