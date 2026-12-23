<!-- cakeunbake:generated, do not edit by hand -->

[Prev](textbox.md) | [Up](../../Home.md) | [Next](../fx/blastring.md)

# zoombox

Source: `src/front/zoombox.c`

## Data

### struct Rect

```c
struct Rect
```

No docblock yet.

### struct ZoomBox

```c
struct ZoomBox
```

No docblock yet.

## Functions

### zoomboxPreload

```c
void zoomboxPreload(void);
```

Queues the zoom box texture.

### zoomboxReset

```c
void zoomboxReset(void);
```

Looks up the loaded zoom box texture.

### zoomboxDraw

```c
void zoomboxDraw(int x0, int y0, int x1, int y1, int fill, int col);
```

Draws the frame of a zoom box.

Parameters:

- `x0`: Left edge.
- `y0`: Top edge.
- `x1`: Right edge.
- `y1`: Bottom edge.
- `fill`: Packed fill color.
- `col`: Packed frame color.

Note: The frame is drawn 8 pixels wider and 4 pixels taller on each side.

### zoomboxInit

```c
void zoomboxInit(int idx, Rect *rect, int fill);
```

Starts a zoom box animation toward a rectangle.

Parameters:

- `idx`: Zoom box index.
- `rect`: Target rectangle.
- `fill`: Packed fill color.

### zoomboxSet

```c
void zoomboxSet(int idx, Rect *rect, int fill);
```

Places a zoom box at its final rectangle at once.

Parameters:

- `idx`: Zoom box index.
- `rect`: Target rectangle.
- `fill`: Packed fill color.

### zoomboxTick

```c
void zoomboxTick(int idx);
```

Advances the zoom animation of a box.

Parameters:

- `idx`: Zoom box index.

### zoomboxGfx

```c
void zoomboxGfx(int n);
```

Draws a zoom box at its current size.

Parameters:

- `n`: Zoom box index.

---

## Related

- Uses: [zoombox_layout](../../include/zoombox_layout.md)
- Used By: none
- Related Blobs: none
