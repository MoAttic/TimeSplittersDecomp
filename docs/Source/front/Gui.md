<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Frontred) | [Up](Home) | [Next](Loading)

# Gui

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

No docblock yet.

### guiPreload

```c
void guiPreload(void);
```

No docblock yet.

### guiRestart

```c
void guiRestart(void);
```

No docblock yet.

### guiReset

```c
void guiReset(void);
```

No docblock yet.

### guiDrawButton

```c
void guiDrawButton(int x, int y, int idx, int lit);
```

No docblock yet.

### guiGetImageWidth

```c
int guiGetImageWidth(int idx);
```

No docblock yet.

### guiGetImageHeight

```c
int guiGetImageHeight(int idx);
```

No docblock yet.

### guiDrawImage

```c
void guiDrawImage(int idx, float x, float y, unsigned int col);
```

No docblock yet.

### hsv2col

```c
unsigned int hsv2col(float h, float s, float v);
```

No docblock yet.

### guiHGradient

```c
void guiHGradient(int x1, int y1, int x2, int y2, unsigned int col, int a1, int a2);
```

No docblock yet.

### guiVGradient

```c
void guiVGradient(int x1, int y1, int x2, int y2, unsigned int col, int a1, int a2);
```

No docblock yet.

### guiTriGradient

```c
void guiTriGradient(int x1, int y1, int x2, int y2, unsigned int col, int a1, int a2);
```

No docblock yet.

### guiDrawFormattedText

```c
void guiDrawFormattedText(unsigned char *text, int unused, int y, int font, unsigned int col1, unsigned int col2);
```

No docblock yet.

### guiDrawBox

```c
void guiDrawBox(int x1, int y1, int x2, int y2, unsigned int col, unsigned int fillcol);
```

No docblock yet.

### guiLoadingGfx

```c
void guiLoadingGfx(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
