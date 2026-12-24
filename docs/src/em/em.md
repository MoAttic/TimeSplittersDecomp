<!-- cakeunbake:generated, do not edit by hand -->

[Prev](dl.md) | [Up](../../Home.md) | [Next](image.md)

# em

Source: `src/em/em.c`

## Data

None.

## Functions

### emResetTexBuffer

```c
void emResetTexBuffer(int idx);
```

Forgets every texture held by a texture buffer.

Behavior:

- Zeroes the texture records, page map and slot flags and restarts slot allocation at maxtex-1, counting down. The texids cache is not touched.

Parameters:

- `idx`: texture buffer index, 0 to 4; not range checked

### emCreateTexBuffer

```c
void emCreateTexBuffer(int idx, int start, int count, int maxtex);
```

Pointer hazard: The allocations are not checked.

Defines a texture buffer over a range of GS pages and allocates its records.

Behavior:

- Stores the range, allocates a 128 byte draw packet and a 40 byte record per texture, then resets the buffer.

Parameters:

- `idx`: texture buffer index, 0 to 4
- `start`: first GS page
- `count`: number of pages
- `maxtex`: number of texture slots

### emSelectTexBuffer

```c
void emSelectTexBuffer(int idx);
```

Chooses the texture buffer that loads and draws use.

Behavior:

- Sets thistexbuf.

Parameters:

- `idx`: texture buffer index, 0 to 4; not range checked

### emRestart

```c
void emRestart(void);
```

Returns texture selection to the main buffer for a restart.

Behavior:

- Selects texture buffer 0; loaded textures are kept.

### emReset

```c
void emReset(void);
```

Rebuilds the texture buffers for a new level.

Behavior:

- Marks 5000 texture numbers as unloaded, creates five buffers on level 102 or one large buffer otherwise, and selects buffer 0.

### emPrintStats

```c
void emPrintStats(void);
```

Counts used texture pages, as the remains of a debug printout.

Behavior:

- Counts palette pages up and pixel pages down over the current buffer into a local that is discarded; no side effects.

### emGetNextPos

```c
int emGetNextPos(int *tex, int palette, int unused);
```

Pointer hazard: A texture spanning several pages does not check that the following pages are free or inside the buffer.

Allocates GS memory for a texture level or palette in the current buffer.

Behavior:

- Marks page slots used. A palette shares a palette page holding up to 8; pixel data reuses a page of the same size class or takes an empty one.

Parameters:

- `tex`: texture record as words; receives the address in word 4, or the palette address in word 6
- `palette`: non-zero to place a palette, zero to place the pixels
- `unused`: ignored

Returns: 1 when placed or when the size is unsupported (address 0), 0 when no page is free

### gsBufferWidth

```c
int gsBufferWidth(int *tex);
```

Gets the GS buffer width for a texture level.

Behavior:

- Divides a stride above 64 pixels by 64, else picks a minimum width.

Parameters:

- `tex`: texture record as words; word 1 is the row stride in pixels

Returns: the width in 64 pixel units; 2 for a small paletted texture, else at least 1

### sjeGsExecLoadImage

```c
int sjeGsExecLoadImage(void *packet, void *data);
```

Uploads an image to GS memory through DMA channel 2.

Behavior:

- Waits for the channel, sends the 6 quadword load packet, waits again and starts the pixel transfer without waiting for it to end.

Parameters:

- `packet`: image load packet; its pixel quadword count is read from it
- `data`: pixel data to upload

Returns: 0 once the pixel transfer has started, -1 on timeout

Note: Both waits share one limit of about 100000 polls; a timeout prints a message.

### emLoadTexture

```c
void emLoadTexture(int id, char *name, void *params);
```

Pointer hazard: `id` and the mip count are not range checked.

Loads a texture into a slot of the current buffer and prepares its draw packet.

Behavior:

- Decodes the image, allocates and uploads each mip level and the palette under gsavail_sid, then builds the slot's filter, texture, mipmap and clamp register packet.

Parameters:

- `id`: slot index in the current buffer
- `name`: file path, or the image data when loading from memory
- `params`: option words, or null: word 1 clamp s, word 2 clamp t, word 3 flags (0x10000000 from memory, 0x20000000 nearest filtering)

Note: Levels that do not fit are dropped. A level whose stride is not a multiple of 8 or height not of 4 is counted but not uploaded.
Note: US 1.1 records the current step of each upload in li1 (mip levels) and li2 (palette).

### emLoadTextureAddr

```c
void emLoadTextureAddr(int name, int texData, int *outid);
```

Pointer hazard: Running out of slots is not detected.

Loads a texture into the next slot, taking its pointers as integers.

Behavior:

- Takes the next slot of the current buffer and calls emLoadTexture.

Parameters:

- `name`: address of the file path or image data
- `texData`: address of the option words, or 0
- `outid`: receives the slot

### emLoadTextureNum

```c
void emLoadTextureNum(int num, u8 *tex, int *outid);
```

Pointer hazard: Running out of slots is not detected.

Loads a numbered game texture once and returns its slot.

Behavior:

- On first use records option byte 12 as the slot flags, takes a slot, caches it in texids and loads `host0:textures/NNNN.qpm`; later calls only return the cached slot.

Parameters:

- `num`: texture number, below 5000; not range checked
- `tex`: option bytes as for emLoadTexture; MUST NOT be null on a first load
- `outid`: receives the slot; may be null

Note: The cache does not record which buffer holds the slot.

### emLoadTextureName

```c
void emLoadTextureName(char *name, void *tex, int *outid);
```

Pointer hazard: Running out of slots is not detected.

Loads a texture by file path into the next slot.

Behavior:

- Takes the next slot of the current buffer and calls emLoadTexture; nothing is cached.

Parameters:

- `name`: file path, or image data when the options ask for a memory load
- `tex`: option words, or null
- `outid`: receives the slot

---

## Related

- Uses: [em_layout](../../include/em_layout.md), [ps2regs](../../include/ps2regs.md)
- Used By: none
- Related Blobs: none
