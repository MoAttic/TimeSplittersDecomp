<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frontred.md) | [Up](../../Home.md) | [Next](loading.md)

# gui

Source: `src/front/gui.c`

## Data

### struct Font

```c
struct Font
```

No docblock yet.

### struct Window

```c
struct Window
```

No docblock yet.

### struct GuiVtx

```c
struct GuiVtx
```

No docblock yet.

### struct TexBuf

```c
struct TexBuf
```

No docblock yet.

## Functions

### guiFlashAlpha

```c
void guiFlashAlpha(void);
```

Updates the pulsing alpha used for flashing items.

### guiPreload

```c
void guiPreload(void);
```

Queues the button textures.

### guiRestart

```c
void guiRestart(void);
```

Looks up the loaded button textures.

### guiReset

```c
void guiReset(void);
```

Resets the gui, which is the same work as a restart.

### guiDrawButton

```c
void guiDrawButton(int x, int y, int idx, int lit);
```

Draws a button icon.

Parameters:

- `x`: Left edge in pixels.
- `y`: Top edge in pixels.
- `idx`: Button image index.
- `lit`: Non zero to draw it lit.

### guiGetImageWidth

```c
int guiGetImageWidth(int idx);
```

Gets the width of a gui image.

Parameters:

- `idx`: Image index.

Returns: Width in pixels.

### guiGetImageHeight

```c
int guiGetImageHeight(int idx);
```

Gets the height of a gui image.

Parameters:

- `idx`: Image index.

Returns: Height in pixels.

### guiDrawImage

```c
void guiDrawImage(int idx, float x, float y, unsigned int col);
```

Draws a gui image at a position.

Parameters:

- `idx`: Image index.
- `x`: Left edge in pixels.
- `y`: Top edge in pixels.
- `col`: Packed color.

### hsv2col

```c
unsigned int hsv2col(float h, float s, float v);
```

Converts a hue, saturation and value to a packed color.

Parameters:

- `h`: Hue.
- `s`: Saturation.
- `v`: Value.

Returns: Packed color.

### guiHGradient

```c
void guiHGradient(int x1, int y1, int x2, int y2, unsigned int col, int alphaA, int alphaB);
```

Fills a rectangle with a horizontal alpha gradient.

Parameters:

- `x1`: Left edge.
- `y1`: Top edge.
- `x2`: Right edge.
- `y2`: Bottom edge.
- `col`: Packed color, its alpha byte is ignored.
- `alphaA`: Alpha at the left edge.
- `alphaB`: Alpha at the right edge.

### guiVGradient

```c
void guiVGradient(int x1, int y1, int x2, int y2, unsigned int col, int alphaA, int alphaB);
```

Fills a rectangle with a vertical alpha gradient.

Parameters:

- `x1`: Left edge.
- `y1`: Top edge.
- `x2`: Right edge.
- `y2`: Bottom edge.
- `col`: Packed color, its alpha byte is ignored.
- `alphaA`: Alpha at the top edge.
- `alphaB`: Alpha at the bottom edge.

### guiTriGradient

```c
void guiTriGradient(int x1, int y1, int x2, int y2, unsigned int col, int alphaA, int alphaB);
```

Fills a rectangle with a diagonal alpha gradient.

Parameters:

- `x1`: Left edge.
- `y1`: Top edge.
- `x2`: Right edge.
- `y2`: Bottom edge.
- `col`: Packed color, its alpha byte is ignored.
- `alphaA`: Alpha at the first corner.
- `alphaB`: Alpha at the opposite corner.

### guiDrawFormattedText

```c
void guiDrawFormattedText(unsigned char *text, int unused, int y, int font, unsigned int col1, unsigned int col2);
```

Prints text lines with control codes for color and centering.

Parameters:

- `text`: Text with control codes.
- `unused`: Unused.
- `y`: Top edge in pixels.
- `font`: Font index.
- `col1`: First packed color.
- `col2`: Second packed color.

### guiDrawBox

```c
void guiDrawBox(int x1, int y1, int x2, int y2, unsigned int col, unsigned int fillcol);
```

Draws a one pixel frame with an optional fill.

Parameters:

- `x1`: Left edge.
- `y1`: Top edge.
- `x2`: Right edge.
- `y2`: Bottom edge.
- `col`: Packed color of the frame.
- `fillcol`: Packed fill color, or 0 for none.

### guiLoadingGfx

```c
void guiLoadingGfx(void);
```

Draws the loading indicator.

---

## Related

- Uses: [mm_files](../../include/mm_files.md), [include/text](../../include/text.md)
- Used By: none
- Related Blobs: none
