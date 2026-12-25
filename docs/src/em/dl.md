<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../chr/chr.md) | [Up](../../Home.md) | [Next](em.md)

# dl

Source: `src/em/dl.c`

## Data

None.

## Functions

### dlFinish

```c
void dlFinish(void);
```

Queues the GS signal packet that marks the end of the frame's drawing.

Behavior:

- Builds a 48 byte packet writing 0 to the GS SIGNAL register and appends its DMA tag.

### dlSelectTextureKick

```c
void dlSelectTextureKick(int idx);
```

Queues the register setup that makes a loaded texture current.

Behavior:

- Appends the slot's draw packet and the shared texture kick packet to the display list.

Parameters:

- `idx`: slot in the current texture buffer; negative values become 0, no upper check

### dlLoadTexture

```c
void dlLoadTexture(int base, int stride, int format, int width, int height, void *data);
```

Queues an image upload to GS memory inside the display list.

Behavior:

- Builds the transfer register packet in display memory and appends it, followed by a DMA tag for the pixels.

Parameters:

- `base`: GS destination base address
- `stride`: destination buffer width in 64 pixel units
- `format`: GS pixel storage format
- `width`: image width in pixels
- `height`: image height in pixels
- `data`: pixel data; MUST stay valid until the list has been sent

Note: The transfer size is computed at 2 bytes per pixel whatever the format.

### dlSetClipTag

```c
void dlSetClipTag(int id);
```

Queues one of the two prebuilt clip packets.

Behavior:

- Appends a DMA tag for the packet.

Parameters:

- `id`: packet index, 0 or 1; not range checked

### dlSetZB

```c
int dlSetZB(int mode);
```

Changes the depth buffer mode of following draws.

Behavior:

- When the mode differs from the current one, records it and appends its prebuilt packet.

Parameters:

- `mode`: depth mode 0 to 3, or -1 for no change; not range checked

Returns: the previous mode, -1 before the first change

### dlLabel

```c
void dlLabel(u32 label);
```

Queues a label value that the GS records when drawing reaches it.

Behavior:

- Builds a 48 byte packet writing `label` to the GS LABEL register with a zero mask word and appends its DMA tag.

Parameters:

- `label`: value for the ID half of the register

### dlSetDitherMatrix

```c
int dlSetDitherMatrix(int mode);
```

Changes the dither matrix of following draws.

Behavior:

- When the mode differs, records it and appends the matching prebuilt packet.

Parameters:

- `mode`: matrix 0 to 2, or -1 for no change

Returns: the previous mode, -1 before the first change

Note: Another value is recorded but queues nothing.

### dlSetFixedRGBA

```c
void dlSetFixedRGBA(u32 rgba);
```

Stores the constant used by later blend setup.

Behavior:

- Sets fixed_rgba, which dlSetBlend writes into the high word of the alpha register when it builds a packet. Nothing is queued.

Parameters:

- `rgba`: value for the high word; its low byte is the GS fixed alpha

### dlSetBlend

```c
int dlSetBlend(int mode);
```

Pointer hazard: Other values produce a bad packet or tag.

Changes the alpha blend equation of following draws.

Behavior:

- When the mode differs, records it and appends a packet: us-1.1 builds one for modes 1 to 5; other versions use prebuilt ones for 0 to 2 and build 3 and 4.

Parameters:

- `mode`: blend index, or -1 for no change; MUST be 1 to 5 on us-1.1 and 0 to 4 elsewhere

Returns: the previous mode, -1 before the first change

### dlSetClip

```c
void dlSetClip(int x1, int y1, int x2, int y2);
```

Sets the scissor rectangle of following draws.

Behavior:

- Queues a GS scissor register write with x1 and y1 raised to 0 and x2 and y2 limited to the screen: 640 by 224, or by 256 on eu.

Parameters:

- `x1`: left edge in pixels
- `y1`: top edge in pixels
- `x2`: right edge, inclusive
- `y2`: bottom edge, inclusive

### dlClearFB

```c
void dlClearFB(int x1, int y1, int x2, int y2, int rgba);
```

Queues a flat rectangle that also writes depth 0.

Behavior:

- Appends a sprite covering both corners inclusively.

Parameters:

- `x1`: left edge in screen pixels
- `y1`: top edge
- `x2`: right edge, inclusive
- `y2`: bottom edge, inclusive
- `rgba`: color as 0xRRGGBBAA

### dlSetFBMSK

```c
void dlSetFBMSK(int fbmsk);
```

Changes which frame buffer bits following draws may write.

Behavior:

- Queues a FRAME register write copied from the current draw environment with the new mask; the stored environment is not changed.

Parameters:

- `fbmsk`: mask of bits protected from writes

### dlFillRectangle

```c
void dlFillRectangle(int x1, int y1, int x2, int y2, int rgba);
```

Queues a solid rectangle in integer screen pixels.

Behavior:

- Appends a sprite covering both corners inclusively, at the maximum depth value.

Parameters:

- `x1`: left edge
- `y1`: top edge
- `x2`: right edge, inclusive
- `y2`: bottom edge, inclusive
- `rgba`: color as 0xRRGGBBAA

### dlFillRectangleFloat

```c
void dlFillRectangleFloat(int rgba, float x1, float y1, float x2, float y2);
```

Queues a solid rectangle with sub-pixel corners.

Behavior:

- Appends a sprite between the corners at 1/16 pixel precision, at the maximum depth value.

Parameters:

- `rgba`: color as 0xRRGGBBAA
- `x1`: left edge in screen pixels
- `y1`: top edge
- `x2`: right edge
- `y2`: bottom edge

Note: The color comes first here, unlike dlFillRectangle, and no extra pixel is added to the far edge.

### dlDrawPoint

```c
void dlDrawPoint(int x, int y, int rgba);
```

Queues one colored pixel.

Behavior:

- Appends a point primitive at the maximum depth value.

Parameters:

- `x`: screen x in pixels
- `y`: screen y in pixels
- `rgba`: color as 0xRRGGBBAA

### dlDrawLine

```c
void dlDrawLine(int x1, int y1, int x2, int y2, int rgba);
```

Queues a single-color line.

Behavior:

- Appends a line primitive at the maximum depth value.

Parameters:

- `x1`: start x in screen pixels
- `y1`: start y
- `x2`: end x
- `y2`: end y
- `rgba`: color as 0xRRGGBBAA

### dlDrawTriangleStrip

```c
void dlDrawTriangleStrip(int *v, int count, int textured);
```

Pointer hazard: The unpack count is 8 bits, so count*2+1 (count*3+1 textured) MUST NOT exceed 256.

Queues a colored or textured triangle strip.

Behavior:

- Converts the vertex array into one display list packet at the maximum depth value.

Parameters:

- `v`: per vertex integers: color 0xRRGGBBAA, screen x, screen y, then u and v in 1/16 texels when textured
- `count`: number of vertices
- `textured`: non-zero when vertices carry u and v

Note: n holds the vertex data word count while the header is built, then the vertex index. The register pin on tag keeps the unpack code's registers; without it the two are swapped.

### dlTextureRectangle

```c
void dlTextureRectangle(int x1, int y1, int x2, int y2, int texU1, int texV1, int texU2, int texV2, int col);
```

Queues a textured rectangle in integer screen pixels.

Behavior:

- Sets depth mode 0, appends the rectangle between the prebuilt begin and end packets, then restores the previous mode. Uses the current texture.

Parameters:

- `x1`: left edge
- `y1`: top edge
- `x2`: right edge
- `y2`: bottom edge
- `texU1`: u at the first corner in 1/16 texels; 8 is added
- `texV1`: v at the first corner in 1/16 texels; 8 is added
- `texU2`: u at the second corner
- `texV2`: v at the second corner
- `col`: vertex color as 0xRRGGBBAA

### dlTextureRectangleFloat

```c
void dlTextureRectangleFloat(float x1, float y1, float x2, float y2, int texU1, int texV1, int texU2, int texV2, int col);
```

Queues a textured rectangle with sub-pixel corners.

Behavior:

- Sets depth mode 0, appends the rectangle between the prebuilt begin and end packets, then restores the previous mode. Uses the current texture.

Parameters:

- `x1`: left edge in screen pixels
- `y1`: top edge
- `x2`: right edge
- `y2`: bottom edge
- `texU1`: u at the first corner in 1/16 texels; 8 is added
- `texV1`: v at the first corner in 1/16 texels; 8 is added
- `texU2`: u at the second corner
- `texV2`: v at the second corner
- `col`: vertex color as 0xRRGGBBAA

### dlPushDmaTag

```c
void dlPushDmaTag(DmaTag *tag);
```

Redirects display list output into another tag list.

Behavior:

- Saves the gfxtag cursor and replaces it.

Parameters:

- `tag`: new DMA tag cursor

Note: Only one level is saved; callers MUST call dlPopDmaTag before pushing again.

### dlPopDmaTag

```c
void dlPopDmaTag(void);
```

Ends a redirected tag list and resumes the main list.

Behavior:

- Appends a DMA return tag to the redirected list and restores the saved cursor.

Note: MUST follow dlPushDmaTag.

---

## Related

- Uses: [dl_layout](../../include/dl_layout.md)
- Used By: none
- Related Blobs: none
