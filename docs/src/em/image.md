<!-- cakeunbake:generated, do not edit by hand -->

[Prev](em.md) | [Up](../../Home.md) | [Next](../enemy/enemy.md)

# image

Source: `src/em/image.c`

## Data

None.

## Functions

### makeCsm1Palette

```c
void makeCsm1Palette(unsigned int *src, unsigned int *dst);
```

Reorders a 256 color palette into the GS CSM1 layout.

Behavior:

- Copies every block of 32 colors with its second and third groups of 8 swapped.

Parameters:

- `src`: 256 source colors
- `dst`: receives 256 colors; MUST NOT overlap `src`

### findRawData

```c
unsigned char *findRawData(unsigned char *p);
```

Skips the three line text header of an image.

Behavior:

- Scans forward for the third newline, not past the first 32 bytes of the load buffer.

Parameters:

- `p`: position within those bytes

Returns: the byte after the third newline, or the 32 byte limit when fewer are found

### openXpm

```c
void openXpm(char *filename, Image *img, int fmt);
```

Decodes a text header image into the download buffer.

Behavior:

- Reads size and options, builds a CSM1 palette for paletted forms and copies the pixels, padding rows to a power of two width; mip levels are padded once each and aligned to 128.

Parameters:

- `filename`: ignored
- `img`: receives size, flags, mip count, data and palette pointers
- `fmt`: getImageFormat code 2, 4, 5 (paletted), 6 (mipped) or 7 (mipped paletted); plain forms use 4 bytes per pixel

Note: 256 palette entries are read even when the header lists fewer.

### rgbGetRow

```c
void rgbGetRow(RGBHeader *hdr, unsigned char *dst, int y, int z);
```

Pointer hazard: Encoded run lengths are not checked against the row size.

Reads one channel row of an SGI image from the load buffer.

Behavior:

- Expands a run length encoded row, or copies a stored one.

Parameters:

- `hdr`: parsed header with offset tables and a work buffer
- `dst`: receives the row
- `y`: row number
- `z`: channel number

### openRgb

```c
void openRgb(char *filename, Image *img);
```

Pointer hazard: Assumes 3 or 4 channels; the channel count is not checked.

Decodes an SGI image into 4 byte pixels in the download buffer.

Behavior:

- Parses the header, interleaves the channels, halves alpha or supplies 127 for three channels and pads rows with opaque white to a power of two width.

Parameters:

- `filename`: ignored
- `img`: receives size and data pointer

Note: Exits when an allocation fails or the output would exceed 65536 bytes.

### getImageFormat

```c
int getImageFormat(unsigned short *hdr);
```

Identifies an image format from its first two bytes.

Behavior:

- Reads the header only.

Parameters:

- `hdr`: start of the image

Returns: 1 for SGI, 2 P6, 3 P8, 4 Q6, 5 Q8, 6 M6, 7 M8, or 0 when unknown

### imageGetDetails

```c
int imageGetDetails(char *filename);
```

Pointer hazard: A file larger than 0x10480 bytes runs into the download buffer.

Loads an image file for decoding and identifies its format.

Behavior:

- Loads the whole file into scratchbuffer and places the download buffer 0x10480 bytes above it.

Parameters:

- `filename`: file path

Returns: the getImageFormat code

### imageLoad

```c
void imageLoad(char *filename, Image *img);
```

Loads and decodes an image file.

Behavior:

- Fills the image record and leaves pixels in the shared download buffer, which the next load overwrites.

Parameters:

- `filename`: file path
- `img`: image record to fill

Note: Calls exit(1) on an unknown or P8 file.

### imageGetDetailsFromMem

```c
int imageGetDetailsFromMem(void *data);
```

Stages an in-memory image for decoding and identifies its format.

Behavior:

- Copies a fixed 0x10480 bytes into scratchbuffer and sets the download buffer above it.

Parameters:

- `data`: image data; 0x10480 bytes MUST be readable

Returns: the getImageFormat code

### imageLoadFromMem

```c
void imageLoadFromMem(void *data, Image *img);
```

Decodes an image that is already in memory.

Behavior:

- Fills the image record and leaves pixels in the shared download buffer, which the next load overwrites.

Parameters:

- `data`: image data, staged as by imageGetDetailsFromMem
- `img`: image record to fill

Note: Calls exit(1) on an unknown or P8 image.

---

## Related

- Uses: [game_libc](../../include/game_libc.md), [image_layout](../../include/image_layout.md)
- Used By: none
- Related Blobs: none
