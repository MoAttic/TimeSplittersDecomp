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

### specialfxRestart

```c
void specialfxRestart(void);
```

Restarts the special effect system and clears every slot.

### specialfxReset

```c
void specialfxReset(void);
```

Resets the special effect system for a new level.

### specialfxEnd

```c
void specialfxEnd(void);
```

Ends the special effect system.

### specialfxCreate

```c
void *specialfxCreate(int type, const float *pos, const float *dir, const float *vel, int room, int owner, void *arg, int group);
```

Creates a special effect of a type.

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

No docblock yet.

### specialfxFreePtr

```c
void specialfxFreePtr(void *p);
```

No docblock yet.

### specialfxFree

```c
void specialfxFree(int idx);
```

No docblock yet.

### fxRef

```c
static __inline__ void fxRef(void *addr, int count);
```

No docblock yet.

### quadRenderAligned

```c
void quadRenderAligned(int texture, void *matrix, float points[4][4], int width, int height, unsigned int c0, unsigned int c1, unsigned int col2, unsigned int col3, float u, float v);
```

No docblock yet.

### fxAngle

```c
static inline int fxAngle(float radians);
```

No docblock yet.

### specialfxTimeSplitterRadiusGfx

```c
void specialfxTimeSplitterRadiusGfx(int idx);
```

No docblock yet.

### specialfxTimeSplitterHandsGfx

```c
void specialfxTimeSplitterHandsGfx(int idx);
```

No docblock yet.

### specialfxBlastRadius

```c
void specialfxBlastRadius(const float *position, float time, float start, float duration, float height);
```

No docblock yet.

### specialfxGfx

```c
void specialfxGfx(void);
```

No docblock yet.

### spawnfxTick

```c
void spawnfxTick(void);
```

No docblock yet.

### specialfxBlastShardTick

```c
void specialfxBlastShardTick(int idx);
```

No docblock yet.

### specialfxOccasionalRocketSmokeTick

```c
void specialfxOccasionalRocketSmokeTick(int idx);
```

No docblock yet.

### specialfxPlanetSpawnTick

```c
void specialfxPlanetSpawnTick(int idx);
```

No docblock yet.

### specialfxPlanetSpawnGlowTick

```c
void specialfxPlanetSpawnGlowTick(int idx);
```

No docblock yet.

### specialfxRotateSpawnTick

```c
void specialfxRotateSpawnTick(int idx);
```

No docblock yet.

### specialfxBlastSpawnTick

```c
void specialfxBlastSpawnTick(int idx);
```

No docblock yet.

### specialfxRingSpawnTick

```c
void specialfxRingSpawnTick(int idx);
```

No docblock yet.

### specialfxSphereSpawnTick

```c
void specialfxSphereSpawnTick(int idx);
```

No docblock yet.

### specialfxPickupSpawnTick

```c
void specialfxPickupSpawnTick(int idx);
```

No docblock yet.

### specialfxTimesplitterRadiusTick

```c
void specialfxTimesplitterRadiusTick(int idx);
```

No docblock yet.

### specialfxTimesplitterHandsTick

```c
void specialfxTimesplitterHandsTick(int idx);
```

No docblock yet.

### specialfxGroupsTick

```c
void specialfxGroupsTick(void);
```

No docblock yet.

### specialfxTick

```c
void specialfxTick(void);
```

No docblock yet.

### specialfxNewSpawn

```c
SpawnFxGroup *specialfxNewSpawn(int type, float *pos, int colour, SpawnChr *chr, SpecialFxProp *prop);
```

No docblock yet.

### specialfxFreeSpawn

```c
void specialfxFreeSpawn(int *p);
```

No docblock yet.

### specialfxIsOutdoors

```c
int specialfxIsOutdoors(SpecialFxVector *position, int room);
```

No docblock yet.

### specialfxCalcDistSqFromWall

```c
float specialfxCalcDistSqFromWall(SpecialFxVector *pos, int room);
```

No docblock yet.

### specialfxIsSpace

```c
int specialfxIsSpace(int type, SpecialFxVector *position, int room);
```

No docblock yet.

### specialfxGetBestSpawnType

```c
int specialfxGetBestSpawnType(int player, SpecialFxVector *pos, int room);
```

No docblock yet.

### specialfxUpdatePos

```c
void specialfxUpdatePos(SpecialFxGroup *g, float *pos, float *dir, float *vel);
```

No docblock yet.

---

## Related

- Uses: [specialfx_layout](../../include/specialfx_layout.md)
- Used By: none
- Related Blobs: none
