<!-- cakeunbake:generated, do not edit by hand -->

[Prev](screendump.md) | [Up](../../Home.md) | [Next](trig.md)

# timer

Source: `src/util/timer.c`

## Data

None.

## Functions

### timeMake

```c
void timeMake(void);
```

Starts the hardware timer 0 and clears its count.

### timeTickRetrace

```c
void timeTickRetrace(void);
```

Counts one vertical retrace and updates the frame number.

### timeGet

```c
float timeGet(void);
```

Reads the elapsed time from the hardware timer.

Returns: The time.

### timeTickStart

```c
void timeTickStart(void);
```

Starts the timing of a game tick and computes how many frames passed.

### timePause

```c
void timePause(int p);
```

Pauses or resumes the game clock.

Parameters:

- `p`: Nonzero to pause.

### timeGetPause

```c
int timeGetPause(void);
```

Tells whether the game clock is paused.

Returns: Nonzero when paused.

### timeTickEnd

```c
void timeTickEnd(void);
```

Records the time the tick ended.

### gameAssertFail

```c
void gameAssertFail(void);
```

Handler for a failed assertion. Does nothing in this build.

---

## Related

- Uses: [ps2regs](../../include/ps2regs.md)
- Used By: none
- Related Blobs: none
