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

Starts the hardware timer the game measures time with.

Behavior:

- Sets EE timer 1 to count horizontal blanks and clears its count.

### timeTickRetrace

```c
void timeTickRetrace(void);
```

Counts one vertical retrace.

Behavior:

- Adds 1 to framenum. Each time framenum reaches a multiple of 128 it restarts EE timer 1 from 0, so timeGet wraps with that period.

### timeGet

```c
float timeGet(void);
```

Reads the time since the last timer restart, in frames.

Behavior:

- Writes the timer 1 mode and reads its count of horizontal blanks.

Returns: The count divided by the scan lines of one frame: 262.5, or 312.5 in eu.

### timeTickStart

```c
void timeTickStart(void);
```

Starts a game tick by working out how many frames have passed.

Behavior:

- Saves the last tick's start and end times, then sets tickframesi and tickframesf to the elapsed frames held to 1 through 5, adds them to tickframenum and sets updateframesi and updateframesf, which are 0 while paused. The first tick after an unpause counts as 1 frame.

Note: In an iLink game updateframesi is passed to ilinkSetFramesi and then forced to 1.

### timePause

```c
void timePause(int p);
```

Pauses or resumes the game clock.

Behavior:

- A nonzero p sets gamepaused to 1 when it is 0. A zero p on a paused clock sets it to -1, which makes the next timeTickStart count one frame and clear it.

Parameters:

- `p`: Nonzero to pause, 0 to resume.

### timeGetPause

```c
int timeGetPause(void);
```

Tells whether the game clock is paused.

Behavior:

- Reads gamepaused. No side effects.

Returns: 1 when paused, including the pending resume tick, else 0.

### timeTickEnd

```c
void timeTickEnd(void);
```

Records when the work of the tick ended.

Behavior:

- Stores timeGet() in cpuendtime.

### gameAssertFail

```c
void gameAssertFail(void);
```

Stands as the handler for a failed assertion.

Behavior:

- Does nothing.

---

## Related

- Uses: [ps2regs](../../include/ps2regs.md)
- Used By: none
- Related Blobs: none
