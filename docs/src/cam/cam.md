<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../boss/boss.md) | [Up](../../Home.md) | [Next](../chr/chr.md)

# cam

Source: `src/cam/cam.c`

## Data

None.

## Functions

### camRestart

```c
void camRestart(void);
```

Restarts the camera module.

Behavior:

- Sets cammode to 0.

### camReset

```c
void camReset(void);
```

Resets the camera module for a new level.

Behavior:

- Calls camRestart.

### camEnd

```c
void camEnd(void);
```

Ends the camera module.

Behavior:

- Does nothing.

### camSetMode

```c
void camSetMode(int mode);
```

Sets the camera mode that camTick runs.

Behavior:

- Writes cammode.

Parameters:

- `mode`: 0 or 7 eye view, 1 start chase then 2 chase, 3 no view update, 4 start orbit then 5 orbit, 6 follow behind the target, 8 flexcam view, 9 spin around the player prop. Others act as 0.

### camGetMode

```c
int camGetMode(void);
```

Gets the camera mode.

Behavior:

- Reads cammode.

Returns: The current camera mode.

### camTick

```c
void camTick(void);
```

Pointer hazard: Mode 5 dereferences the player target unchecked, including after propGetNext returns null.

Builds the camera matrices of the current player for this frame.

Behavior:

- Points the player matrices at the buffers for mnum and flips mnum, sets the projection and tanX and tanY, places the camera by cammode, then computes combined and inverse. Modes 1 and 4 advance to 2 and 5. Runs viewTick when the debug joy mode is 2. Mode 5 reads local pad 1.

Note: mnum flips per call, not per frame, so with an even number of calls per frame each player keeps reusing the same buffer.
Note: Mode 5 wraps the orbit angles into 360 to 720 degrees.

---

## Related

- Uses: [cam_layout](../../include/cam_layout.md)
- Used By: none
- Related Blobs: none
