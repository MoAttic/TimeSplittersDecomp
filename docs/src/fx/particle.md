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

Gets the particle density scale for the current number of local players.

Behavior:

- Returns 1 for one player, 0.5 for two, 0.25 for three or four, and 1 for any other count.

Returns: The scale factor.

### particleGetNum

```c
int particleGetNum(int n);
```

Scales a particle count or rate for split screen.

Behavior:

- Multiplies by particleGetScale and truncates toward zero, so small counts MAY become 0.

Parameters:

- `n`: Count for a single player.

Returns: The scaled count.

### particlePreload

```c
void particlePreload(void);
```

Queues the particle textures for preloading.

Behavior:

- Passes the 11 names of particletextures to preloadAddTexName. The level preload MUST finish before particleRestart looks the textures up.

### particleRestart

```c
void particleRestart(void);
```

Frees every slot of the particle pool and looks up the particle textures.

Behavior:

- Zeroes the 100 slots, links them into freepgroups, empties the 16 used lists and stores the texture numbers. Requires the pool from particleReset. Owner handles of live groups are not cleared, so holders MUST drop them.

### particleReset

```c
void particleReset(void);
```

Allocates the particle pool for a new level.

Behavior:

- Takes 0x93a80 bytes from memory bank 1 and then calls particleRestart. It MUST run before any group is created.

### particleEnd

```c
void particleEnd(void);
```

Drops the particle pool at the end of a level.

Behavior:

- Sets pgroups to null unless a restart is in progress. The memory bank reclaims the storage.

### particleprintlist

```c
void particleprintlist(ParticleList *p);
```

Walks a particle list without output.

Behavior:

- Reads each next link to the end of the list. Any print statement of the debug build is gone.

Parameters:

- `p`: Head of the list, or null.

### particleprintsizes

```c
void particleprintsizes(void);
```

Runs an empty loop left from a debug print of the pool sizes.

Behavior:

- Has no effect. Not built for US 1.1.

### particleFree

```c
void particleFree(ParticleList *pl);
```

Pointer hazard: The owner handle address MUST still be valid when the slot is freed.

Returns a slot and its child slots to the free list.

Behavior:

- Stores 0 through the owner handle, unlinks the slot from its used list, pushes it on freepgroups, marks it free and recurses into the child. A null or already free slot is ignored.

Parameters:

- `pl`: Slot to free, or null.

### getlastinusedlist

```c
ParticleList *getlastinusedlist(int idx);
```

Finds the oldest slot of one pool type.

Behavior:

- Follows the used list of the type to its tail. New slots are added at the head.

Parameters:

- `idx`: Pool type, 0 to 15.

Returns: The tail slot, or null when the list is empty.

### particledebug

```c
void particledebug(void);
```

Walks every particle list without output.

Behavior:

- Calls particleprintlist on the free list and the 16 used lists. Has no visible effect.

### getgroup

```c
void *getgroup(int type);
```

Takes a slot from the pool for one pool type, recycling a live one when needed.

Behavior:

- When the type is at its limit, frees its oldest slot first. When the pool is full, frees the oldest slot that is not busy, searching the types from 0 upward. Child types of the slot are allocated recursively.

Parameters:

- `type`: Pool type, 0 to 15.

Returns: The slot; never null.

Note: In US 1.1 a search past the 16 types calls exit; other versions have no bound.

### particleSetViewmask

```c
void particleSetViewmask(int *p, int m);
```

Sets which local players see a group.

Behavior:

- Writes word 12 of the slot, the view mask. A null handle is ignored; a mask of 0 shows the group to all.

Parameters:

- `p`: Group handle, or null.
- `m`: Bit mask of local player indices.

### particleUpdateRate

```c
void particleUpdateRate(ParticleList *p, float rate);
```

Changes the emit rate of a stream or trail group.

Behavior:

- Truncates the rate and scales it with particleGetNum. A null handle is ignored.

Parameters:

- `p`: Group handle, or null.
- `rate`: Particles per second for a single player.

### particleUpdatePos

```c
void particleUpdatePos(ParticleList *p, float *pos);
```

Moves the origin of a group.

Behavior:

- Copies three floats into the slot origin. Particles already emitted keep their positions. A null handle is ignored.

Parameters:

- `p`: Group handle, or null.
- `pos`: New origin in world units.

### particleUpdateGroundHeight

```c
void particleUpdateGroundHeight(float *p, float h);
```

Sets the floor height stored in a group.

Behavior:

- Writes float 10 of the slot, the ground height or floor word. A null handle is ignored.

Parameters:

- `p`: Group handle, or null.
- `h`: Height in world units.

### particleNewSparks

```c
PGroup *particleNewSparks(int owner, float *pos, float *dir);
```

Creates a burst of impact spark streaks.

Behavior:

- Takes a type 0 slot with a 0.4 s lifetime, gives each spark a random velocity around dir and records the rooms the burst can reach. The count is 46 before split-screen scaling, 50 in US 1.1.

Parameters:

- `owner`: Handle address to clear on free, or 0.
- `pos`: Spawn point in world units.
- `dir`: Spray direction.

Returns: The new group.

### particleNewGunSparks

```c
PGroup *particleNewGunSparks(int owner, float *pos, float *dir);
```

Creates a burst of muzzle spark streaks.

Behavior:

- Takes a type 15 slot with a 0.3 s lifetime and 10 sparks before split-screen scaling, gives each a random velocity around dir and records the rooms the burst can reach. The start delay word is not written.

Parameters:

- `owner`: Handle address to clear on free, or 0.
- `pos`: Spawn point in world units.
- `dir`: Spray direction.

Returns: The new group.

### particleNewSpriteSparks

```c
PGroup *particleNewSpriteSparks(int owner, int type, float *pos, float *dir);
```

Creates a burst of sprite sparks in a pulse colour.

Behavior:

- Takes a type 1 slot with a 0.4 s lifetime and 30 sparks before split-screen scaling, gives each a random velocity around dir and records the rooms the burst can reach.

Parameters:

- `owner`: Handle address to clear on free, or 0.
- `type`: Index into pulsedefs that picks the colour.
- `pos`: Spawn point in world units.
- `dir`: Spray direction.

Returns: The new group.

### particleNewExplosion

```c
ExplosionGroup *particleNewExplosion(int owner, int kind, float *pos, int source, float *a, float *b, int arg, int *target);
```

Creates an explosion of expanding sprites and registers it with the enemies.

Behavior:

- Takes a type 12 slot with a 2.1 s lifetime. The first third of the sprites sit closer to the centre and start within 0.5 s; the rest start within 1 s. The blast data is stored for particleExplosionTick.

Parameters:

- `owner`: Handle address to clear on free, or 0.
- `kind`: Index into explosiondefs for colour and size.
- `pos`: Centre of the blast in world units.
- `source`: Value passed to explosionDamage to choose the blast radius.
- `a`: First vector passed on to explosionDamage.
- `b`: Second vector passed on to explosionDamage.
- `arg`: Source prop passed on to explosionDamage.
- `target`: Kept only when its word at index 4 has bit 0x10; MAY be null.

Returns: The new group.

### particleNewSmoke

```c
PGroup *particleNewSmoke(int owner, float *pos);
```

Creates a cloud of smoke puffs.

Behavior:

- Takes a type 2 slot with a 2 s lifetime and 5 puffs before split-screen scaling, gives each a random start angle and records the rooms the cloud can reach.

Parameters:

- `owner`: Handle address to clear on free, or 0.
- `pos`: Spawn point in world units.

Returns: The new group.

### particleNewPulse

```c
PGroup *particleNewPulse(int owner, int type, float *pos, float *dir, int mask);
```

Creates a moving energy pulse drawn as 20 sprites.

Behavior:

- Takes a type 14 slot with a 5 s lifetime and gives each sprite a random angle. particleTick moves it by dir each frame.

Parameters:

- `owner`: Handle address to clear on free, or 0.
- `type`: Index into pulsedefs for colour and texture.
- `pos`: Start point in world units.
- `dir`: Movement per frame.
- `mask`: Bit mask of local player indices that may see the pulse.

Returns: The new group.

### particleNewRay

```c
PGroup *particleNewRay(int owner, float *pos, float *vec, int mask);
```

Creates a beam group.

Behavior:

- Takes a type 13 slot with a 5 s lifetime and stores the start point and beam vector. The sprite count is set to 0.

Parameters:

- `owner`: Handle address to clear on free, or 0.
- `pos`: Start point in world units.
- `vec`: Beam direction and length.
- `mask`: Bit mask of local player indices that may see the beam.

Returns: The new group.

### particleNewTracer

```c
PGroup *particleNewTracer(int owner, float *pos, float *vec, int mask);
```

Creates a bullet tracer streak.

Behavior:

- Takes a type 3 slot with a 0.4 s lifetime. particleTick moves it by vec each frame.

Parameters:

- `owner`: Handle address to clear on free, or 0.
- `pos`: Start point in world units.
- `vec`: Movement per frame, also the streak direction.
- `mask`: Bit mask of local player indices that may see the tracer.

Returns: The new group.

### particleNewTrail

```c
PGroup *particleNewTrail(int owner, int index, float *pos, int rate);
```

Creates a trail group that emits particles behind a moving point.

Behavior:

- Takes a type 6 slot with no particles. particleTrailTick emits them at the origin, which the owner moves with particleUpdatePos.

Parameters:

- `owner`: Handle address to clear on free, or 0.
- `index`: Index into particleinfos.
- `pos`: Start origin in world units.
- `rate`: Particles per second for a single player.

Returns: The new group.

### particleNewManual

```c
PGroup *particleNewManual(void *owner, int index, float *pos);
```

Creates a group whose particles the owner places each frame.

Behavior:

- Takes a type 11 slot with the lifetime, delay and split-screen scaled count of the particle info.

Parameters:

- `owner`: Handle address to clear on free, or null.
- `index`: Index into particleinfos.
- `pos`: Group origin in world units.

Returns: The new group.

### particleNewBurst

```c
BurstGroup *particleNewBurst(int owner, int type, float *pos, int flag, float floor);
```

Creates a burst of textured particles flying from one point.

Behavior:

- Takes a type 4 slot and gives each particle the info velocity plus a random variation. The count and lifetime come from particleinfos.

Invariants:

- The scaled count of the info entry MUST NOT exceed 100; it is not checked.

Parameters:

- `owner`: Handle address to clear on free, or 0.
- `type`: Index into particleinfos.
- `pos`: Spawn point in world units.
- `flag`: Non-zero makes particleBurstTick integrate the particles and bounce them off the floor.
- `floor`: Floor height in world units.

Returns: The new group.

### particleNewStream

```c
PGroup *particleNewStream(int owner, int index, float *pos, int flag, float height, int rate);
```

Creates a continuous emitter such as a fountain.

Behavior:

- Takes a type 5 slot with no particles. particleStreamTick fills its ring of 100 particles over time.

Parameters:

- `owner`: Handle address to clear on free, or 0.
- `index`: Index into particleinfos.
- `pos`: Emitter origin in world units.
- `flag`: Non-zero sets group flag bit 0x1.
- `height`: Floor height stored in the group.
- `rate`: Particles per second for a single player.

Returns: The new group.

### glassSetQuad

```c
void glassSetQuad(float matrix[][16], GlassQuads *xyz, GlassQuads *st, GlassData *data, int i, float *a, float *b, float *c, float *d, float *du, float *dv, float *p, float *q, float *r, float *s, float *hit, float *dir, float *offset, int delay, int flags, float speed);
```

Fills one shard of a breaking pane: its corners, texture coordinates and motion.

Behavior:

- Places the corners around the centre of the first three, writes the centre as the shard's matrix and sends the shard along the impact with a speed that falls with the distance from the hit. Texture coordinates blend all four pane corners when the data mode is set, else only the edges from corner a.

Parameters:

- `matrix`: Matrices of the group, one per shard.
- `xyz`: Corner positions relative to the shard centre.
- `st`: Texture coordinates of the corners.
- `data`: Motion, colour and mode of the group.
- `i`: Shard number, 0 to 79.
- `a`: First pane corner: x, y, z and three texture components.
- `b`: Pane corner next to a along du, in the layout of a.
- `c`: Pane corner next to a along dv, in the layout of a.
- `d`: Pane corner opposite a, in the layout of a.
- `du`: Edge from corner a to corner b.
- `dv`: Edge from corner a to corner c.
- `p`: First shard corner in pane coordinates from 0 to 1.
- `q`: Second shard corner in pane coordinates.
- `r`: Third shard corner in pane coordinates.
- `s`: Fourth shard corner in pane coordinates. It has no part in the shard centre.
- `hit`: Impact point in pane coordinates.
- `dir`: Impact direction, length 1.
- `offset`: Direction of the wedge in pane coordinates. The corners move along it by a hundredth.
- `delay`: Nonzero lets one shard in eight hang for 0.5 to 0.7 seconds with no motion.
- `flags`: Bit 0x200 turns the delay off.
- `speed`: Shard speed in world units per second.

### particleNewGlass

```c
GlassGroup *particleNewGlass(int owner, int flags, int texture, int mode, float *a, float *b, float *c, float *d, float *hit, float *vec, float *colour, float *normal, float speed);
```

Breaks a pane into 80 spinning glass shards.

Behavior:

- Takes a type 7 slot and its three child slots, cuts the pane into 16 wedges of 5 quads around the hit point, and fills the shard quads, texture coordinates, motion data and colours. Records the rooms the shards can reach.

Parameters:

- `owner`: Handle address to clear on free, or 0.
- `flags`: Bit 0x100 reflects the impact direction off the pane, halves the speed and draws the shards grey.
- `texture`: Texture index of the pane in the current texture buffer.
- `mode`: Material value; 1 selects the second microcode table.
- `a`: First corner of the pane.
- `b`: Second corner of the pane.
- `c`: Third corner of the pane.
- `d`: Fourth corner of the pane.
- `hit`: Impact point in pane coordinates from 0 to 1.
- `vec`: Impact direction, which MUST NOT be zero.
- `colour`: Tint of the shards, unused with flag 0x100.
- `normal`: Unit normal of the pane, read only with flag 0x100.
- `speed`: Shard speed in world units per second.

Returns: The head slot of the group.

### particleTrailTick

```c
void particleTrailTick(TrailGroup *g);
```

Emits new trail particles for one frame.

Behavior:

- Frees the group when its rate is 0 and no particle is left alive. Otherwise appends one particle, or as many as the rate calls for since the last emission, until the group holds 100.

Parameters:

- `g`: Trail group.

### particleManualTick

```c
void particleManualTick(void *group);
```

Does nothing for a manual group.

Behavior:

- The owner of a manual group moves its particles itself.

Parameters:

- `group`: Manual group.

### particleBurstTick

```c
void particleBurstTick(BurstGroup *g);
```

Integrates a burst group that has floor physics.

Behavior:

- With flag bit 0x1, moves each particle, applies gravity and bounces it off the floor with friction. Other bursts are not stepped; their positions are computed when drawn.

Parameters:

- `g`: Burst group.

### particleStreamTick

```c
void particleStreamTick(StreamGroup *g);
```

Emits and moves the particles of a stream group.

Behavior:

- Frees the group when its rate is 0 and the newest particle has expired. Otherwise writes new particles into the ring of 100 as the rate calls for, then applies gravity and velocity to every particle in use.

Parameters:

- `g`: Stream group.

### particleGlassTick

```c
void particleGlassTick(GlassGroup *g);
```

Moves, spins and fades the glass shards.

Behavior:

- For each shard whose age is not negative, rebuilds its world matrix, applies gravity and drag and sets the alpha of its colours.

Parameters:

- `g`: Head slot of a glass group, with its three child slots.

### particleSeeRooms

```c
static inline void particleSeeRooms(TickGroup *g, int player, int flag);
```

Marks a group as visible to one local player.

Behavior:

- Sets the flag when the player sees any room of the group. It never clears it.

Parameters:

- `g`: Group to mark.
- `player`: Local player, 0 to 3.
- `flag`: Visibility bit of that player in the group flags.

### particleEndDelay

```c
static inline void particleEndDelay(TickGroup *g);
```

Ends the start delay of a group once it has passed.

Behavior:

- Takes the delay off the age, so the group starts at the time that is left over.

Parameters:

- `g`: Group to start.

### particleTick

```c
void particleTick(void);
```

Ages every particle group and runs its per-type update.

Behavior:

- Ends start delays, frees expired groups of types that do not respawn, refreshes the room visibility flags and calls the tick of each type. It MUST run once per game frame.

Note: The compiler orders the switch table and the type table by its label count over the whole file, so a function above that gains or loses a branch can trade their registers on EU.

### spriteRef

```c
static __inline__ void spriteRef(void *next, int count);
```

Appends a DMA reference tag to the display list.

Behavior:

- Writes a ref tag at gfxtag and advances the cursor.

Parameters:

- `next`: Packet data. MUST stay valid until the DMA has read it.
- `count`: Length in quadwords.

### particleSparkGroupGfx

```c
void particleSparkGroupGfx(Spark *g, int colour, float offset, float width, float *m);
```

Draws a spark group as streaks.

Behavior:

- Computes both ends of each streak from the group age with gravity, clips them and queues the visible quads in batches of 23. Alpha fades over 0.4 s.

Parameters:

- `g`: Spark group.
- `colour`: Packed 0xBBGGRR colour.
- `offset`: Time in seconds from the head of a streak to its tail.
- `width`: Streak width as a fraction of its screen length.
- `m`: World to clip matrix.

### particleGunSparkGroupGfx

```c
void particleGunSparkGroupGfx(Spark *g, int colour, float offset, float width, float *m);
```

Draws a gun spark group as streaks.

Behavior:

- Works as particleSparkGroupGfx with weaker gravity and a 0.3 s fade, and sends one packet per streak.

Parameters:

- `g`: Spark group.
- `colour`: Packed 0xBBGGRR colour.
- `offset`: Time in seconds from the head of a streak to its tail.
- `width`: Streak width as a fraction of its screen length.
- `m`: World to clip matrix.

### particleSpriteSparkGroupGfx

```c
void particleSpriteSparkGroupGfx(SpriteSpark *g, int colour, float *matrix);
```

Draws a sprite spark group as textured quads.

Behavior:

- Computes each spark from the group age with gravity and queues the visible sprites in batches of 23.

Parameters:

- `g`: Sprite spark group.
- `colour`: Packed 0xBBGGRR colour.
- `matrix`: World to clip matrix.

### particleExplosionTick

```c
void particleExplosionTick(ExplosionGroup *g);
```

Applies the blast damage of an explosion for one frame.

Behavior:

- Passes the stored blast data and the explosion age to explosionDamage.

Parameters:

- `g`: Explosion group.

### particleExplosionGfx

```c
void particleExplosionGfx(ExplosionGroup *g, int colour, float *matrix);
```

Draws the sprites of an explosion.

Behavior:

- Shows each sprite for 0.5 s after its start delay, growing with age and fading in the second half.

Parameters:

- `g`: Explosion group.
- `colour`: Packed 0xBBGGRR colour.
- `matrix`: World to clip matrix.

### particleSmokeGfx

```c
void particleSmokeGfx(Smoke *g, int colour, float *matrix);
```

Draws the puffs of a smoke group.

Behavior:

- Starts the puffs 0.1 s apart. Each rises, turns and grows for 1.5 s while fading in and out.

Parameters:

- `g`: Smoke group.
- `colour`: Packed 0xBBGGRR colour.
- `matrix`: World to clip matrix.

### particleTracerGfx

```c
void particleTracerGfx(void *group, int colour, float *m);
```

Draws a tracer as a tapered streak.

Behavior:

- Projects the start point and a point 1.1 times vec ahead, and sends one packet when both are in view.

Parameters:

- `group`: Tracer group.
- `colour`: Packed 0xBBGGRR colour.
- `m`: World to clip matrix.

### particlePulseGfx

```c
void particlePulseGfx(Pulse *g, float *m);
```

Draws a pulse as a line of rotated sprites.

Behavior:

- Places the sprites along dir from the pulse position, using the colour and texture size of its pulsedefs entry.

Parameters:

- `g`: Pulse group.
- `m`: World to clip matrix.

### particleRayGfx

```c
void particleRayGfx(void *group, int input, float *matrix);
```

Draws a beam as a line of randomly rotated sprites.

Behavior:

- Places count sprites along vec from the start point, one fortieth of vec apart.

Parameters:

- `group`: Ray group.
- `input`: Packed 0xBBGGRR colour.
- `matrix`: World to clip matrix.

### particleTrailGfx

```c
void particleTrailGfx(void *group, float *m);
```

Draws the particles of a trail group as rotated sprites.

Behavior:

- Selects the info texture, staggers the particle ages by the info fadeIn time and draws the live, visible ones with size growth and fade.

Parameters:

- `group`: Trail group.
- `m`: World to clip matrix.

### particleBurstGfx

```c
void particleBurstGfx(BurstGroup *g, float *m);
```

Draws the particles of a burst group.

Behavior:

- With flag bit 0x1 draws the stored positions; otherwise computes them from the group age.

Parameters:

- `g`: Burst group.
- `m`: World to clip matrix.

### particleStreamGfx

```c
void particleStreamGfx(StreamGroup *g, float *m);
```

Draws the particles of a stream group.

Behavior:

- Offsets each stored position by the info velocity and the particle age and draws the live, visible ones.

Parameters:

- `g`: Stream group.
- `m`: World to clip matrix.

### particleManualGfx

```c
void particleManualGfx(ManualGroup *g, float *matrix);
```

Draws the particles of a manual group.

Behavior:

- Projects through the group matrix, fades by the group age and queues the visible sprites in batches of 23.

Parameters:

- `g`: Manual group.
- `matrix`: World to clip matrix.

### particleRender

```c
void particleRender(int w, int h, unsigned int colour, float *a, float *b, float *c, float *d);
```

Queues one textured particle quad.

Behavior:

- Builds a packet in frame memory and appends its tag to gfxtag. The caller MUST have selected the texture and MUST pass corners that are already in screen coordinates.

Parameters:

- `w`: Texture width.
- `h`: Texture height.
- `colour`: Packed 0xAABBGGRR colour.
- `a`: First corner, screen x, y and depth.
- `b`: Second corner.
- `c`: Third corner.
- `d`: Fourth corner.

### glassRef

```c
static __inline__ void glassRef(void *addr, int count);
```

Appends a DMA tag that sends a block of memory by reference.

Behavior:

- Writes an id 48 tag to gfxtag and advances it. The block MUST stay unchanged until the frame has been sent.

Parameters:

- `addr`: Address of the block.
- `count`: Length of the block in quadwords.

### particleGlassGfx

```c
void particleGlassGfx(void *group, float *m);
```

Draws the shards of a glass group.

Behavior:

- For each shard, combines its world matrix with the player view matrix and queues the matrix, texture and vertex data for the microcode.

Parameters:

- `group`: Head slot of a glass group.
- `m`: Not used.

### particleGroupIsVisible

```c
int particleGroupIsVisible(ParticleList *g, int viewmask);
```

Tests whether a group may be drawn for the current player.

Behavior:

- Requires no start delay, a view mask that is 0 or holds the player, and, for a room culled group that has been ticked, a matching flag bit. Not built for US 1.1, which does the same test inline.

Parameters:

- `g`: Group slot.
- `viewmask`: Room visibility flag bit of the current player, 8 to 64.

Returns: Non-zero when visible.

### particleGfx

```c
void particleGfx(void);
```

Draws every visible particle group for the current player.

Behavior:

- Draws all groups in two passes, one per blend mode, and restores the depth buffer mode. It MUST run once per player view.

### particleGetClosestExplosion

```c
int particleGetClosestExplosion(float *point, float *pos, float *dist, float *rgb);
```

Original bug: In US 1.1 the previous nearest explosion is not kept as second when a nearer one is found.

Finds the explosion that lights a point the most among the two nearest.

Behavior:

- Considers explosions within EXPLOSION_MAX_DISTANCE and weights their sprite brightness by distance. The outputs are written only when one is found.

Parameters:

- `point`: Point to light.
- `pos`: Receives the explosion centre.
- `dist`: Receives the distance to it.
- `rgb`: Receives the light colour, each part capped at 1.

Returns: 1 when an explosion was found, otherwise 0.

---

## Related

- Uses: [particle_layout](../../include/particle_layout.md)
- Used By: none
- Related Blobs: none
