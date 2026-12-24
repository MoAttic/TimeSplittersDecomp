<!-- cakeunbake:generated, do not edit by hand -->

[Prev](dtoa_layout.md) | [Up](../Home.md) | [Next](enemy_layout.md)

# em_layout

Source: `include/em_layout.h`

## Data

### struct EmTex

```c
struct EmTex
```

View of a texture record that exposes its format flags byte.

Behavior:

- emGetNextPos and gsBufferWidth cast the int array view of an EmImage to this type.

### struct TexSize

```c
struct TexSize
```

How textures of one size are packed into GS memory pages.

Behavior:

- tsizes is a fixed table of 28 sizes that emGetNextPos searches by exact width and height; an unlisted size gets address 0.

### struct TexPage

```c
struct TexPage
```

Allocation state of one GS memory page inside a texture cache.

Behavior:

- TexCache.map has one per page; emGetNextPos claims room in them and emResetTexBuffer clears them all. A page holds either palettes or pixels of one size.

### struct TexCache

```c
struct TexCache
```

Pointer hazard: Slot allocation does not check that nextid stays at 0 or above.

One texture cache: a range of GS pages with the records and draw packets of the textures loaded into it.

Behavior:

- texbuf holds five and thistexbuf selects the current one. emCreateTexBuffer allocates entries and texs from the level heap; slots are handed out from maxtex - 1 downwards and are only freed by resetting the whole cache.

### struct EmImage

```c
struct EmImage
```

Record of one loaded texture: its size, where it sits in GS memory and the packet that selects it.

Behavior:

- emLoadTexture fills it in a slot of TexCache.texs; imageLoad or imageLoadFromMem writes the size, pixel and palette fields through the matching Image layout. pixels and colors point into image loader buffers that the next load reuses.

## Functions

None.

---

## Related

- Uses: none
- Used By: [bg_layout](bg_layout.md), [frontfx_layout](frontfx_layout.md), [hud_layout](hud_layout.md), [ob_layout](ob_layout.md), [zbtest_layout](zbtest_layout.md), [em](../src/em/em.md)
- Related Blobs: none
