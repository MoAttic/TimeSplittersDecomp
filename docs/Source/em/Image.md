<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Em) | [Up](Home) | [Next](Enemy)

# Image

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

No docblock yet.

### FindRawData

```c
unsigned char *FindRawData(unsigned char *p);
```

No docblock yet.

### OpenXPM

```c
void OpenXPM(char *filename, Image *img, int fmt);
```

No docblock yet.

### RGBGetRow

```c
void RGBGetRow(RGBHeader *hdr, unsigned char *dst, int y, int z);
```

No docblock yet.

### OpenRGB

```c
void OpenRGB(char *filename, Image *img);
```

No docblock yet.

### GetFormat

```c
int GetFormat(unsigned short *hdr);
```

No docblock yet.

### ImageGetDetails

```c
int ImageGetDetails(char *filename);
```

No docblock yet.

### ImageLoad

```c
void ImageLoad(char *filename, Image *img);
```

No docblock yet.

### ImageGetDetailsFromMem

```c
int ImageGetDetailsFromMem(void *data);
```

No docblock yet.

### ImageLoadFromMem

```c
void ImageLoadFromMem(void *data, Image *img);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
