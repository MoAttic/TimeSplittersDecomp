<!-- cakeunbake:generated, do not edit by hand -->

[Prev](dl.md) | [Up](../../Home.md) | [Next](image.md)

# em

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

Clears the texture records, page map and flags of a texture buffer and resets its id allocator.

Parameters:

- `idx`: Texture buffer index.

### emCreateTexBuffer

```c
void emCreateTexBuffer(int idx, int start, int count, int maxtex);
```

Sets up a texture buffer that covers a range of GS pages and allocates its command and texture record memory.

Parameters:

- `idx`: Texture buffer index.
- `start`: First GS page of the buffer.
- `count`: Number of GS pages.
- `maxtex`: Maximum number of textures.

### emSelectTexBuffer

```c
void emSelectTexBuffer(int idx);
```

Makes a texture buffer the current one.

Parameters:

- `idx`: Texture buffer index.

### emRestart

```c
void emRestart(void);
```

Restarts the module by selecting texture buffer 0.

### emReset

```c
void emReset(void);
```

Clears the texture id table and creates the texture buffers. The level with number 102 uses five small buffers and every other level uses one large buffer.

### emPrintStats

```c
void emPrintStats(void);
```

Counts used texture pages. The printing code is gone, so only the loops remain.

Note: Quirk: inline asm keeps a conditional flag test that matches the original code.

### emGetNextPos

```c
int emGetNextPos(int *tex, int palette, int unused);
```

Finds GS memory for a texture or a palette in the current buffer and writes the address into the texture record.

Parameters:

- `tex`: Texture record as an int array. Index 4 gets the texture address and index 6 gets the palette address.
- `palette`: Nonzero to place a palette, zero to place pixel data.
- `unused`: Not used.

Returns: 1 when a place was found or the size is unsupported, 0 when no page is free.

### GSBufferWidth

```c
int GSBufferWidth(int *tex);
```

Computes the GS buffer width in 64 pixel units for a texture.

Parameters:

- `tex`: Texture record as an int array. Index 1 is the width.

Returns: The buffer width, at least 1 or 2 for small textures with the paletted flag.

### sjeGsExecLoadImage

```c
int sjeGsExecLoadImage(void *packet, void *data);
```

Starts two DMA transfers on channel 2. The first sends the image load packet and the second sends the pixel data. Each wait gives up after about 100000 polls.

Parameters:

- `packet`: Image load packet.
- `data`: Pixel data to upload.

Returns: 0 on success, -1 when the DMA channel times out.

### emLoadTexture

```c
void emLoadTexture(int id, char *name, void *params);
```

Loads a texture file, uploads each mip level and the palette to GS memory and builds the texture command packet for the draw list.

Parameters:

- `id`: Texture slot in the current buffer.
- `name`: File name or memory source of the texture.
- `params`: Option words. Index 1 and 2 are clamp s and t, and index 3 holds flags such as 0x10000000 to load from memory and 0x20000000 for nearest filtering. May be null.

Note: Quirk: register pins and stage markers keep the original codegen.

### emLoadTextureAddr

```c
void emLoadTextureAddr(int name, int texData, int *outid);
```

Loads a texture into the next free slot and returns that slot. The name is passed as an address in an int.

Parameters:

- `name`: Address of the file name.
- `texData`: Address of the option words.
- `outid`: Receives the texture slot.

### emLoadTextureNum

```c
void emLoadTextureNum(int num, u8 *tex, int *outid);
```

Loads a numbered texture from the textures folder unless it is already loaded.

Parameters:

- `num`: Texture number.
- `tex`: Texture option bytes. Byte 12 becomes the slot flags.
- `outid`: Receives the texture slot. May be null.

### emLoadTextureName

```c
void emLoadTextureName(char *name, void *tex, int *outid);
```

Loads a texture by file name into the next free slot.

Parameters:

- `name`: File name of the texture.
- `tex`: Option words.
- `outid`: Receives the texture slot.

---

## Related

- Uses: [em_layout](../../include/em_layout.md), [ps2regs](../../include/ps2regs.md)
- Used By: none
- Related Blobs: none
