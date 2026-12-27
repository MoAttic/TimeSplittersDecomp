<!-- cakeunbake:generated, do not edit by hand -->

[Prev](starfield.md) | [Up](../../Home.md) | [Next](zbtest.md)

# weather

Source: `src/fx/weather.c`

## Data

None.

## Functions

### weatherPreload

```c
void weatherPreload(void);
```

Preloads the textures used by weather.

Behavior:

- Does nothing.

### weatherRestart

```c
void weatherRestart(void);
```

Restarts the weather system.

Behavior:

- Zeroes the whole weather state.

### weatherReset

```c
void weatherReset(void);
```

Resets the weather system for a new level.

Behavior:

- Zeroes the whole weather state through weatherRestart.

### weatherSet

```c
void weatherSet(void);
```

Sets the weather for the level.

Behavior:

- Selects the default weather settings and resets the starting wind values.

Note: Quirk: two build variants exist and share this name.

### weatherGetWindAtPosition

```c
void weatherGetWindAtPosition(float *pos, int unused, float *out);
```

Gets the wind vector at a position.

Behavior:

- Writes the wind vector in effect to out.

Parameters:

- `pos`: Position to sample.
- `unused`: Unused argument.
- `out`: Receives the wind vector.

Note: Quirk: two build variants exist and share this name.

### weatherCalcWindStrengthInDir

```c
float weatherCalcWindStrengthInDir(float *pos, int unused, float *dir);
```

Gets how strongly the wind blows along a direction.

Behavior:

- Returns a wind strength for the caller. The US 1.1 build returns the third wind component and ignores dir.

Parameters:

- `pos`: Position to sample.
- `unused`: Unused argument.
- `dir`: Direction to measure along.

Returns: The wind strength along dir.

Note: Quirk: two build variants exist and share this name.

### weatherTick

```c
void weatherTick(void);
```

Ticks the weather each frame.

Behavior:

- Advances the wind by one frame.

Note: Quirk: two build variants exist and share this name.

### weatherCalcPositionalTime

```c
float weatherCalcPositionalTime(float *pos);
```

Gets the wind clock offset for a position so gusts reach places at different times.

Behavior:

- Sums each position axis divided by the gust scale of that axis.

Parameters:

- `pos`: Position to sample.

Returns: The time offset.

### weatherCalcWindAtTime

```c
void weatherCalcWindAtTime(float *out, float time);
```

Calculates the wind vector for a time.

Behavior:

- Writes the gust vector for time to out, with a vertical part of zero.

Parameters:

- `out`: Receives the wind vector.
- `time`: Time to sample.

### weatherGfx

```c
void weatherGfx(void);
```

Draws the weather effect.

Behavior:

- Does nothing.

---

## Related

- Uses: [weather_layout](../../include/weather_layout.md)
- Used By: none
- Related Blobs: none
