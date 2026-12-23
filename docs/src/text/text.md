<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../sound/streamrpc.md) | [Up](../../Home.md) | [Next](../timer/timers.md)

# text

Source: `src/text/text.c`

## Data

### struct Font

```c
struct Font
```

No docblock yet.

### struct FontChar

```c
struct FontChar
```

No docblock yet.

### struct TextTexBuf

```c
struct TextTexBuf
```

No docblock yet.

### struct FontExtra

```c
struct FontExtra
```

No docblock yet.

### struct CapsInfo

```c
struct CapsInfo
```

No docblock yet.

## Functions

### textPreload

```c
void textPreload(void);
```

Queues the font textures for loading.

Note: The set of fonts depends on the version and skips some fonts on level 104.

### textRestart

```c
void textRestart(void);
```

Binds the loaded font textures to the font table.

### textReset

```c
void textReset(void);
```

Rebuilds the glyph rectangles of the first font once.

### textEnd

```c
void textEnd(void);
```

Empty hook called when the level ends.

### textSelect

```c
int textSelect(int idx);
```

Selects the current font.

Parameters:

- `idx`: Font index.

Returns: Index of the previously selected font.

### GetXOffset

```c
int GetXOffset(const char *s);
```

Gets the kerning adjustment of the font for the first characters of a string.

Parameters:

- `s`: Text to measure.

Returns: Pixel offset to apply.

Note: Characters with the high bit set are mapped through a table of seven bit equivalents outside us-1.1.

### textOutline

```c
void textOutline(int x, int y, const char *s, unsigned int fg, unsigned int outline);
```

Prints text with a four way dark outline under it.

Parameters:

- `x`: Left edge in pixels.
- `y`: Top edge in pixels.
- `s`: Text to print.
- `fg`: Packed fill color.
- `outline`: Packed outline color.

Note: Uses dither matrix 2 while drawing and restores the old one.

### textPrint

```c
void textPrint(int *px, int *py, const char *str, int col);
```

Prints text at a position with the current font and advances the cursor.

Parameters:

- `px`: Cursor x, updated to the end of the text.
- `py`: Cursor y, updated to the final line.
- `str`: Text to print, with embedded control codes.
- `col`: Packed color.

### textWidth

```c
int textWidth(const char *s);
```

Measures the width of a text string in the current font.

Parameters:

- `s`: Text to measure.

Returns: Width in pixels.

### textHeight

```c
int textHeight(const char *s);
```

Measures the height of a text string in the current font.

Parameters:

- `s`: Text to measure.

Returns: Height in pixels.

### textSize

```c
void textSize(int *w, int *h, const char *str);
```

Measures the width and height of a text string in the current font.

Parameters:

- `w`: Receives the width in pixels.
- `h`: Receives the height in pixels.
- `str`: Text to measure.

---

## Related

- Uses: [text_layout](../../include/text_layout.md)
- Used By: none
- Related Blobs: none
