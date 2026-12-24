<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../text/text.md) | [Up](../../Home.md) | [Next](../util/crc.md)

# timers

Source: `src/timer/timers.c`

## Data

### struct Timer

```c
struct Timer
```

One scheduled callback.

Behavior:

- timerNew fills a record and timerTick advances it.

## Functions

### timerRestart

```c
void timerRestart(void);
```

Removes every timer.

Behavior:

- Sets numtimers to 0. No callbacks run.

### timerReset

```c
void timerReset(void);
```

Resets the timer module for a new level.

Behavior:

- Calls timerRestart.

### timerNew

```c
int timerNew(int type, int arg, void (*func)(int), float time);
```

Starts a one shot or repeating timer.

Behavior:

- Appends to timers, stamps it with gameframe and converts the time to frames at 60 per second (50 in EU).

Parameters:

- `type`: 0 fires once, 1 repeats.
- `arg`: Argument passed to the callback.
- `func`: Callback run when the timer fires. MUST NOT be null.
- `time`: Delay or period in seconds.

Returns: The timer index, or -1 when all 75 slots are used. The index changes when another timer is released.

Note: The empty asm statement pins register use for the original codegen.

### timerTick

```c
void timerTick(void);
```

Advances the timers and fires the ones that are due.

Behavior:

- Adds the gameframe change since the last tick to each timer and calls the callbacks that are due. A repeating timer keeps its overshoot and fires at most once per tick. Then releases finished one shot timers.

### timerEnd

```c
void timerEnd(void);
```

Ends the timer module.

Behavior:

- Does nothing.

### timerRelease

```c
void timerRelease(int idx);
```

Pointer hazard: idx is not range checked.

Frees a timer slot.

Behavior:

- Copies the last timer into the slot and decrements numtimers.

Parameters:

- `idx`: Timer index, 0 to numtimers minus 1.

---

## Related

- Uses: [include/game](../../include/game.md), [timers_layout](../../include/timers_layout.md)
- Used By: none
- Related Blobs: none
