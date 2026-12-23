<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../view/view.md) | [Up](../../Home.md) | Next

# window

Source: `src/window/window.c`

## Data

### struct Window

```c
struct Window
```

No docblock yet.

### struct DmaTag

```c
struct DmaTag
```

No docblock yet.

## Functions

### windowMake

```c
void windowMake(void);
```

Sets the screen window to the full screen size. The EU build uses the PAL height.

### windowRestart

```c
void windowRestart(void);
```

Resets the active window to the full screen window.

### windowReset

```c
void windowReset(void);
```

Resets the window module, the same as a restart.

### windowEnd

```c
void windowEnd(void);
```

Ends the window module. Does nothing.

### windowSet

```c
void windowSet(int x0, int y0, int x1, int y1);
```

Sets the active window from screen corners and derives the width, height, center and scales.

Parameters:

- `x0`: Left edge.
- `y0`: Top edge.
- `x1`: Right edge.
- `y1`: Bottom edge.

### windowSave

```c
void windowSave(void);
```

Saves the active window.

### windowSwitch

```c
void windowSwitch(void);
```

Swaps the active window with the saved one.

### windowTick

```c
void windowTick(void);
```

Ticks the window module. Does nothing.

### windowGfx

```c
void windowGfx(void);
```

Queues the display list packet that sets the window clip and center.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
