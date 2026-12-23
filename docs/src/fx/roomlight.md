<!-- cakeunbake:generated, do not edit by hand -->

[Prev](particle.md) | [Up](../../Home.md) | [Next](specialfx.md)

# roomlight

Source: `src/fx/roomlight.c`

## Data

### struct RoomLight

```c
struct RoomLight
```

No docblock yet.

### struct RoomLightInitial

```c
struct RoomLightInitial
```

No docblock yet.

### struct Override

```c
struct Override
```

No docblock yet.

### struct LightPart

```c
struct LightPart
```

No docblock yet.

## Functions

### roomlightRestart

```c
void roomlightRestart(void);
```

Restarts the room light system and clears every light.

### roomlightReset

```c
void roomlightReset(void);
```

Resets the room light system for a new level.

### roomlightEnd

```c
void roomlightEnd(void);
```

Ends the room light system.

### vtxlistcolour

```c
void vtxlistcolour(unsigned *src, unsigned *dst, int count, unsigned col, unsigned fac);
```

Tints a vertex colour list by a colour and a factor.

Parameters:

- `src`: Source colours.
- `dst`: Destination colours.
- `count`: Number of colours.
- `col`: Tint colour.
- `fac`: Blend factor.

### obInstLight

```c
void obInstLight(void *object, RoomLight *light);
```

Applies a room light to an object instance.

Parameters:

- `object`: Object instance.
- `light`: Light to apply.

### roomlightGetRoomColourIntensity

```c
int roomlightGetRoomColourIntensity(int room, unsigned int *col, unsigned int *intensity);
```

Gets the light colour and intensity of a room.

Parameters:

- `room`: Room index.
- `col`: Receives the colour.
- `intensity`: Receives the intensity.

Returns: Nonzero when the room has a light.

Note: Quirk: two build variants exist and share this name.

### roomlightTick

```c
void roomlightTick(void);
```

Ticks every room light each frame. Animates colours by mode and speed.

### roomlightSet

```c
void roomlightSet(int room, int mode, int col1, int col2, float speed, float phase);
```

Sets the light mode of a room.

Parameters:

- `room`: Room index.
- `mode`: Light mode.
- `col1`: First colour.
- `col2`: Second colour.
- `speed`: Animation speed.
- `phase`: Animation phase.

---

## Related

- Uses: [roomlight_layout](../../include/roomlight_layout.md)
- Used By: none
- Related Blobs: none
