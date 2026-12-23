<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../chr/chr.md) | [Up](../../Home.md) | [Next](em.md)

# dl

Source: `src/em/dl.c`

## Data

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

Appends the end of list packet to the display list. It adds a label style VIF packet and then advances the DMA tag cursor.

### dlSelectTextureKick

```c
void dlSelectTextureKick(int idx);
```

Queues the texture kick packet for a texture slot so the next draws use that texture.

Parameters:

- `idx`: Index into the current texture buffer entries. Negative values are clamped to 0.

### dlLoadTexture

```c
void dlLoadTexture(int base, int stride, int format, int width, int height, void *data);
```

Queues a GIF image upload of texture pixels to GS memory. The packet is built in scratch memory and the pixel data is chained as a second DMA tag.

Parameters:

- `base`: GS texture base address.
- `stride`: Buffer width in 64 pixel units.
- `format`: GS pixel storage format.
- `width`: Image width in pixels.
- `height`: Image height in pixels.
- `data`: Pixel data that is chained to the upload.

Note: Quirk: the packet header stores are kept separate from the DMA address store to match the original codegen.

### dlSetClipTag

```c
void dlSetClipTag(int id);
```

Queues one of the prebuilt clip packets.

Parameters:

- `id`: Index into the clip packet table.

### dlSetZB

```c
int dlSetZB(int mode);
```

Switches the depth buffer mode by queuing a prebuilt packet when the mode changes. A mode of -1 is ignored.

Parameters:

- `mode`: Depth buffer mode index.

Returns: The previous depth buffer mode.

### dlLabel

```c
void dlLabel(u32 label);
```

Queues a marker packet that stores a label value for the GS to see.

Parameters:

- `label`: Label value written into the packet.

### dlSetDitherMatrix

```c
int dlSetDitherMatrix(int mode);
```

Selects one of three prebuilt dither matrix packets when the mode changes. A mode of -1 is ignored.

Parameters:

- `mode`: Dither matrix index from 0 to 2.

Returns: The previous dither mode.

### dlSetFixedRGBA

```c
void dlSetFixedRGBA(u32 rgba);
```

Stores the fixed color used by blend modes that need an alpha constant.

Parameters:

- `rgba`: Packed color value.

### dlSetBlend

```c
int dlSetBlend(int mode);
```

Selects a blend mode when it changes and queues the GS alpha registers for it. A mode of -1 is ignored. Which modes use prebuilt packets differs by version.

Parameters:

- `mode`: Blend mode index.

Returns: The previous blend mode.

### dlSetClip

```c
void dlSetClip(int x1, int y1, int x2, int y2);
```

Queues a scissor rectangle. Coordinates are clamped to the screen, 640 wide and 224 tall, or 256 tall on EU.

Parameters:

- `x1`: Left edge.
- `y1`: Top edge.
- `x2`: Right edge.
- `y2`: Bottom edge.

### dlClearFB

```c
void dlClearFB(int x1, int y1, int x2, int y2, int rgba);
```

Queues a flat colored sprite that clears the frame buffer region.

Parameters:

- `x1`: Left edge.
- `y1`: Top edge.
- `x2`: Right edge.
- `y2`: Bottom edge.
- `rgba`: Packed color. The bytes are reordered for the GS.

### dlSetFBMSK

```c
void dlSetFBMSK(int fbmsk);
```

Queues a write of the GS frame register with a new frame buffer write mask for the buffer being drawn.

Parameters:

- `fbmsk`: Bit mask of frame buffer bits that are protected from writes.

### dlFillRectangle

```c
void dlFillRectangle(int x1, int y1, int x2, int y2, int rgba);
```

Queues a solid color rectangle in screen pixels.

Parameters:

- `x1`: Left edge.
- `y1`: Top edge.
- `x2`: Right edge.
- `y2`: Bottom edge.
- `rgba`: Packed color. The bytes are reordered for the GS.

### dlFillRectangleFloat

```c
void dlFillRectangleFloat(int rgba, float x1, float y1, float x2, float y2);
```

Queues a solid color rectangle with float screen coordinates.

Parameters:

- `rgba`: Packed color.
- `x1`: Left edge.
- `y1`: Top edge.
- `x2`: Right edge.
- `y2`: Bottom edge.

Note: Quirk: the color is the first argument here, unlike dlFillRectangle.

### dlDrawPoint

```c
void dlDrawPoint(int x, int y, int rgba);
```

Queues a single colored point.

Parameters:

- `x`: Screen x in pixels.
- `y`: Screen y in pixels.
- `rgba`: Packed color.

### dlDrawLine

```c
void dlDrawLine(int x1, int y1, int x2, int y2, int rgba);
```

Queues a colored line between two points.

Parameters:

- `x1`: Start x in pixels.
- `y1`: Start y in pixels.
- `x2`: End x in pixels.
- `y2`: End y in pixels.
- `rgba`: Packed color.

### dlDrawTriangleStrip

```c
void dlDrawTriangleStrip(int *v, int count, int textured);
```

Queues a triangle strip built from an array of vertices. Each vertex holds a color, x and y, and also two texture coordinates when textured.

Parameters:

- `v`: Vertex data as 32 bit words.
- `count`: Number of vertices.
- `textured`: Nonzero when each vertex also carries texture coordinates.

Note: Quirk: registers $3, $6 and $16 are pinned to match the original codegen.

### dlTextureRectangle

```c
void dlTextureRectangle(int x1, int y1, int x2, int y2, int texU1, int texV1, int texU2, int texV2, int col);
```

Queues a textured rectangle with integer coordinates. The depth buffer mode is set to 0 for the draw and restored afterward.

Parameters:

- `x1`: Left edge.
- `y1`: Top edge.
- `x2`: Right edge.
- `y2`: Bottom edge.
- `texU1`: Texture u at the first corner.
- `texV1`: Texture v at the first corner.
- `texU2`: Texture u at the second corner.
- `texV2`: Texture v at the second corner.
- `col`: Packed vertex color.

### dlTextureRectangleFloat

```c
void dlTextureRectangleFloat(float x1, float y1, float x2, float y2, int texU1, int texV1, int texU2, int texV2, int col);
```

Queues a textured rectangle with float screen coordinates. The depth buffer mode is set to 0 for the draw and restored afterward.

Parameters:

- `x1`: Left edge.
- `y1`: Top edge.
- `x2`: Right edge.
- `y2`: Bottom edge.
- `texU1`: Texture u at the first corner.
- `texV1`: Texture v at the first corner.
- `texU2`: Texture u at the second corner.
- `texV2`: Texture v at the second corner.
- `col`: Packed vertex color.

### dlPushDmaTag

```c
void dlPushDmaTag(DmaTag *tag);
```

Redirects display list output into another DMA tag list and remembers the current cursor so it can be restored.

Parameters:

- `tag`: New DMA tag cursor.

### dlPopDmaTag

```c
void dlPopDmaTag(void);
```

Ends the redirected list with a return tag and restores the saved DMA tag cursor.

---

## Related

- Uses: [dl_layout](../../include/dl_layout.md)
- Used By: none
- Related Blobs: none
