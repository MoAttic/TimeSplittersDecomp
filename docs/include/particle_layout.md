<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pad_layout.md) | [Up](../Home.md) | [Next](player_layout.md)

# particle_layout

Source: `include/particle_layout.h`

## Data

### struct ParticleList

```c
struct ParticleList
```

Pointer hazard: A pointer stays meaningful only until the slot is freed; the slot is then reused for any group type. particleFree clears the registered owner handle, so holders without one MUST drop their pointer themselves.

One 6048-byte slot of the particle pool: the header every group type shares, its room list and the type payload.

Behavior:

- particleReset allocates 100 slots. The free list and the 16 per-type used lists link them; getgroup takes one, particleFree returns it, particleTick and particleGfx walk the pool as an array, and systems that hold a group handle move it or change its rate through this type.

Invariants:

- sizeof MUST stay 6048 bytes, the pool stride, and a free slot has type -1.

### struct PGroup

```c
struct PGroup
```

Common header of a particle group followed by a position and a direction, as used by the ray and tracer groups.

Behavior:

- Most particleNew constructors return their slot as a PGroup, which callers keep as a handle. particleNewRay, particleNewTracer, particleNewTrail, particleNewManual and particleNewStream also fill it through this type. The pool owns it; particleTick ages it and frees it when its type expires.

Note: pos and vec exist only for ray and tracer groups; other group types lay their own data over the same bytes. origin is set by trail, manual and stream groups only, among those built through this type.

### struct Spark

```c
struct Spark
```

A burst of up to 50 spark streaks flying ballistically from one point, used for both impact sparks and gun sparks.

Behavior:

- particleNewSparks (pool type 0, lifetime 0.4 s) and particleNewGunSparks (type 15, lifetime 0.3 s) fill it. particles are not stepped: each draw derives positions from the age, start velocity and a gravity term, and fades alpha over the lifetime. The pool frees it when the age reaches lifetime.

Invariants:

- count never exceeds 50.

### struct SpriteSpark

```c
struct SpriteSpark
```

A burst of up to 30 sprite sparks flying ballistically from one point, coloured by a pulse type.

Behavior:

- particleNewSpriteSparks fills a type 1 slot with a 0.4 s lifetime. Positions are computed at draw time from age, velocity and gravity; the pool frees the group when it expires.

Invariants:

- count never exceeds 30.

### struct ExplosionGroup

```c
struct ExplosionGroup
```

Original bug: particleGetClosestExplosion sums all EXPLOSION_PARTICLES entries of scale, but only count of them are initialised. In split screen count is scaled down, so the rest are stale bytes from the slot's earlier use and can change the reported light.

Pointer hazard: target is a raw pointer into the caller's data and is not tracked if that data goes away.

An explosion: a cluster of expanding sprites with staggered start times, plus the data needed to apply blast damage and light.

Behavior:

- particleNewExplosion fills a type 12 slot (at most 10 alive) with a 2.1 s lifetime. particleTick applies damage with particleExplosionTick, particleExplosionGfx draws it and particleGetClosestExplosion reads it to light objects. The pool frees it on expiry.

### struct Smoke

```c
struct Smoke
```

A small puff of rotating, rising smoke sprites at one point.

Behavior:

- particleNewSmoke fills a type 2 slot with 5 puffs (fewer in split screen) and a 2 s lifetime; particleSmokeGfx draws puff i starting at 0.1 s times i for 1.5 s. The pool frees it on expiry.

Invariants:

- count never exceeds 20, the size of angle.

### struct Pulse

```c
struct Pulse
```

A moving energy pulse drawn as a line of 20 rotating sprites along its direction of travel.

Behavior:

- particleNewPulse fills a type 14 slot with a 5 s lifetime for a bullet trail; particleTick advances it and reshuffles the sprite angles, particlePulseGfx draws it. owner lets the pool clear the bullet's handle when the slot is freed.

### struct ParticleInfo

```c
struct ParticleInfo
```

Static parameters of one kind of burst, stream, trail or manual particle effect: texture, blend mode, timing, colour, size and motion.

Behavior:

- Entries of the particleinfos table, indexed by the group type of a slot. The data is read-only.

### struct BurstGroup

```c
struct BurstGroup
```

Up to 100 particles thrown from one point at once, either following straight paths or falling and bouncing on a floor.

Behavior:

- particleNewBurst fills a type 4 slot from particleinfos; particleBurstTick integrates it when flags bit 0 is set, particleBurstGfx draws it. The pool frees it when the age reaches lifetime.

Invariants:

- count MUST NOT exceed 100; it comes from the particleinfos entry and is not checked.

### struct GlassGroup

```c
struct GlassGroup
```

Pointer hazard: The code follows child three times without a null check, so a head MUST have its full child chain.

One pool slot of a shattering pane: the first holds the header and 80 shard matrices, its three child slots hold vertex, texture coordinate and motion data.

Behavior:

- particleNewGlass takes a type 7 slot, which getgroup chains to three child slots (types 8 to 10). Their matrix areas are reused as GlassQuads, GlassQuads and GlassData. particleGlassTick and particleGlassGfx walk the chain. The head expires after 1.7 s and freeing it frees the children; at most 12 heads exist.

### struct TrailGroup

```c
struct TrailGroup
```

A moving emitter that leaves up to 100 particles along its path, such as a smoke or debris trail.

Behavior:

- particleNewTrail fills a type 6 slot (at most 10 alive); specialfx.c moves its origin, particleTrailTick appends particles at the current origin and particleTrailGfx draws them. The group frees itself when its rate is 0 and either it never emitted or lifetime has passed since the last emission.

Invariants:

- count never exceeds 100.

Note: The arrays are not reused: once 100 particles exist no more are emitted.

### struct StreamGroup

```c
struct StreamGroup
```

A continuous emitter whose particles occupy a 100-entry ring buffer, such as a fountain or jet.

Behavior:

- particleNewStream fills a type 5 slot; particleStreamTick emits from origin at rate and integrates velocity and gravity, particleStreamGfx draws live entries. It frees itself once rate is 0 and either nothing was emitted or the newest particle has outlived lifetime.

Invariants:

- count and the write position stay within 0 to 100.

### struct ParticleTex

```c
struct ParticleTex
```

Entry of the particletextures table: a particle texture's name, pixel size and loaded texture number.

Behavior:

- Static table of 11 entries. particlePreload queues the names, particleRestart fills tex through the PRTex view, and the draw functions read the size and number.

### struct PTypeInfo

```c
struct PTypeInfo
```

Allocation and expiry rules for one of the 16 particle pool types.

Behavior:

- Entries of the static particletypeinfos table, read by getgroup and particleTick.

### struct ExplosionDef

```c
struct ExplosionDef
```

Colour and size of one kind of explosion.

Behavior:

- Entries of the static explosiondefs table (6 kinds), indexed by ExplosionGroup kind.

### struct GlassData

```c
struct GlassData
```

Per-shard colour and motion state of a shattering pane, stored in the third child slot of the glass group.

Behavior:

- Overlays GlassGroup matrix of that slot. particleNewGlass sets the header words and colours, glassSetQuad is given it to set shard motion, particleGlassTick animates it and particleGlassGfx reads colour, texture and program.

Invariants:

- count is 80, matching the array sizes.

### struct GlassQuads

```c
struct GlassQuads
```

Four 4-float vertices for each of 80 glass shards.

Behavior:

- Overlays GlassGroup matrix of the first child slot (positions) and of the second (texture coordinates). glassSetQuad fills them and particleGlassGfx copies them into the DMA packet.

### struct ManualGroup

```c
struct ManualGroup
```

A group of up to 100 sprites whose positions, colours, spins and transform are set by the owning effect rather than simulated.

Behavior:

- particleNewManual fills a type 11 slot; specialfx.c then writes matrix, pos, colour and spin. particleManualTick does nothing, particleManualGfx draws it, and the pool frees it when the age reaches lifetime.

Invariants:

- count MUST NOT exceed 100.

Note: The constructor does not initialise matrix, pos, colour or spin, so the owner MUST set them before the first draw.

### struct ParticlePlayer

```c
struct ParticlePlayer
```

The particle code's view of the current player record: player index, field of view and camera matrices.

Behavior:

- currentplayer points at the player being rendered; the particle code only reads it.

Note: The matrix names are swapped with respect to use: view (offset 1760) is used as the projection matrix and projection (offset 1764) as the world-to-view matrix, matching CamPlayer.

## Functions

None.

---

## Related

- Uses: [dmatag](dmatag.md), [preload_layout](preload_layout.md), [texbuf](texbuf.md)
- Used By: [particle](../src/fx/particle.md)
- Related Blobs: none
