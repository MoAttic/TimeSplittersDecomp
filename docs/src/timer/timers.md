<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../text/text.md) | [Up](../../Home.md) | [Next](../util/assert.md)

# timers

Source: `src/timer/timers.c`

## Data

### struct Timer

```c
struct Timer
```

No docblock yet.

## Functions

### timerRestart

```c
void timerRestart(void);
```

Clears every timer.

### timerReset

```c
void timerReset(void);
```

Resets the timer module, the same as a restart.

### timerNew

```c
int timerNew(int type, int arg, void (*func)(int), float time);
```

Starts a timer. Quirk: the empty asm statements pin register use for the original codegen.

Parameters:

- `type`: Timer kind.
- `arg`: Argument passed to the callback.
- `func`: Callback run when the timer fires.
- `time`: Delay before the timer fires.

Returns: The timer index, or -1 when all 75 slots are used.

### timerTick

```c
void timerTick(void);
```

Runs the timers by the frames that passed since the last tick and fires the ones that are due.

### timerEnd

```c
void timerEnd(void);
```

Ends the timer module. Does nothing.

### timerRelease

```c
void timerRelease(int idx);
```

Frees a timer by moving the last one into its slot.

Parameters:

- `idx`: Timer index.

---

## Related

- Uses: [include/game](../../include/game.md), [timers_layout](../../include/timers_layout.md)
- Used By: none
- Related Blobs: none
