<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frontred.md) | [Up](../../Home.md) | [Next](loading.md)

# gui

Source: `src/front/gui.c`

## Data

### struct GuiVtxLocal

```c
struct GuiVtxLocal
```

One vertex of a gradient triangle strip.

Behavior:

- The gradient drawers fill four of these and pass them to `dlDrawTriangleStrip`.

### struct GuiLoadingData

```c
struct GuiLoadingData
```

No docblock yet.

## Functions

### guiFlashAlpha

```c
void guiFlashAlpha(void);
```

Drives the shared pulse that makes selected menu items glow and blink.

Behavior:

- From `tickframenum` it sets `flashalpha` to a triangle wave between 64 and 128 with a period of 128 ticks, and `quickflash` to 128 or 64, switching every 32 ticks.

### guiPreload

```c
void guiPreload(void);
```

Makes the button icons and menu images part of the level preload.

Behavior:

- Builds the file names of 5 button textures and of the numbered cursor images and queues them. Images 25 to 36, counted from 1, are queued only on the map maker level 103.

### guiRestart

```c
void guiRestart(void);
```

Pointer hazard: The lookups are not checked. `guiPreload` and the preload pass MUST have run for the same level.

Binds the queued gui images to their loaded texture slots.

Behavior:

- Fills `texnum_text_gfx` entries 0 to 4 with the button texture slots and `cursortexnum` with the image slots, skipping the map maker only images on other levels.

### guiReset

```c
void guiReset(void);
```

Gives the level reset path the same texture binding as a restart.

Behavior:

- Calls `guiRestart`.

### guiDrawButton

```c
void guiDrawButton(int x, int y, int idx, int lit);
```

Draws a controller button icon next to a prompt.

Behavior:

- Selects the button texture and draws it 24 pixels wide and 11 tall, at full brightness when lit and dim and translucent otherwise.

Parameters:

- `x`: Left edge in screen pixels.
- `y`: Top edge in screen pixels.
- `idx`: Button image index, 0 to 4.
- `lit`: Non zero to draw it lit.

### guiGetImageWidth

```c
int guiGetImageWidth(int idx);
```

Reports how wide a gui image is, for layout.

Behavior:

- Reads the width from the current texture buffer. It has no side effects.

Parameters:

- `idx`: Image index, 0 to 36. Indices 24 to 35 are loaded only on level 103.

Returns: Texture width in pixels.

### guiGetImageHeight

```c
int guiGetImageHeight(int idx);
```

Reports how tall a gui image is, for layout.

Behavior:

- Reads the height from the current texture buffer. It has no side effects.

Parameters:

- `idx`: Image index, 0 to 36. Indices 24 to 35 are loaded only on level 103.

Returns: Texture height in pixels. `guiDrawImage` draws it at half this height.

### guiDrawImage

```c
void guiDrawImage(int idx, float x, float y, unsigned int col);
```

Pointer hazard: Some callers declare this with `col` ahead of `x` and `y`. It works only because floats and integers travel in separate registers.

Draws one of the menu images, such as an arrow, marker or cursor.

Behavior:

- Selects the image texture and queues it at the texture width and half the texture height.

Parameters:

- `idx`: Image index, 0 to 36, loaded on the current level.
- `x`: Left edge in screen pixels.
- `y`: Top edge in screen pixels.
- `col`: Packed color that modulates the texture.

### hsv2col

```c
unsigned int hsv2col(float h, float s, float v);
```

Turns a hue, saturation and value triple into a color that the drawing calls accept.

Behavior:

- Wraps hues of 360 or more into range and converts to RGB with each channel scaled to 0 to 127. It has no side effects.

Parameters:

- `h`: Hue in degrees. It SHOULD NOT be negative.
- `s`: Saturation, 0.0 to 1.0.
- `v`: Value, 0.0 to 1.0.

Returns: RGBA with red in the top byte and alpha 0x80, or 0 when a negative hue falls outside the six sectors.

### guiHGradient

```c
void guiHGradient(int x1, int y1, int x2, int y2, unsigned int col, int alphaA, int alphaB);
```

Draws a highlight bar that fades from side to side.

Behavior:

- Queues a four vertex triangle strip in one color, with the alpha interpolated from the left edge to the right edge.

Parameters:

- `x1`: Left edge in screen pixels.
- `y1`: Top edge in screen pixels.
- `x2`: Right edge in screen pixels.
- `y2`: Bottom edge in screen pixels.
- `col`: RGBA color. Its alpha byte is replaced.
- `alphaA`: Alpha at the `x1` edge, 0 to 255 with 128 opaque.
- `alphaB`: Alpha at the `x2` edge, 0 to 255 with 128 opaque.

### guiVGradient

```c
void guiVGradient(int x1, int y1, int x2, int y2, unsigned int col, int alphaA, int alphaB);
```

Draws a panel that fades from top to bottom.

Behavior:

- Queues a four vertex triangle strip in one color, with the alpha interpolated from the top edge to the bottom edge.

Parameters:

- `x1`: Left edge in screen pixels.
- `y1`: Top edge in screen pixels.
- `x2`: Right edge in screen pixels.
- `y2`: Bottom edge in screen pixels.
- `col`: RGBA color. Its alpha byte is replaced.
- `alphaA`: Alpha at the `y1` edge, 0 to 255 with 128 opaque.
- `alphaB`: Alpha at the `y2` edge, 0 to 255 with 128 opaque.

### guiTriGradient

```c
void guiTriGradient(int x1, int y1, int x2, int y2, unsigned int col, int alphaA, int alphaB);
```

Draws a wedge shaped glow that fades out from one corner.

Behavior:

- Queues a four vertex triangle strip. Corner (`x1`, `y1`) takes `alphaA`, the two adjacent corners take `alphaB`, and the opposite corner is transparent black.

Parameters:

- `x1`: X of the bright corner. It MAY be greater than `x2` to mirror the shape.
- `y1`: Y of the bright corner. It MAY be greater than `y2` to mirror the shape.
- `x2`: X of the far corner.
- `y2`: Y of the far corner.
- `col`: RGBA color. Its alpha byte is replaced.
- `alphaA`: Alpha at the bright corner, 0 to 255 with 128 opaque.
- `alphaB`: Alpha at the two adjacent corners, 0 to 255 with 128 opaque.

### guiDrawFormattedText

```c
void guiDrawFormattedText(unsigned char *text, int unused, int y, int font, unsigned int col1, unsigned int col2);
```

Lays out a multi line message centered on the window.

Behavior:

- Selects `font`, prints each newline separated line outlined and centered on `window.cx`, then restores the old font. A leading `~` switches that line to a fixed teal style. A leading backquote adds half a line of space above it.

Parameters:

- `text`: Message text. It MUST be writable, because each newline is overwritten while its line prints and then restored.
- `unused`: Not read.
- `y`: Top of the first line in screen pixels.
- `font`: Font index for `textSelect`.
- `col1`: RGBA fill color of normal lines.
- `col2`: RGBA outline color of normal lines.

### guiDrawBox

```c
void guiDrawBox(int x1, int y1, int x2, int y2, unsigned int col, unsigned int fillcol);
```

Draws a thin frame, optionally over a solid background.

Behavior:

- Fills the rectangle when `fillcol` is non zero, then queues the four sides in `col`. The left and right sides are 2 pixels wide and the top and bottom are 1 pixel tall.

Parameters:

- `x1`: Left edge in screen pixels.
- `y1`: Top edge in screen pixels.
- `x2`: Right edge, inclusive.
- `y2`: Bottom edge, inclusive.
- `col`: RGBA color of the frame.
- `fillcol`: RGBA color of the background, or 0 for none.

### guiLoadingGfx

```c
void guiLoadingGfx(void);
```

Dims the screen and announces that loading is under way.

Behavior:

- Covers the whole screen with a translucent rectangle and prints the loading word in its center, fixed on US 1.1 and localized text 364 elsewhere. The blend, dither, depth and font settings are restored afterwards.

---

## Related

- Uses: [game_libc](../../include/game_libc.md), [mm_files](../../include/mm_files.md), [include/text](../../include/text.md)
- Used By: none
- Related Blobs: none
