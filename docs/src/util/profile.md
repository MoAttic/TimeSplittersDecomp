<!-- cakeunbake:generated, do not edit by hand -->

[Prev](misc.md) | [Up](../../Home.md) | [Next](quaternion.md)

# profile

Source: `src/util/profile.c`

## Data

### struct Profile

```c
struct Profile
```

One slot of the frame time profiler.

Behavior:

- profdata holds 20 slots. profileStart sets one up, profileTimeStart and profileTimeEnd add up the time of a span and profileTick clears the totals.

Invariants:

- `active` is nonzero while the slot is in use.
- `timing` is 1 between profileTimeStart and profileTimeEnd, else 0.
- `time` is the accumulated time in frames. While timing it holds the total minus the start time.
- `startTime` is the word at byte 12. This unit does not access it, and its name is inferred from its place before `endTime`.
- `endTime` is the word at byte 16. This unit does not access it.
- `name` is the label of the slot. The pointer is kept, so the string MUST outlive the slot.
- `col` is the bar color given to profileStart.

## Functions

### profileMake

```c
void profileMake(void);
```

Holds the place of profiler setup.

Behavior:

- Does nothing.

### profileRestart

```c
void profileRestart(void);
```

Clears all profile slots.

Behavior:

- Marks the 20 slots inactive and drops their names.

### profileReset

```c
void profileReset(void);
```

Resets the profiler.

Behavior:

- Calls profileRestart.

### profileTick

```c
void profileTick(void);
```

Zeroes the accumulated time of each active slot for a new tick.

Behavior:

- Writes 0 to the time of every active slot among the 20.

### profileSimpleTimeBar

```c
void profileSimpleTimeBar(int x, int y, unsigned int col, float a, float b);
```

Draws one time bar on a two frame scale with a marker.

Behavior:

- Draws tick marks every 0.1 units and posts at 0, 1 and 2, then a bar from 0 to a, and a marker at b when a is less than b. One unit is 240 pixels.

Parameters:

- `x`: Left edge of the scale in pixels.
- `y`: Top edge in pixels.
- `col`: Bar color.
- `a`: Length of the bar in frames, capped at 2.
- `b`: Marker time in frames. It is not capped.

### profileGfx

```c
void profileGfx(void);
```

Holds the place of the profiler display.

Behavior:

- Does nothing.

### profileEnd

```c
void profileEnd(void);
```

Holds the place of profiler shutdown.

Behavior:

- Does nothing.

### profileStartTiming

```c
void profileStartTiming(void);
```

Holds the place of starting the timing hardware.

Behavior:

- Does nothing.

### profileStopTiming

```c
void profileStopTiming(void);
```

Holds the place of stopping the timing hardware.

Behavior:

- Does nothing.

### profileTimeGet

```c
float profileTimeGet(void);
```

Reads the profiler clock.

Behavior:

- Calls timeGet.

Returns: The current time in frames.

### profileStart

```c
void profileStart(int n, const char *name, unsigned int col);
```

Sets up a profile slot with a label and color.

Behavior:

- Marks the slot active and not timing, zeroes its time and stores the name and color.

Parameters:

- `n`: Slot index, 0 through 19. It is not checked.
- `name`: Label. The pointer is kept, not copied.
- `col`: Bar color.

### profileFinish

```c
void profileFinish(int n);
```

Retires a profile slot.

Behavior:

- Marks the slot inactive.

Parameters:

- `n`: Slot index, 0 through 19.

### profileTimeStart

```c
void profileTimeStart(int n);
```

Starts timing into a profile slot.

Behavior:

- Raises the count of timing slots, activates an inactive slot as "untitled", and subtracts the current time from its total.

Parameters:

- `n`: Slot index, 0 through 19. Each call MUST be matched by profileTimeEnd on the same slot.

### profileTimeEnd

```c
void profileTimeEnd(int n);
```

Stops timing into a profile slot.

Behavior:

- Lowers the count of timing slots and adds the current time to the total, adding 128 frames when the timer wrapped and left it negative.

Parameters:

- `n`: Slot index, 0 through 19, started with profileTimeStart.

### profileTimeBar

```c
void profileTimeBar(int x, int y, unsigned int col, float a, float b);
```

Draws a bar for one timed span on a two frame scale.

Behavior:

- Draws tick marks every 0.1 units and posts at 0, 1 and 2, then a bar from a to b. One unit is 240 pixels.

Parameters:

- `x`: Left edge of the scale in pixels.
- `y`: Top edge in pixels.
- `col`: Bar color.
- `a`: Start time in frames, capped at 2.
- `b`: End time in frames, capped at 2.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
