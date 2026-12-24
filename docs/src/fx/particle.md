<!-- cakeunbake:generated, do not edit by hand -->

[Prev](imageproc.md) | [Up](../../Home.md) | [Next](roomlight.md)

# particle

Source: `src/fx/particle.c`

## Data

### struct ParticleArrays

```c
struct ParticleArrays
```

Per-particle array of a slot, viewed from the place where a constructor's array starts.

Behavior:

- The spark, smoke and pulse constructors and the burst, trail and stream ticks write their arrays through it. Slot payloads of different group types share the same bytes, so these writes MUST be visible as possible writes to the group header.

### struct ParticlePayloadWord

```c
struct ParticlePayloadWord
```

First payload word of a slot, whose meaning depends on the group type.

Behavior:

- particleNewSpriteSparks and particleNewPulse store their colour type through it.

## Functions

### particleGetScale

```c
float particleGetScale(void);
```

Gets the global particle scale.

Returns: The scale.

### particleGetNum

```c
int particleGetNum(int n);
```

Gets how many particles to use for a base count.

Parameters:

- `n`: Base count.

Returns: The adjusted count.

### particlePreload

```c
void particlePreload(void);
```

Preloads the textures used by particles.

### particleRestart

```c
void particleRestart(void);
```

Restarts the particle system and clears every list and group.

### particleReset

```c
void particleReset(void);
```

Resets the particle system for a new level.

### particleEnd

```c
void particleEnd(void);
```

Ends the particle system.

### particleprintlist

```c
void particleprintlist(ParticleList *p);
```

Prints one particle list for debugging.

Parameters:

- `p`: List to print.

### particleprintsizes

```c
void particleprintsizes(void);
```

Prints the sizes of the particle pools for debugging.

### particleFree

```c
void particleFree(ParticleList *pl);
```

Frees a particle list and returns its slot to the pool.

Parameters:

- `pl`: List to free.

### getlastinusedlist

```c
ParticleList *getlastinusedlist(int idx);
```

Finds the last list in use at or after an index.

Parameters:

- `idx`: Index to start from.

Returns: The list found.

### particledebug

```c
void particledebug(void);
```

Prints particle usage for debugging.

### getgroup

```c
void *getgroup(int type);
```

Allocates a particle group of a type.

Parameters:

- `type`: Group type.

Returns: The new group, or null when none is free.

### particleSetViewmask

```c
void particleSetViewmask(int *p, int m);
```

Sets the view mask of a group.

Parameters:

- `p`: Group view mask to write.
- `m`: New view mask.

### particleUpdateRate

```c
void particleUpdateRate(ParticleList *p, float rate);
```

Changes the emit rate of a group.

Parameters:

- `p`: List to change.
- `rate`: New rate.

### particleUpdatePos

```c
void particleUpdatePos(ParticleList *p, float *pos);
```

Moves a group to a new position.

Parameters:

- `p`: List to move.
- `pos`: New position.

### particleUpdateGroundHeight

```c
void particleUpdateGroundHeight(float *p, float h);
```

Updates the ground height stored for a group.

Parameters:

- `p`: Group position data.
- `h`: New ground height.

### particleNewSparks

```c
PGroup *particleNewSparks(int owner, float *pos, float *dir);
```

Creates a spark group.

Parameters:

- `owner`: Owner of the effect.
- `pos`: Spawn position.
- `dir`: Spray direction.

Returns: The new group.

### particleNewGunSparks

```c
PGroup *particleNewGunSparks(int owner, float *pos, float *dir);
```

Creates a gun spark group.

Parameters:

- `owner`: Owner of the effect.
- `pos`: Spawn position.
- `dir`: Spray direction.

Returns: The new group.

### particleNewSpriteSparks

```c
PGroup *particleNewSpriteSparks(int owner, int type, float *pos, float *dir);
```

Creates a sprite spark group.

Parameters:

- `owner`: Owner of the effect.
- `type`: Spark type.
- `pos`: Spawn position.
- `dir`: Spray direction.

Returns: The new group.

### particleNewExplosion

```c
ExplosionGroup *particleNewExplosion(int owner, int kind, float *pos, int source, float *a, float *b, int arg, int *target);
```

Creates an explosion group.

Parameters:

- `owner`: Owner of the effect.
- `kind`: Explosion kind.
- `pos`: Centre of the blast.
- `source`: Source of the blast.
- `a`: First extra vector.
- `b`: Second extra vector.
- `arg`: Extra argument.
- `target`: Optional target slot.

Returns: The new group.

### particleNewSmoke

```c
PGroup *particleNewSmoke(int owner, float *pos);
```

Creates a smoke group.

Parameters:

- `owner`: Owner of the effect.
- `pos`: Spawn position.

Returns: The new group.

### particleNewPulse

```c
PGroup *particleNewPulse(int owner, int type, float *pos, float *dir, int mask);
```

Creates a pulse group.

Parameters:

- `owner`: Owner of the effect.
- `type`: Pulse type, the index into pulsedefs.
- `pos`: Spawn position.
- `dir`: Pulse direction.
- `mask`: View mask.

Returns: The new group.

### particleNewRay

```c
PGroup *particleNewRay(int a, float *pos, float *vec, int d);
```

Creates a ray group.

Parameters:

- `a`: Owner of the effect.
- `pos`: Start position.
- `vec`: Ray vector.
- `d`: Extra argument.

Returns: The new group.

### particleNewTracer

```c
PGroup *particleNewTracer(int a, float *pos, float *vec, int d);
```

Creates a tracer group.

Parameters:

- `a`: Owner of the effect.
- `pos`: Start position.
- `vec`: Tracer vector.
- `d`: Extra argument.

Returns: The new group.

### particleNewTrail

```c
PGroup *particleNewTrail(int a, int index, float *pos, int in_rate);
```

Creates a trail group that follows a moving point.

Parameters:

- `a`: Owner of the effect.
- `index`: Trail type index.
- `pos`: Start position.
- `in_rate`: Emit rate.

Returns: The new group.

### particleNewManual

```c
PGroup *particleNewManual(void *owner, int index, float *pos);
```

Creates a manual group whose particles the owner places each frame.

Parameters:

- `owner`: Owner of the effect.
- `index`: Group type index.
- `pos`: Start position.

Returns: The new group.

### particleNewBurst

```c
BurstGroup *particleNewBurst(int in_owner, int in_type, float *pos, int in_flag, float floor);
```

Creates a burst group.

Parameters:

- `in_owner`: Owner of the effect.
- `in_type`: Burst type.
- `pos`: Spawn position.
- `in_flag`: Behaviour flags.
- `floor`: Floor height for bounces.

Returns: The new group.

### particleNewStream

```c
PGroup *particleNewStream(int a, int index, float *pos, int flag, float height, int rate);
```

Creates a stream group such as a fountain.

Parameters:

- `a`: Owner of the effect.
- `index`: Stream type index.
- `pos`: Spawn position.
- `flag`: Non-zero sets the group flag bit 0x1.
- `height`: Stream height.
- `rate`: Emit rate.

Returns: The new group.

### particleNewGlass

```c
GlassGroup *particleNewGlass(int owner, int flags, int texture, int mode, float *a, float *b, float *c, float *d, float *hit, float *vec, float *colour, float *normal, float speed);
```

Creates a glass shard group.

Parameters:

- `owner`: Owner of the effect.
- `flags`: Behaviour flags.
- `texture`: Texture index.
- `mode`: Shatter mode.
- `a`: First pane corner.
- `b`: Second pane corner.
- `c`: Third pane corner.
- `d`: Fourth pane corner.
- `hit`: Hit point.
- `vec`: Hit direction.
- `colour`: Tint colour.
- `normal`: Pane normal.
- `speed`: Shard speed.

Returns: The new group.

### particleTrailTick

```c
void particleTrailTick(TrailGroup *g);
```

Ticks a trail group and spawns or ages its particles.

Parameters:

- `g`: Trail group.

### particleManualTick

```c
void particleManualTick(void *group);
```

Ticks a manual group by ageing its particles.

Parameters:

- `group`: Manual group.

### particleBurstTick

```c
void particleBurstTick(BurstGroup *g);
```

Ticks a burst group by moving and ageing its particles.

Parameters:

- `g`: Burst group.

### particleStreamTick

```c
void particleStreamTick(StreamGroup *g);
```

Ticks a stream group and spawns new particles at its rate.

Parameters:

- `g`: Stream group.

### particleGlassTick

```c
void particleGlassTick(GlassGroup *g);
```

Ticks a glass group by moving shards under gravity.

Parameters:

- `g`: Glass group.

### particleTick

```c
void particleTick(void);
```

Ticks every particle group each frame and frees groups that finished.

### particleSparkGroupGfx

```c
void particleSparkGroupGfx(void *group, int colour, float offset, float width, float *m);
```

Draws a spark group as streaks.

Parameters:

- `group`: Spark group.
- `colour`: Packed colour.
- `offset`: Streak offset.
- `width`: Streak width.
- `m`: View matrix.

### particleGunSparkGroupGfx

```c
void particleGunSparkGroupGfx(void *group, int colour, float offset, float width, float *m);
```

Draws a gun spark group as streaks.

Parameters:

- `group`: Spark group.
- `colour`: Packed colour.
- `offset`: Streak offset.
- `width`: Streak width.
- `m`: View matrix.

### particleSpriteSparkGroupGfx

```c
void particleSpriteSparkGroupGfx(void *group, int colour, float *matrix);
```

Draws a sprite spark group as textured quads.

Parameters:

- `group`: Spark group.
- `colour`: Packed colour.
- `matrix`: View matrix.

### particleExplosionTick

```c
void particleExplosionTick(ParticleExp *p);
```

Ticks one explosion and advances its age.

Parameters:

- `p`: Explosion to tick.

### particleExplosionGfx

```c
void particleExplosionGfx(void *group, int colour, float *mat);
```

Draws an explosion group.

Parameters:

- `group`: Explosion group.
- `colour`: Packed colour.
- `mat`: View matrix.

### particleSmokeGfx

```c
void particleSmokeGfx(void *group, int colour, float *matrix);
```

Draws a smoke group as soft quads.

Parameters:

- `group`: Smoke group.
- `colour`: Packed colour.
- `matrix`: View matrix.

### particleTracerGfx

```c
void particleTracerGfx(void *group, int colour, float *m);
```

Draws a tracer group as streaks.

Parameters:

- `group`: Tracer group.
- `colour`: Packed colour.
- `m`: View matrix.

### particlePulseGfx

```c
void particlePulseGfx(void *group, float *m);
```

Draws a pulse group.

Parameters:

- `group`: Pulse group.
- `m`: View matrix.

### particleRayGfx

```c
void particleRayGfx(void *group, int input, float *matrix);
```

Draws a ray group as a beam.

Parameters:

- `group`: Ray group.
- `input`: Packed colour input.
- `matrix`: View matrix.

### particleTrailGfx

```c
void particleTrailGfx(void *group, float *m);
```

Draws a trail group as a ribbon.

Parameters:

- `group`: Trail group.
- `m`: View matrix.

### particleBurstGfx

```c
void particleBurstGfx(BurstGroup *g, float *m);
```

Draws a burst group.

Parameters:

- `g`: Burst group.
- `m`: View matrix.

### particleStreamGfx

```c
void particleStreamGfx(StreamGroup *g, float *m);
```

Draws a stream group.

Parameters:

- `g`: Stream group.
- `m`: View matrix.

### particleManualGfx

```c
void particleManualGfx(void *group, float *matrix);
```

Draws a manual group.

Parameters:

- `group`: Manual group.
- `matrix`: View matrix.

### particleRender

```c
void particleRender(int w, int h, unsigned int colour, float *a, float *b, float *c, float *d);
```

Emits one textured particle quad.

Parameters:

- `w`: Texture width.
- `h`: Texture height.
- `colour`: Packed colour.
- `a`: First corner.
- `b`: Second corner.
- `c`: Third corner.
- `d`: Fourth corner.

### glassRef

```c
static __inline__ void glassRef(void *addr, int count);
```

Keeps a block of memory referenced so the compiler does not drop or reorder it.

Parameters:

- `addr`: Address of the block.
- `count`: Number of items.

### particleGlassGfx

```c
void particleGlassGfx(void *group, float *m);
```

Draws a glass shard group.

Parameters:

- `group`: Glass group.
- `m`: View matrix.

### particleGroupIsVisible

```c
int particleGroupIsVisible(ParticleList *g, int viewmask);
```

Tests whether a group is visible to the current view.

Parameters:

- `g`: List to test.
- `viewmask`: Current view mask.

Returns: Nonzero when visible.

### particleGfx

```c
void particleGfx(void);
```

Draws all particle groups for the current view.

### particleGetClosestExplosion

```c
int particleGetClosestExplosion(float *point, float *pos, float *dist, float *rgb);
```

Finds the explosion nearest to a point and reports its light.

Parameters:

- `point`: Point to test.
- `pos`: Receives the explosion centre.
- `dist`: Receives the distance.
- `rgb`: Receives the light colour.

Returns: Nonzero when an explosion was found.

---

## Related

- Uses: [particle_layout](../../include/particle_layout.md)
- Used By: none
- Related Blobs: none
