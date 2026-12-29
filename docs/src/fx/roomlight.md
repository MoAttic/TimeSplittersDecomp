<!-- cakeunbake:generated, do not edit by hand -->

[Prev](particle.md) | [Up](../../Home.md) | [Next](specialfx.md)

# roomlight

Source: `src/fx/roomlight.c`

## Data

None.

## Functions

### roomlightRestart

```c
void roomlightRestart(void);
```

Restarts the room light system and clears every light.

Behavior:

- Sets each room light from roomlightinitial, or to constant full white without one, and clears each room's slice of the override block.

Note: A register pin, two barriers and one addu remain in the override clearing loop: they reload the model and the table on every pass, which plain C hoists out of the loop.

### roomlightReset

```c
void roomlightReset(void);
```

Resets the room light system for a new level.

Behavior:

- Allocates roomlights and an override block sized for every room part, then calls roomlightRestart.

### roomlightEnd

```c
void roomlightEnd(void);
```

Ends the room light system.

Behavior:

- Drops roomlights unless the level is restarting; the memory itself is not freed here.

### vtxlistcolour

```c
void vtxlistcolour(unsigned *src, unsigned *dst, int count, unsigned col, unsigned fac);
```

Tints a vertex colour list by a colour and a factor.

Behavior:

- Writes, per 8 bit channel, col + (source - col) * fac / 256, limited to the source channel.

Parameters:

- `src`: Source colours.
- `dst`: Destination colours.
- `count`: Number of colours. MUST be above 0.
- `col`: Tint colour.
- `fac`: Blend factor.

### chunkVertexCount

```c
static __inline__ int chunkVertexCount(ObVifChunk *chunk);
```

Counts the vertices that a list of draw chunks covers.

Behavior:

- Walks to the last chunk before the end mark and adds its first vertex and its vertex count.

Parameters:

- `chunk`: First chunk of the list.

Returns: Number of vertices from the start of the vertex arrays.

### obInstLight

```c
void obInstLight(void *object, RoomLight *light);
```

Applies a room light to an object instance.

Behavior:

- Flips the instance's colour buffer, building the double buffers first if needed, and retints both geometry chains of every part into it.

Parameters:

- `object`: Object instance, an ObInst.
- `light`: Light to apply.

### roomlightGetRoomColourIntensity

```c
int roomlightGetRoomColourIntensity(int room, unsigned int *col, unsigned int *intensity);
```

Gets the light colour and intensity of a room.

Behavior:

- Returns the room's starting colour and the low byte of its current light; writes nothing on levels without roomlightinitial.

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

Original bug: A flicker light (mode 3) sets no amount on a frame with updateframesi 0, so it uses whatever amount the previous room of the loop left, or an undefined value for the first.

Ticks every room light each frame. Animates colours by mode and speed.

Behavior:

- Updates cur of each light and retints the room unless the result is all ones.

### roomlightSet

```c
void roomlightSet(int room, int mode, int col1, int col2, float speed, float phase);
```

Sets the light mode of a room.

Behavior:

- Overwrites the settings of the live light; mask and cur are left as they are.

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
