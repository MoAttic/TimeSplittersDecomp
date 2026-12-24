<!-- cakeunbake:generated, do not edit by hand -->

[Prev](roomlight.md) | [Up](../../Home.md) | [Next](starfield.md)

# specialfx

Source: `src/fx/specialfx.c`

## Data

None.

## Functions

### specialfxPreload

```c
void specialfxPreload(void);
```

Preloads the textures used by special effects.

Behavior:

- Preloads props 294 to 307 and the electric and blast textures.

### specialfxRestart

```c
void specialfxRestart(void);
```

Restarts the special effect system and clears every slot.

Behavior:

- Marks all 56 effect and 14 spawn slots free and looks up the two effect texture numbers. Callers MUST preload the textures first.

### specialfxReset

```c
void specialfxReset(void);
```

Resets the special effect system for a new level.

Behavior:

- Calls specialfxRestart.

### specialfxEnd

```c
void specialfxEnd(void);
```

Ends the special effect system.

Behavior:

- Calls specialfxFree on every effect slot.

### specialfxCreate

```c
void *specialfxCreate(int type, const float *pos, const float *dir, const float *vel, int room, int owner, void *arg, int group);
```

Creates a special effect of a type.

Behavior:

- Fills fxgroups[group] and creates the props and particle systems of the type.

Parameters:

- `type`: Effect type.
- `pos`: Start position.
- `dir`: Facing direction.
- `vel`: Start velocity.
- `room`: Room index.
- `owner`: Owner of the effect.
- `arg`: Type specific argument.
- `group`: Group index.

Returns: The new effect, or null when none is free.

### specialfxNew

```c
void *specialfxNew(int type, const float *pos, const float *dir, const float *vel, int room, int owner, void *arg);
```

Starts a special effect in the first free slot.

Behavior:

- Frees the slot again when specialfxCreate fails.

Parameters:

- `type`: Effect kind, as SpecialFxGroup.type.
- `pos`: Anchor position.
- `dir`: Second point, or null to repeat pos.
- `vel`: Third point, or null to repeat pos.
- `room`: Stored as the rotation direction.
- `owner`: Colour number; negative is stored as 0.
- `arg`: Type specific argument, or null.

Returns: The effect slot, or null when none is free or creation fails.

### specialfxFreePtr

```c
void specialfxFreePtr(void *p);
```

Frees an effect given by pointer.

Behavior:

- Does nothing when p is null or not an effect slot.

Parameters:

- `p`: Effect returned by specialfxNew.

### specialfxFree

```c
void specialfxFree(int idx);
```

Frees an effect slot.

Behavior:

- Deletes its props by prop type, releases its particle systems and marks the slot free.

Parameters:

- `idx`: Slot in fxgroups.

### fxRef

```c
static __inline__ void fxRef(void *addr, int count);
```

Appends a reference DMA tag to the display list.

Behavior:

- Writes the tag at gfxtag and advances it.

Parameters:

- `addr`: Referenced data.
- `count`: Size of the data in quadwords.

### quadRenderAligned

```c
void quadRenderAligned(int texture, void *matrix, float points[4][4], int width, int height, unsigned int c0, unsigned int c1, unsigned int col2, unsigned int col3, float u, float v);
```

Queues a textured quad given by four world points.

Behavior:

- Appends the matrix, vertex, texture coordinate and colour packets, selects the texture and starts the microcode.

Parameters:

- `texture`: Texture number; negative selects 0.
- `matrix`: Matrix copied into frame memory for the quad.
- `points`: Four corners; the fourth column is not read.
- `width`: Not used.
- `height`: Not used.
- `c0`: Colour of corner 0.
- `c1`: Colour of corner 1.
- `col2`: Colour of corner 2.
- `col3`: Colour of corner 3.
- `u`: Offset added to the horizontal texture coordinate.
- `v`: Offset added to the vertical texture coordinate.

### fxAngle

```c
static inline int fxAngle(float radians);
```

Converts an angle to a sine table index.

Behavior:

- Scales by 2048 steps per turn and rounds; callers MUST mask the result to the table size.

Parameters:

- `radians`: Angle.

Returns: The unmasked table index.

### specialfxTimeSplitterRadiusGfx

```c
void specialfxTimeSplitterRadiusGfx(int idx);
```

Draws the time splitter radius effect.

Behavior:

- Draws six fanned quads from 1.2 to 3.2 seconds of age and three ground rings, then restores blend and depth modes.

Parameters:

- `idx`: Slot in fxgroups.

### specialfxTimeSplitterHandsGfx

```c
void specialfxTimeSplitterHandsGfx(int idx);
```

Draws the time splitter hand effect.

Behavior:

- Draws a fading quad between the two hand points and then a growing sprite at each visible hand.

Parameters:

- `idx`: Slot in fxgroups.

### specialfxBlastRadius

```c
void specialfxBlastRadius(const float *position, float time, float start, float duration, float height);
```

Draws an expanding ground ring.

Behavior:

- Draws a flat quad that grows to 3 units and fades, only while time is inside the window.

Parameters:

- `position`: Centre of the ring.
- `time`: Current effect age.
- `start`: Age at which the ring appears.
- `duration`: Seconds the ring lasts. MUST be above 0.
- `height`: Offset above position.

### specialfxGfx

```c
void specialfxGfx(void);
```

Draws the special effects that have their own geometry.

Behavior:

- Draws the live effects of types 10 and 11.

### spawnfxTick

```c
void spawnfxTick(void);
```

Original bug: The completion branch reads prop->gunData without testing prop for null.

Advances every spawn transition.

Behavior:

- Fades each prop out, then in, then clears its override states; type 5 removes the prop and type 6 frees the slot after 4 seconds.

### specialfxBlastShardTick

```c
void specialfxBlastShardTick(int idx);
```

Moves a blast shard trail.

Behavior:

- Places the trail along its arc, lowers its emission rate and frees the effect after 2 seconds.

Parameters:

- `idx`: Slot in fxgroups. MUST name a live effect of this kind.

### specialfxOccasionalRocketSmokeTick

```c
void specialfxOccasionalRocketSmokeTick(int idx);
```

Runs a rocket smoke effect.

Behavior:

- Waits for a random trigger, then starts one smoke stream with two sounds and varies its rate over 2 seconds.

Parameters:

- `idx`: Slot in fxgroups. MUST name a live effect of this kind.

### specialfxPlanetSpawnTick

```c
void specialfxPlanetSpawnTick(int idx);
```

Animates a planet spawn effect.

Behavior:

- Animates and then deletes the prop, spins and shrinks the particles and frees the effect after 4 seconds.

Parameters:

- `idx`: Slot in fxgroups. MUST name a live effect of this kind.

### specialfxPlanetSpawnGlowTick

```c
void specialfxPlanetSpawnGlowTick(int idx);
```

Ages a planet glow effect.

Behavior:

- Deletes the prop after 1.7 seconds and frees the effect after 4 seconds.

Parameters:

- `idx`: Slot in fxgroups. MUST name a live effect of this kind.

### specialfxRotateSpawnTick

```c
void specialfxRotateSpawnTick(int idx);
```

Animates a rotating spawn effect.

Behavior:

- Drives the prop by a sine, deletes it after 1.5 seconds and frees the effect after 2.2 seconds.

Parameters:

- `idx`: Slot in fxgroups. MUST name a live effect of this kind.

### specialfxBlastSpawnTick

```c
void specialfxBlastSpawnTick(int idx);
```

Animates a blast spawn effect.

Behavior:

- Drives two prop values by sines and frees the effect after 1.5 seconds.

Parameters:

- `idx`: Slot in fxgroups. MUST name a live effect of this kind.

### specialfxRingSpawnTick

```c
void specialfxRingSpawnTick(int idx);
```

Animates a ring spawn effect.

Behavior:

- Drives the prop, turns the two particle systems in opposite directions and frees the effect after 3 seconds.

Parameters:

- `idx`: Slot in fxgroups. MUST name a live effect of this kind.

### specialfxSphereSpawnTick

```c
void specialfxSphereSpawnTick(int idx);
```

Animates a sphere spawn effect.

Behavior:

- Drives the four props, spins and grows the particles and frees the effect after 4 seconds.

Parameters:

- `idx`: Slot in fxgroups. MUST name a live effect of this kind.

### specialfxPickupSpawnTick

```c
void specialfxPickupSpawnTick(int idx);
```

Animates a pickup spawn effect.

Behavior:

- Spins and widens the particles and frees the effect after 3.5 seconds.

Parameters:

- `idx`: Slot in fxgroups. MUST name a live effect of this kind.

### specialfxTimesplitterRadiusTick

```c
void specialfxTimesplitterRadiusTick(int idx);
```

Ticks a time splitter radius effect.

Behavior:

- Starts a particle stream at each hand point from 1.5 seconds, follows them, stops them after 2.5 seconds and rerolls rnd each frame. Does not free the effect.

Parameters:

- `idx`: Slot in fxgroups. MUST name a live effect of this kind.

### specialfxTimesplitterHandsTick

```c
void specialfxTimesplitterHandsTick(int idx);
```

Ticks a time splitter hand effect.

Behavior:

- Starts a particle stream at each hand point from 1.5 seconds, follows them, stops them after 2.5 seconds and rerolls rnd each frame. Does not free the effect.

Parameters:

- `idx`: Slot in fxgroups. MUST name a live effect of this kind.

### specialfxGroupsTick

```c
void specialfxGroupsTick(void);
```

Ages and ticks every live effect.

Behavior:

- Adds the frame time to each live slot and calls the handler of its type.

### specialfxTick

```c
void specialfxTick(void);
```

Ticks spawn transitions and effects.

Behavior:

- Calls spawnfxTick and then specialfxGroupsTick.

### specialfxNewSpawn

```c
SpawnFxGroup *specialfxNewSpawn(int type, float *pos, int colour, SpawnChr *chr, SpecialFxProp *prop);
```

Starts a spawn or respawn transition.

Behavior:

- Claims a free spawn slot, picks the prop and colour, plays the sound and starts the effects of the type.

Parameters:

- `type`: Spawn style, as SpawnFxGroup.type.
- `pos`: Spawn position.
- `colour`: Colour number, or -1 to pick one.
- `chr`: Character being spawned, or null.
- `prop`: Prop to fade when chr is null; may be null.

Returns: The slot, or null when none is free or the style is detached (5 and above).

### specialfxFreeSpawn

```c
void specialfxFreeSpawn(int *p);
```

Frees a spawn slot.

Behavior:

- Writes -1 through the pointer unless it is null.

Parameters:

- `p`: Type word of the spawn slot.

### specialfxIsOutdoors

```c
int specialfxIsOutdoors(SpecialFxVector *position, int room);
```

Tests whether a position is under open sky.

Behavior:

- Line tests from the position along outdoorsDirection.

Parameters:

- `position`: Position to test.
- `room`: Room of the position.

Returns: Nonzero when the line hits nothing.

### specialfxCalcDistSqFromWall

```c
float specialfxCalcDistSqFromWall(SpecialFxVector *pos, int room);
```

Gets the squared distance to the nearest wall.

Behavior:

- Scans the wall list of the room, capped at 4.

Parameters:

- `pos`: Position to measure.
- `room`: Room of the position.

Returns: The smallest squared distance, or 0 when the room has no wall list.

### specialfxIsSpace

```c
int specialfxIsSpace(int type, SpecialFxVector *position, int room);
```

Tests whether a spawn style fits at a position.

Behavior:

- Type 0 always fits; 1 needs open sky and wall clearance, 2 open sky, 3 and 4 squared wall clearance of 1 and 2.25.

Parameters:

- `type`: Spawn style.
- `position`: Spawn position.
- `room`: Room of the position.

Returns: Nonzero when the style fits.

Note: Quirk: the US 1.1 build also accepts every style in a room without a wall list.

### specialfxGetBestSpawnType

```c
int specialfxGetBestSpawnType(int player, SpecialFxVector *pos, int room);
```

Picks a random spawn style that fits a position.

Behavior:

- Starts at a random style and steps down until one fits.

Parameters:

- `player`: Player number; numbers from lvnumplayers up may get any of five styles instead of three.
- `pos`: Spawn position.
- `room`: Room of the position.

Returns: The spawn style.

### specialfxUpdatePos

```c
void specialfxUpdatePos(SpecialFxGroup *g, float *pos, float *dir, float *vel);
```

Moves the anchor points of a running effect.

Behavior:

- Does nothing when g is null or not an effect slot.

Parameters:

- `g`: Effect returned by specialfxNew.
- `pos`: New anchor position.
- `dir`: New second point.
- `vel`: New third point.

---

## Related

- Uses: [specialfx_layout](../../include/specialfx_layout.md)
- Used By: none
- Related Blobs: none
