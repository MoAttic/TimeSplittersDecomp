<!-- cakeunbake:generated, do not edit by hand -->

[Prev](textbox.md) | [Up](../../Home.md) | [Next](../fx/blastring.md)

# zoombox

Source: `src/front/zoombox.c`

## Data

None.

## Functions

### zoomboxPreload

```c
void zoomboxPreload(void);
```

Makes the frame art of the zoom boxes part of the level preload.

Behavior:

- Queues the texture `mm_edge.qpm` with the preload system.

### zoomboxReset

```c
void zoomboxReset(void);
```

Pointer hazard: The lookup result is not checked. `zoomboxPreload` and the preload pass MUST have run first.

Binds the zoom box frame to the texture slot it was loaded into.

Behavior:

- Looks up the preloaded frame texture by name and stores its slot for `zoomboxDraw`.

### zoomboxDraw

```c
void zoomboxDraw(int x0, int y0, int x1, int y1, int fill, int col);
```

Draws the rounded window frame used behind menus and message boxes.

Behavior:

- Grows the rectangle by 8 pixels left and right and 4 pixels top and bottom. It fills the original rectangle when `fill` is non zero, then queues eight textured corner and edge pieces in `col`.

Parameters:

- `x0`: Left edge of the content area in screen pixels.
- `y0`: Top edge of the content area in screen pixels.
- `x1`: Right edge of the content area in screen pixels.
- `y1`: Bottom edge of the content area in screen pixels.
- `fill`: RGBA color of the interior, red in the top byte, or 0 to leave it unfilled.
- `col`: RGBA color that modulates the frame texture.

Note: The frame extends outside the given rectangle, so callers SHOULD leave that margin free.

### zoomboxInit

```c
void zoomboxInit(int idx, Rect *rect, int fill);
```

Begins the grow-from-center animation of a zoom box.

Behavior:

- Stores the target rectangle and fill color in the box and arms a 10 step timer. The drawn position and size are not updated until `zoomboxTick` runs.

Parameters:

- `idx`: Zoom box slot, 0 to 3.
- `rect`: Target rectangle in screen pixels. It is copied, so the caller keeps ownership.
- `fill`: RGBA fill color passed to `zoomboxDraw`, or 0 for none.

Note: The caller SHOULD call `zoomboxTick` before the first `zoomboxGfx`.

### zoomboxSet

```c
void zoomboxSet(int idx, Rect *rect, int fill);
```

Shows a zoom box at full size without any animation.

Behavior:

- Stores the rectangle and fill color, sets the drawn position and the inclusive width and height, and clears the timer.

Parameters:

- `idx`: Zoom box slot, 0 to 3.
- `rect`: Rectangle in screen pixels, with inclusive right and bottom edges. It is copied.
- `fill`: RGBA fill color passed to `zoomboxDraw`, or 0 for none.

### zoomboxTick

```c
void zoomboxTick(int idx);
```

Advances a zoom box one frame toward its target rectangle.

Behavior:

- Centers the box on the target rectangle and scales it by 10 percent steps while the timer runs, from one tenth of the target size up to the full size, then counts the timer down.

Parameters:

- `idx`: Zoom box slot, 0 to 3. The box MUST have been set up by `zoomboxInit` or `zoomboxSet`.

Note: The width and height computed here are one pixel smaller than the ones `zoomboxSet` stores, so a box set at once shrinks by a pixel if it is later ticked.

### zoomboxGfx

```c
void zoomboxGfx(int n);
```

Draws a zoom box as its animation currently stands.

Behavior:

- Calls `zoomboxDraw` with the current position, size and fill color of the slot and an untinted frame color.

Parameters:

- `n`: Zoom box slot, 0 to 3.

---

## Related

- Uses: [zoombox_layout](../../include/zoombox_layout.md)
- Used By: none
- Related Blobs: none
