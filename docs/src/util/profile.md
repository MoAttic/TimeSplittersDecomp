<!-- cakeunbake:generated, do not edit by hand -->

[Prev](misc.md) | [Up](../../Home.md) | [Next](quaternion.md)

# profile

Source: `src/util/profile.c`

## Data

### struct Profile

```c
struct Profile
```

No docblock yet.

## Functions

### profileMake

```c
void profileMake(void);
```

Creates the profiler. Does nothing.

### profileRestart

```c
void profileRestart(void);
```

Clears the 20 profile slots.

### profileReset

```c
void profileReset(void);
```

Resets the profiler, the same as a restart.

### profileTick

```c
void profileTick(void);
```

Updates every active profile slot once per tick.

### profileSimpleTimeBar

```c
void profileSimpleTimeBar(int x, int y, unsigned int col, float a, float b);
```

Draws a time bar with a flat color.

Parameters:

- `x`: Left edge.
- `y`: Top edge.
- `col`: Bar color.
- `a`: Time of the bar start.
- `b`: Time of the bar end.

### profileGfx

```c
void profileGfx(void);
```

Draws the profiler display. Does nothing.

### profileEnd

```c
void profileEnd(void);
```

Ends the profiler. Does nothing.

### profileStartTiming

```c
void profileStartTiming(void);
```

Starts the timing hardware. Does nothing.

### profileStopTiming

```c
void profileStopTiming(void);
```

Stops the timing hardware. Does nothing.

### profileTimeGet

```c
float profileTimeGet(void);
```

Reads the current time.

Returns: The time from timeGet.

### profileStart

```c
void profileStart(int n, const char *name, unsigned int col);
```

Activates a profile slot with a name and color.

Parameters:

- `n`: Slot index.
- `name`: Label of the slot.
- `col`: Bar color.

### profileFinish

```c
void profileFinish(int n);
```

Deactivates a profile slot.

Parameters:

- `n`: Slot index.

### profileTimeStart

```c
void profileTimeStart(int n);
```

Starts timing a profile slot, and starts the timer when no slot is timing.

Parameters:

- `n`: Slot index.

### profileTimeEnd

```c
void profileTimeEnd(int n);
```

Stops timing a profile slot.

Parameters:

- `n`: Slot index.

### profileTimeBar

```c
void profileTimeBar(int x, int y, unsigned int col, float a, float b);
```

Draws a time bar for a profile slot.

Parameters:

- `x`: Left edge.
- `y`: Top edge.
- `col`: Bar color.
- `a`: Time of the bar start.
- `b`: Time of the bar end.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
