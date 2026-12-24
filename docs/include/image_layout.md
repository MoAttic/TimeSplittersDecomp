<!-- cakeunbake:generated, do not edit by hand -->

[Prev](hud_layout.md) | [Up](../Home.md) | [Next](imageproc_layout.md)

# image_layout

Source: `include/image_layout.h`

## Data

### struct RGBHeader

```c
struct RGBHeader
```

Pointer hazard: buffers has 5 slots and openRgb fills zsize + 1 of them without a check; images MUST NOT have more than 4 channels.

Header and decode work area of an SGI image being converted.

Behavior:

- A stack record in openRgb: the first 12 bytes are copied from the file and byte swapped, the rest are temporary tables allocated and freed there.

### struct Image

```c
struct Image
```

Decoded texture image produced by the image loader.

Behavior:

- The caller supplies the record to imageLoad or imageLoadFromMem. Pixel and palette pointers refer to shared static scratch storage, valid only until the next load.

Note: openRgb does not set flags, so an SGI load keeps the value already in the record.

## Functions

None.

---

## Related

- Uses: none
- Used By: [image](../src/em/image.md)
- Related Blobs: none
