<!-- cakeunbake:generated, do not edit by hand -->

[Prev](em.md) | [Up](../../Home.md) | [Next](../enemy/enemy.md)

# image

Source: `src/em/image.c`

## Data

### struct RGBHeader

```c
struct RGBHeader
```

No docblock yet.

### struct Image

```c
struct Image
```

No docblock yet.

## Functions

### MakeCSM1Palette

```c
void MakeCSM1Palette(unsigned int *src, unsigned int *dst);
```

Reorders a 256 color palette into the CSM1 layout by swapping the middle two groups of eight colors in each block.

Parameters:

- `src`: Source palette.
- `dst`: Destination palette.

### FindRawData

```c
unsigned char *FindRawData(unsigned char *p);
```

Skips the text header of an image after three newlines.

Parameters:

- `p`: Start of the header.

Returns: Pointer to the first raw data byte, or the end of the first 32 bytes when fewer lines are found.

### OpenXPM

```c
void OpenXPM(char *filename, Image *img, int fmt);
```

Parses a text header image and copies its pixels into the download buffer. Palette images get a CSM1 palette and mip images are padded per level.

Parameters:

- `filename`: File name. Not used.
- `img`: Image record to fill.
- `fmt`: Format code from GetFormat, 2 and 4 for plain, 5 for 8 bit paletted, 6 for mipped and 7 for mipped paletted.

Note: Quirk: an empty asm statement clobbers saved registers to match the original codegen.

### RGBGetRow

```c
void RGBGetRow(RGBHeader *hdr, unsigned char *dst, int y, int z);
```

Reads one row of one channel from an SGI image. Run length rows are decoded and plain rows are copied.

Parameters:

- `hdr`: Parsed image header.
- `dst`: Receives the row bytes.
- `y`: Row number.
- `z`: Channel number.

### OpenRGB

```c
void OpenRGB(char *filename, Image *img);
```

Parses an SGI image and converts it to 4 byte pixels in the download buffer. Rows are padded to a power of two width.

Parameters:

- `filename`: File name. Not used.
- `img`: Image record to fill.

Note: Quirk: exits when allocation fails or the result would exceed 64 KiB.

### GetFormat

```c
int GetFormat(unsigned short *hdr);
```

Identifies an image format from its first 16 bits.

Parameters:

- `hdr`: Start of the file.

Returns: 1 for SGI, 2 to 7 for the text header formats and 0 when unknown.

### ImageGetDetails

```c
int ImageGetDetails(char *filename);
```

Loads an image file into the scratch buffer and identifies its format.

Parameters:

- `filename`: File name.

Returns: Format code from GetFormat.

### ImageLoad

```c
void ImageLoad(char *filename, Image *img);
```

Loads an image file and decodes it into the download buffer. Exits on an unknown format.

Parameters:

- `filename`: File name.
- `img`: Image record to fill.

### ImageGetDetailsFromMem

```c
int ImageGetDetailsFromMem(void *data);
```

Copies an image from memory into the scratch buffer and identifies its format.

Parameters:

- `data`: Image data in memory.

Returns: Format code from GetFormat.

### ImageLoadFromMem

```c
void ImageLoadFromMem(void *data, Image *img);
```

Decodes an image held in memory into the download buffer. Exits on an unknown format.

Parameters:

- `data`: Image data in memory.
- `img`: Image record to fill.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
