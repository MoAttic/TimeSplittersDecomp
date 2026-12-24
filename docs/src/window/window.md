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

## Functions

### windowMake

```c
void windowMake(void);
```

Records the full screen rectangle.

Behavior:

- Writes the screen bounds, center, size and half size fields of window for 640 by 224, or 640 by 256 in the EU build.

### windowRestart

```c
void windowRestart(void);
```

Makes the active window cover the full screen.

Behavior:

- Copies the screen fields of window into the active fields, sets both scales to 1 and clears xwide and ywide. windowMake MUST have run.

### windowReset

```c
void windowReset(void);
```

Resets the window module for a new level.

Behavior:

- Calls windowRestart.

### windowEnd

```c
void windowEnd(void);
```

Ends the window module.

Behavior:

- Does nothing.

### windowSet

```c
void windowSet(int x0, int y0, int x1, int y1);
```

Sets the active window from inclusive screen corners.

Behavior:

- Writes the active bounds, center, size, half size and scale against the screen size, and sets xwide and ywide when there are two or more local players.

Parameters:

- `x0`: Left edge in pixels.
- `y0`: Top edge in pixels.
- `x1`: Right edge in pixels, inclusive.
- `y1`: Bottom edge in pixels, inclusive.

### windowSave

```c
void windowSave(void);
```

Saves the window state.

Behavior:

- Copies window to windowsave.

### windowSwitch

```c
void windowSwitch(void);
```

Swaps the window state with the saved one.

Behavior:

- Exchanges window and windowsave.

### windowTick

```c
void windowTick(void);
```

Ticks the window module.

Behavior:

- Does nothing.

### windowGfx

```c
void windowGfx(void);
```

Queues the VU1 viewport setup for the active window.

Behavior:

- Allocates an 80 byte packet with memdbAlloc and appends a gfxtag for it. The packet uploads the half size and screen center offset of the window with fixed constants and starts a microprogram.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
