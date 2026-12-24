<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../sound/streamrpc.md) | [Up](../../Home.md) | [Next](../timer/timers.md)

# text

Source: `src/text/text.c`

## Data

### struct FontChar

```c
struct FontChar
```

One glyph record as the drawing and measuring code reads it, after textReset.

Behavior:

- The tables start at the space character. textPrint and textSize only read it.

Invariants:

- The record is 10 bytes.

### struct FontExtra

```c
struct FontExtra
```

Kerning record of one character, indexed like the glyph table.

Behavior:

- getXOffset reads it; the tables are static data.

## Functions

### textPreload

```c
void textPreload(void);
```

Queues the font textures of the level for preloading.

Behavior:

- Calls preloadAddTexName for each font texture file. Loading level 104 skips three fonts in us-1.1 (font09, squarefont, itckabelfont) and two in other versions (font09, itckabelfont).

Note: textRestart binds the same set after preloadExec has run.

### textRestart

```c
void textRestart(void);
```

Pointer hazard: Dereferences the preloadGetTexName results unchecked. textPreload and preloadExec MUST have run first.

Binds the preloaded font textures to the font table and resets the text state.

Behavior:

- Writes the texture slot of each queued font into fonts, clears fontflags and calls textSelect(1). Outside us-1.1 it also sets fontcaps_texnum to the squarefont slot and then points curfont at font 0. Level 104 leaves the fonts that textPreload skipped unbound.

Note: Outside us-1.1 the final curfont write overrides textSelect(1), so font 0 is current.

### textReset

```c
void textReset(void);
```

Converts the glyph tables to width and height form once, then binds the fonts.

Behavior:

- While done is 0, rewrites x2 and y2 of every glyph in all five font tables from inclusive corner coordinates to width and height, then sets done to 1. Always calls textRestart.

### textEnd

```c
void textEnd(void);
```

Ends the text module for a level.

Behavior:

- Does nothing.

### textSelect

```c
int textSelect(int idx);
```

Pointer hazard: idx is not range checked.

Selects the current font.

Behavior:

- Points curfont at the given fonts entry.

Parameters:

- `idx`: Font index, 0 to 4.

Returns: Index of the previously selected font.

### getXOffset

```c
int getXOffset(const char *s);
```

Pointer hazard: us-1.1 does not bounds check the 11 by 11 grid index.

Gets the kerning adjustment for the first character of a string against the second.

Behavior:

- Reads curfont. Returns the per glyph offset of the first character, plus a kerning grid value when the font has a grid and a printable second character follows. Has no side effects.

Parameters:

- `s`: Text at the character to measure. MUST hold at least one byte past a printable first character.

Returns: Pixel offset to add to the glyph width, or 0 for a font without extra data or a character outside 32 to 127.

Note: Outside us-1.1 bytes with the high bit set are first mapped through ascii8to7, and a grid index of 121 or more is ignored.

### textOutline

```c
void textOutline(int x, int y, const char *s, unsigned int fg, unsigned int outline);
```

Prints text with a four way outline under it.

Behavior:

- Calls textPrint four times in the outline color, offset 2 pixels left and right and 1 pixel up and down, then once in the fill color. Sets dither matrix 2 while drawing and restores the old one. Leaves fontflags bits 4 and 8 clear.

Parameters:

- `x`: Left edge in pixels.
- `y`: Top edge in pixels.
- `s`: Text to print.
- `fg`: Packed fill color.
- `outline`: Packed outline color.

Note: fontflags bit 4 suppresses inline icons during the outline passes, so only the fill pass draws them.

### textPrint

```c
void textPrint(int *px, int *py, const char *str, int col);
```

Pointer hazard: The character after a caret MUST be 1 to 9 or a colon, since the icon index is unchecked. Glyph indexes are not range checked, so control bytes (and high bytes in us-1.1) read outside the glyph table.

Prints text at a cursor with the current font and advances the cursor.

Behavior:

- Queues one textured rectangle per glyph. A newline returns to the starting x and moves down one line. A caret followed by a digit draws an inline icon from texnum_text_gfx. Stops at x 640 or the screen height (256 EU, 224 otherwise). Restores the depth and dither modes, and leaves a font or accent texture selected.

Parameters:

- `px`: Cursor x in pixels, updated to the end of the text.
- `py`: Cursor y in pixels, updated to the last line.
- `str`: Text to print. A null pointer prints nothing.
- `col`: Packed color.

Note: fontflags bit 1 halves the size, bit 2 uses fixed pitch, bit 4 hides icons and bit 8 leaves the dither mode alone. Outside us-1.1, bytes with the high bit set draw a base letter through ascii8to7, with an accent overlay when cur_language is nonzero.

### textWidth

```c
int textWidth(const char *s);
```

Measures the width of a string in the current font.

Behavior:

- Calls textSize and discards the height.

Parameters:

- `s`: Text to measure. A null pointer measures 0.

Returns: Width in pixels.

### textHeight

```c
int textHeight(const char *s);
```

Measures the height of a string in the current font.

Behavior:

- Calls textSize and discards the width.

Parameters:

- `s`: Text to measure. A null pointer measures 0.

Returns: Height in pixels.

### textSize

```c
void textSize(int *w, int *h, const char *str);
```

Pointer hazard: The character after a caret indexes texnum_text_gfx unchecked.

Measures the width and height of a string in the current font.

Behavior:

- Walks the text with the metrics of curfont and fontflags and writes the extents to w and h. Handles newlines and caret icons. A backquote lowers the measured bottom of what follows by half a line. Draws nothing.

Parameters:

- `w`: Receives the width in pixels, the widest line less 1.
- `h`: Receives the height in pixels, the lowest glyph or icon bottom.
- `str`: Text to measure. A null or empty string gives 0 by 0.

Note: Spaces are kerned here through getXOffset, while textPrint advances a space by its glyph width alone.

---

## Related

- Uses: [include/text](../../include/text.md), [text_layout](../../include/text_layout.md)
- Used By: none
- Related Blobs: none
