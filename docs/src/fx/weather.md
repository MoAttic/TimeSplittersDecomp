<!-- cakeunbake:generated, do not edit by hand -->

[Prev](starfield.md) | [Up](../../Home.md) | [Next](zbtest.md)

# weather

Source: `src/fx/weather.c`

## Data

### struct Weather

```c
struct Weather
```

No docblock yet.

## Functions

### weatherPreload

```c
void weatherPreload(void);
```

Preloads the textures used by weather.

### weatherRestart

```c
void weatherRestart(void);
```

Restarts the weather system.

### weatherReset

```c
void weatherReset(void);
```

Resets the weather system for a new level.

### weatherSet

```c
void weatherSet(void);
```

Sets the weather for the level.

Note: Quirk: two build variants exist and share this name.

### weatherGetWindAtPosition

```c
void weatherGetWindAtPosition(float *pos, int unused, float *out);
```

Gets the wind vector at a position.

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

Note: Quirk: two build variants exist and share this name.

### weatherCalcPositionalTime

```c
float weatherCalcPositionalTime(float *pos);
```

Gets the wind clock offset for a position so gusts reach places at different times.

Parameters:

- `pos`: Position to sample.

Returns: The time offset.

### weatherCalcWindAtTime

```c
void weatherCalcWindAtTime(float *out, float time);
```

Calculates the wind vector for a time.

Parameters:

- `out`: Receives the wind vector.
- `time`: Time to sample.

### weatherGfx

```c
void weatherGfx(void);
```

Draws the weather effect.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
