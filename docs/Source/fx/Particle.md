<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Imageproc) | [Up](Home) | [Next](Roomlight)

# Particle

Source: `src/fx/particle.c`

## Data

### struct ParticleList

```c
struct ParticleList
```

No docblock yet.

### struct ParticleTex

```c
struct ParticleTex
```

No docblock yet.

### struct ParticleExp

```c
struct ParticleExp
```

No docblock yet.

### struct PRGroup

```c
struct PRGroup
```

No docblock yet.

### struct PRTex

```c
struct PRTex
```

No docblock yet.

### struct PRTexName

```c
struct PRTexName
```

No docblock yet.

### struct PFree

```c
struct PFree
```

No docblock yet.

### struct PGet

```c
struct PGet
```

No docblock yet.

### struct PTypeInfo

```c
struct PTypeInfo
```

No docblock yet.

### struct PGroup

```c
struct PGroup
```

No docblock yet.

### struct Spark

```c
struct Spark
```

No docblock yet.

### struct SpriteSpark

```c
struct SpriteSpark
```

No docblock yet.

### struct ExplosionDef

```c
struct ExplosionDef
```

No docblock yet.

### struct ExplosionGroup

```c
struct ExplosionGroup
```

No docblock yet.

### struct Smoke

```c
struct Smoke
```

No docblock yet.

### struct Pulse

```c
struct Pulse
```

No docblock yet.

### struct ParticleInfo

```c
struct ParticleInfo
```

No docblock yet.

### struct BurstGroup

```c
struct BurstGroup
```

No docblock yet.

### struct GlassGroup

```c
struct GlassGroup
```

No docblock yet.

### struct GlassData

```c
struct GlassData
```

No docblock yet.

### struct GlassQuads

```c
struct GlassQuads
```

No docblock yet.

### struct TrailGroup

```c
struct TrailGroup
```

No docblock yet.

### struct BurstInfo

```c
struct BurstInfo
```

No docblock yet.

### struct StreamGroup

```c
struct StreamGroup
```

No docblock yet.

### struct TickGroup

```c
struct TickGroup
```

No docblock yet.

### struct DmaTag

```c
struct DmaTag
```

No docblock yet.

### struct ManualGroup

```c
struct ManualGroup
```

No docblock yet.

### struct GlassTexture

```c
struct GlassTexture
```

No docblock yet.

## Functions

### particleGetScale

```c
float particleGetScale(void);
```

No docblock yet.

### particleGetNum

```c
int particleGetNum(int n);
```

No docblock yet.

### particlePreload

```c
void particlePreload(void);
```

No docblock yet.

### particleRestart

```c
void particleRestart(void);
```

No docblock yet.

### particleReset

```c
void particleReset(void);
```

No docblock yet.

### particleEnd

```c
void particleEnd(void);
```

No docblock yet.

### particleprintlist

```c
void particleprintlist(ParticleList *p);
```

No docblock yet.

### particleprintsizes

```c
void particleprintsizes(void);
```

No docblock yet.

### particleFree

```c
void particleFree(ParticleList *pl);
```

No docblock yet.

### getlastinusedlist

```c
ParticleList *getlastinusedlist(int idx);
```

No docblock yet.

### particledebug

```c
void particledebug(void);
```

No docblock yet.

### getgroup

```c
void *getgroup(int type);
```

No docblock yet.

### particleSetViewmask

```c
void particleSetViewmask(int *p, int m);
```

No docblock yet.

### particleUpdateRate

```c
void particleUpdateRate(ParticleList *p, float rate);
```

No docblock yet.

### particleUpdatePos

```c
void particleUpdatePos(ParticleList *p, float *pos);
```

No docblock yet.

### particleUpdateGroundHeight

```c
void particleUpdateGroundHeight(float *p, float h);
```

No docblock yet.

### particleNewSparks

```c
PGroup *particleNewSparks(int owner, float *pos, float *dir);
```

No docblock yet.

### particleNewGunSparks

```c
PGroup *particleNewGunSparks(int owner, float *pos, float *dir);
```

No docblock yet.

### particleNewSpriteSparks

```c
PGroup *particleNewSpriteSparks(int owner, int type, float *pos, float *dir);
```

No docblock yet.

### particleNewExplosion

```c
ExplosionGroup *particleNewExplosion(int owner, int kind, float *pos, int source, float *a, float *b, int arg, int *target);
```

No docblock yet.

### particleNewSmoke

```c
PGroup *particleNewSmoke(int owner, float *pos);
```

No docblock yet.

### particleNewPulse

```c
PGroup *particleNewPulse(int owner, int in_type, float *pos, float *dir, int mask);
```

No docblock yet.

### particleNewRay

```c
PGroup *particleNewRay(int a, float *pos, float *vec, int d);
```

No docblock yet.

### particleNewTracer

```c
PGroup *particleNewTracer(int a, float *pos, float *vec, int d);
```

No docblock yet.

### particleNewTrail

```c
PGroup *particleNewTrail(int a, int index, float *pos, int in_rate);
```

No docblock yet.

### particleNewManual

```c
PGroup *particleNewManual(void *owner, int index, float *pos);
```

No docblock yet.

### particleNewBurst

```c
BurstGroup *particleNewBurst(int in_owner, int in_type, float *pos, int in_flag, float floor);
```

No docblock yet.

### particleNewStream

```c
PGroup *particleNewStream(int a, int in_index, float *pos, int in_flag, float height, int in_rate);
```

No docblock yet.

### particleNewGlass

```c
GlassGroup *particleNewGlass(int owner, int flags, int texture, int mode, float *a, float *b, float *c, float *d, float *hit, float *vec, float *colour, float *normal, float speed);
```

No docblock yet.

### particleTrailTick

```c
void particleTrailTick(TrailGroup *g);
```

No docblock yet.

### particleManualTick

```c
void particleManualTick(void *group);
```

No docblock yet.

### particleBurstTick

```c
void particleBurstTick(BurstGroup *group);
```

No docblock yet.

### particleStreamTick

```c
void particleStreamTick(StreamGroup *g);
```

No docblock yet.

### particleGlassTick

```c
void particleGlassTick(GlassGroup *g);
```

No docblock yet.

### particleTick

```c
void particleTick(void);
```

No docblock yet.

### particleSparkGroupGfx

```c
void particleSparkGroupGfx(void *group, int colour, float offset, float width, float *m);
```

No docblock yet.

### particleGunSparkGroupGfx

```c
void particleGunSparkGroupGfx(void *group, int colour, float offset, float width, float *m);
```

No docblock yet.

### particleSpriteSparkGroupGfx

```c
void particleSpriteSparkGroupGfx(void *group, int colour, float *matrix);
```

No docblock yet.

### particleExplosionTick

```c
void particleExplosionTick(ParticleExp *p);
```

No docblock yet.

### particleExplosionGfx

```c
void particleExplosionGfx(void *group, int colour, float *mat);
```

No docblock yet.

### particleSmokeGfx

```c
void particleSmokeGfx(void *group, int colour, float *matrix);
```

No docblock yet.

### particleTracerGfx

```c
void particleTracerGfx(void *group, int colour, float *m);
```

No docblock yet.

### particlePulseGfx

```c
void particlePulseGfx(void *group, float *m);
```

No docblock yet.

### particleRayGfx

```c
void particleRayGfx(void *group, int input, float *matrix);
```

No docblock yet.

### particleTrailGfx

```c
void particleTrailGfx(void *group, float *m);
```

No docblock yet.

### particleBurstGfx

```c
void particleBurstGfx(BurstGroup *g, float *m);
```

No docblock yet.

### particleStreamGfx

```c
void particleStreamGfx(StreamGroup *g, float *m);
```

No docblock yet.

### particleManualGfx

```c
void particleManualGfx(void *group, float *matrix);
```

No docblock yet.

### particleRender

```c
void particleRender(int w, int h, unsigned int colour, float *a, float *b, float *c, float *d);
```

No docblock yet.

### glassRef

```c
static __inline__ void glassRef(void *addr, int count);
```

No docblock yet.

### particleGlassGfx

```c
void particleGlassGfx(void *group, float *m);
```

No docblock yet.

### particleGroupIsVisible

```c
int particleGroupIsVisible(ParticleList *g, int viewmask);
```

No docblock yet.

### particleGfx

```c
void particleGfx(void);
```

No docblock yet.

### particleGetClosestExplosion

```c
int particleGetClosestExplosion(float *point, float *pos, float *dist, float *rgb);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
