#ifndef PARTICLE_LAYOUT_H
#define PARTICLE_LAYOUT_H

#include "dmatag.h"

/**
 * List-and-control view of a particle pool slot, giving the flags, spawn origin, emit rate, view mask, start delay and
 * next link that the handle functions and list walkers use.
 * @behavior Overlays the 6048-byte slots allocated by particleReset. It heads freepgroups and the 16 per-type
 * usedpgroups lists. particleUpdateRate and particleUpdatePos write through it on handles held by other systems;
 * particleGroupIsVisible (versions other than US 1.1) and particleGetClosestExplosion read through it. The pool owns
 * the storage, not the holder of a pointer.
 * @hazard A pointer stays meaningful only until the slot is freed; the slot is then reused for any group type.
 * particleFree clears the registered owner handle, so holders without one MUST drop their pointer themselves.
 */
typedef struct ParticleList {
    /** Pool type and group type words; see PGroup. Not accessed through this type. */
    unsigned char pad0[8];
    /**
     * Group flag bits. 0x4 enables room-based view culling, 0x8 to 0x40 mark visibility to players 0 to 3, 0x80 marks
     * that particleTick has processed the group.
     */
    unsigned int flags;
    /** Age, lifetime, owner and count words. Not accessed through this type. */
    unsigned char padc[16];
    /**
     * Group origin (x, y, z) in world units, at the same place as PGroup origin. Written by particleUpdatePos and read
     * as the explosion centre.
     */
    float x, y, z;
    /** Ground height or floor word. Not accessed through this type. */
    unsigned char pad28[4];
    /**
     * Particles emitted per second by stream and trail groups. particleUpdateRate stores it scaled for the number of
     * local players.
     */
    int rate;
    /** Bit mask of local player indices that may draw the group; 0 means all. */
    int viewmask;
    /**
     * Start delay in seconds despite the name. particleTick zeroes it once the age reaches it; a group with a non-zero
     * value is not drawn.
     */
    float fade;
    /** Busy flag, child link and previous link of the pool slot; see PGet. */
    unsigned char pad38[12];
    /** Next slot in the free list or in the per-type used list; null at the end. */
    struct ParticleList *next;
} ParticleList;

/**
 * Damage-tick view of an explosion group, naming the words that particleExplosionTick forwards to explosionDamage.
 * @behavior Overlays the same pool slot as ExplosionGroup; particleTick casts type 12 slots to it each frame after
 * their start delay. It owns nothing and only reads values that particleNewExplosion stored.
 * @hazard The names do not describe the contents. In particular the field called radius is the group age.
 */
typedef struct {
    /** Pool type, group type and flag words. Not accessed through this type. */
    unsigned char pad0[12];
    /** Age of the explosion in seconds (ExplosionGroup time), passed as the time argument of explosionDamage. */
    float radius;
    /** Lifetime, owner and count words. Not accessed through this type. */
    unsigned char pad10[12];
    /** Blast centre in world units (ExplosionGroup origin). */
    float pos[3];
    /** Floor, rate, view mask, delay, links, rooms and kind. Not accessed through this type. */
    unsigned char pad28[932 - 40];
    /** ExplosionGroup source (the bullet type at the callers in bullet.c), which selects the damage radius. */
    int param6;
    /** ExplosionGroup vector a; its address is passed as the int hitType argument of explosionDamage. */
    float vec936[3];
    /** ExplosionGroup vector b; its address is passed as an argument explosionDamage does not use. */
    float vec948[3];
    /** ExplosionGroup arg, passed on as the source prop of the damage. */
    int param9;
    /** ExplosionGroup target pointer, passed as the first argument of explosionDamage, which ignores it. */
    int param4;
} ParticleExp;

/**
 * Initialisation view of one 6048-byte particle pool slot, used to build the free list when the particle system
 * restarts.
 * @behavior particleReset allocates 100 slots (0x93a80 bytes) with memAlloc; particleRestart zeroes them, marks each
 * free and links them into one doubly linked list that becomes freepgroups. particleEnd only drops the pool pointer,
 * and not during a restart.
 * @invariant The pool holds exactly 100 slots, and a free slot has type -1.
 */
typedef struct PRGroup {
    /** Pool type: index into particletypeinfos and usedpgroups, or -1 while the slot is free. */
    int type;
    /** Owner handle and per-group header words. Only zeroed by the memset in particleRestart. */
    unsigned char pad4[52];
    /** Busy flag that stops getgroup recycling a slot while it is being set up (PGet busy). Set to 0 here. */
    int active;
    /** Link to the child slot (PGet child, PFree link). Set to null here. */
    int unk3c;
    /** Previous slot in the list; null at the head. */
    struct PRGroup *prev;
    /** Next slot in the list; null at the tail. */
    struct PRGroup *next;
    /** Type-specific payload: room list and particle arrays. */
    unsigned char pad48[6048 - 72];
} PRGroup;

/**
 * Entry of the particletextures table seen as a name and a texture number, for resolving the textures at restart.
 * @behavior The prtextures symbol aliases particletextures (see ParticleTex). particleRestart looks up each of the 11
 * names with preloadGetTexName and stores the resulting texture number, then copies some into the smoke, spark,
 * explosion, ray and tracer globals.
 */
typedef struct {
    /** Texture name string from the static table. */
    char *name;
    /** Texture width and height (ParticleTex w and h); not accessed through this type. */
    int pad4[2];
    /** Texture number for dlSelectTextureKick. Holds -1 in the initial data until particleRestart fills it. */
    int tex;
} PRTex;

/**
 * View of the record returned by preloadGetTexName, exposing only the word holding the loaded texture number.
 * @behavior particleRestart reads it at once to fill particletextures and keeps no pointer to it. The preload system
 * owns the record.
 * @hazard particleRestart does not check the returned pointer for null.
 */
typedef struct {
    /** The first 20 bytes of the preload record; not read here. */
    int pad0[5];
    /** Texture number copied into the particle texture table. */
    int tex;
} PRTexName;

/**
 * View of a pool slot used to release it: the type, owner handle address, child link and list links.
 * @behavior particleFree unlinks the slot from its usedpgroups list, clears the caller's handle through owner, pushes
 * the slot on the free list, sets type to -1 and then frees the child chain. A null or already free slot is ignored.
 * @hazard owner is the address of a handle variable held by another system. That variable MUST stay valid while the
 * group lives, or the holder MUST clear owner (slot word 5, as bullet.c does) first.
 */
typedef struct PFree {
    /** Pool type, or -1 when free. Type 12 (explosion) also calls enemyRemoveFromExplosionList, which is empty. */
    int type;
    /** Group header words that freeing does not touch. */
    unsigned char pad4[16];
    /**
     * Address of the handle that points at this group, or null. particleFree stores 0 through it and clears the field.
     */
    struct PFree **owner;
    /** Remaining header words and busy flag; not accessed here. */
    unsigned char pad18[36];
    /** Child slot freed recursively with this one, or null. */
    struct PFree *link;
    /** Previous slot in the current list; null at the head. */
    struct PFree *prev;
    /** Next slot in the current list; null at the tail. */
    struct PFree *next;
} PFree;

/**
 * View of a pool slot used by getgroup to take it off the free list, chain it on a per-type used list and attach its
 * child slots.
 * @behavior getgroup returns a slot with type set, view mask, owner and child cleared, and child slots allocated
 * recursively as particletypeinfos directs. When the type is at its limit the last slot of that type is freed first;
 * when the free list is empty the last non-busy slot of the lowest-numbered type with one is recycled. New slots go at
 * the head of the used list, so the tail is the oldest.
 * @note In US 1.1 the recycle search calls exit(0) after trying all 16 types; other versions have no bound.
 */
typedef struct PGet {
    /** Pool type, set to the value passed to getgroup. */
    int type;
    /** Group header words that allocation does not touch. */
    unsigned char pad4[16];
    /** Owner handle address (PFree owner), cleared here; the group constructor may set it afterwards. */
    int owner;
    /** Origin, height and rate words left for the constructor. */
    unsigned char pad18[24];
    /** View mask (ParticleList viewmask), reset to 0 so all players see the group. */
    int mask;
    /** Start delay word; left as the previous user of the slot had it until a constructor writes it. */
    unsigned char pad34[4];
    /** 1 while getgroup is filling the slot and allocating its child, so recycling skips it; 0 afterwards. */
    int busy;
    /** Head of the child slot chain for multi-slot types such as glass, or null. */
    struct PGet *child;
    /** Previous slot in the used or free list. */
    struct PGet *prev;
    /** Next slot in the used or free list. */
    struct PGet *next;
} PGet;

/**
 * Common header of a particle group followed by a position and a direction, as used by the ray and tracer groups.
 * @behavior Most particleNew constructors return their slot as a PGroup, which callers keep as a handle.
 * particleNewRay, particleNewTracer, particleNewTrail, particleNewManual and particleNewStream also fill it through
 * this type. The pool owns it; particleTick ages it and frees it when its type expires.
 * @note pos and vec exist only for ray and tracer groups; other group types lay their own data over the same bytes.
 * origin is set by trail, manual and stream groups only, among those built through this type.
 */
typedef struct {
    /** Pool type index (PGet type). */
    int pad0;
    /** Index into particleinfos for trail, manual and stream groups; -1 for ray and tracer groups. */
    int groupType;
    /**
     * Group flag bits: 0x4 room culling, 0x8 to 0x40 visible to players 0 to 3, 0x80 processed. Bit 0x1 on a stream
     * records its constructor flag, which no stream code reads.
     */
    int flags;
    /** Age in seconds. */
    float time;
    /** Seconds the group lasts, for the types that expire by age. */
    float lifetime;
    /** Address of the handle that particleFree clears, or 0. */
    int owner;
    /** Number of live particles. Ray and tracer groups set it to 0. */
    int count;
    /** Spawn point in world units for trail, manual and stream groups. */
    float origin[3];
    /**
     * Height given to particleNewStream, 0 for manual groups; particleUpdateGroundHeight writes this word. No reader
     * was found for stream or manual groups.
     */
    float groundHeight;
    /** Particles per second for stream and trail groups; 0 otherwise. */
    int rate;
    /** Local players that may draw the group, one bit per player index; 0 means all. */
    int mask;
    /** Start delay in seconds, copied from ParticleInfo fade for trail, manual and stream groups. */
    float fade;
    /** Pool links (bytes 56 to 71) and room list (from byte 72). */
    unsigned char pad38[928 - 0x38];
    /** Start point of a ray or tracer. particleTick moves a tracer by vec each frame. */
    float pos[3];
    /** Direction and length of a ray or tracer, in world units. */
    float vec[3];
} PGroup;

/**
 * A burst of up to 50 spark streaks flying ballistically from one point, used for both impact sparks and gun sparks.
 * @behavior particleNewSparks (pool type 0, lifetime 0.4 s) and particleNewGunSparks (type 15, lifetime 0.3 s) fill it.
 * particles are not stepped: each draw derives positions from the age, start velocity and a gravity term, and fades
 * alpha over the lifetime. The pool frees it when the age reaches lifetime.
 * @invariant count never exceeds 50.
 */
typedef struct {
    /** pad0 is the pool type, groupType is -1 and flags is 4 (room culled). */
    int pad0, groupType, flags;
    /** time is the age in seconds; lifetime is the duration in seconds. */
    float time, lifetime;
    /**
     * owner is the handle address to clear on free (callers pass 0); count is the number of sparks, scaled down in
     * split screen.
     */
    int owner, count;
    /** Not set by the spark constructors; pos holds the spawn point. */
    float origin[3], groundHeight;
    /** rate and the view mask; both 0 at creation, though gun.c then restricts gun sparks to the firing player. */
    int rate, mask;
    /** Start delay word. Sparks constructor zeroes it; particleNewGunSparks does not write it. */
    float fade;
    /**
     * pad38 is the pool links; rooms is the room list built by bgCalcRoomArray from the streak bounds and used for
     * culling.
     */
    unsigned char pad38[16], rooms[928 - 72];
    /**
     * pos is the spawn point in world units; velocity holds the start velocity of each spark in world units per second.
     */
    float pos[3], velocity[50][3];
} Spark;

/**
 * A burst of up to 30 sprite sparks flying ballistically from one point, coloured by a pulse type.
 * @behavior particleNewSpriteSparks fills a type 1 slot with a 0.4 s lifetime. Positions are computed at draw time from
 * age, velocity and gravity; the pool frees the group when it expires.
 * @invariant count never exceeds 30.
 */
typedef struct {
    /** pad0 is the pool type, groupType is -1 and flags is 4 (room culled). */
    int pad0, groupType, flags;
    /** Age and lifetime in seconds. */
    float time, lifetime;
    /** Handle address to clear on free, and the number of sparks after split-screen scaling. */
    int owner, count;
    /** Not set by the constructor. */
    float origin[3], groundHeight;
    /** rate and view mask, the rate being 0. */
    int rate, mask;
    /** Start delay, set to 0. */
    float fade;
    /** Pool links and the room list used for culling. */
    unsigned char pad38[16], rooms[928 - 72];
    /** Index into pulsedefs that picks the sprite colour. */
    int type;
    /** pos is the spawn point in world units; velocity holds each spark's start velocity in units per second. */
    float pos[3], velocity[30][3];
} SpriteSpark;

#ifdef VERSION_US_1_1
#define EXPLOSION_PARTICLES 70
#else
#define EXPLOSION_PARTICLES 69
#endif

/**
 * An explosion: a cluster of expanding sprites with staggered start times, plus the data needed to apply blast damage
 * and light.
 * @behavior particleNewExplosion fills a type 12 slot (at most 10 alive) with a 2.1 s lifetime. particleTick applies
 * damage through the ParticleExp view, particleExplosionGfx draws it and particleGetClosestExplosion reads it to light
 * objects. The pool frees it on expiry.
 * @bug particleGetClosestExplosion sums all EXPLOSION_PARTICLES entries of scale, but only count of them are
 * initialised. In split screen count is scaled down, so the rest are stale bytes from the slot's earlier use and can
 * change the reported light.
 * @hazard target is a raw pointer into the caller's data and is not tracked if that data goes away.
 */
typedef struct {
    /** pad is the pool type, type is the group type (-1) and flags is 4 (room culled). */
    int pad, type, flags;
    /** time is the age in seconds and lifetime the duration. */
    float time, lifetime;
    /** Handle address to clear on free (callers pass 0) and the number of sprites. */
    int owner, count;
    /** origin is the blast centre in world units. floor is not set. */
    float origin[3], floor;
    /** rate (0) and the view mask. */
    int rate, mask;
    /** Start delay, set to 0. */
    float fade;
    /** pad38 is the pool links; rooms is the room list for culling. */
    int pad38[4], rooms[214];
    /**
     * kind indexes explosiondefs for colour and size; source is passed to explosionDamage to choose the blast radius
     * (the bullet type at bullet.c callers).
     */
    int kind, source;
    /**
     * Two vectors copied from the caller (bullet position and direction at bullet.c callers), passed on to
     * explosionDamage, which does not use them for damage direction.
     */
    float a[3], b[3];
    /**
     * arg is the source prop or owner credited with the damage; target is kept only when the word at index 4 of the
     * caller's pointer has bit 0x10, otherwise null.
     */
    int arg, *target;
    /**
     * pos is each sprite's position; scale is its start delay in seconds (up to 0.5 for the first third, up to 1 for
     * the rest). Each sprite is visible for 0.5 s after that delay.
     */
    float pos[EXPLOSION_PARTICLES][3], scale[EXPLOSION_PARTICLES];
} ExplosionGroup;

/**
 * A small puff of rotating, rising smoke sprites at one point.
 * @behavior particleNewSmoke fills a type 2 slot with 5 puffs (fewer in split screen) and a 2 s lifetime;
 * particleSmokeGfx draws puff i starting at 0.1 s times i for 1.5 s. The pool frees it on expiry.
 * @invariant count never exceeds 20, the size of angle.
 */
typedef struct {
    /** pad0 is the pool type, groupType is -1 and flags is 4 (room culled). */
    int pad0, groupType, flags;
    /** Age and lifetime in seconds. */
    float time, lifetime;
    /** Handle address to clear on free and the number of puffs. */
    int owner, count;
    /** Not set by the constructor. */
    float origin[3], groundHeight;
    /** rate (0) and the view mask. */
    int rate, mask;
    /** Start delay, set to 0. */
    float fade;
    /** Pool links and the room list used for culling. */
    unsigned char pad38[16], rooms[928 - 72];
    /**
     * pos is the puff centre; pad is unused; angle is each puff's random spin rate in degrees per second (-90 to 90),
     * whose magnitude also sets how fast it rises.
     */
    float pos[3], pad[2], angle[20];
} Smoke;

/**
 * A moving energy pulse drawn as a line of 20 rotating sprites along its direction of travel.
 * @behavior particleNewPulse fills a type 14 slot with a 5 s lifetime for a bullet trail; particleTick advances it and
 * reshuffles the sprite angles, particlePulseGfx draws it. owner lets the pool clear the bullet's handle when the slot
 * is freed.
 */
typedef struct {
    /** pad0 is the pool type, groupType is -1 and flags is 0 (never room culled). */
    int pad0, groupType, flags;
    /** Age and lifetime in seconds. */
    float time, lifetime;
    /** Address of the handle to clear on free and the sprite count, fixed at 20. */
    int owner, count;
    /** Not set by the constructor; pos is used. */
    float origin[3], groundHeight;
    /** rate (0) and mask, the players that may see it, one bit per player index. */
    int rate, mask;
    /** Start delay, set to 0. */
    float fade;
    /** Pool links and room list area, unused because the group is not culled. */
    unsigned char pad[928 - 56];
    /** Index into pulsedefs for colour and texture. */
    int type;
    /**
     * pos is the head position, dir the per-frame movement which also spaces the sprites, angle each sprite's rotation
     * in degrees.
     */
    float pos[3], dir[3], angle[20];
} Pulse;

/**
 * Static parameters of one kind of burst, stream, trail or manual particle effect: texture, blend mode, timing, colour,
 * size and motion.
 * @behavior Entries of the particleinfos table, indexed by the group type of a slot. The data is read-only; BurstInfo
 * is a second view of the same entries.
 */
typedef struct {
    /**
     * texture indexes particletextures; blend is the dlSetBlend mode of the draw pass that renders the group (2 or 3 in
     * US 1.1, 1 or 2 otherwise).
     */
    int texture, blend;
    /** Particles in a burst or manual group before split-screen scaling. */
    int count;
    /**
     * Seconds a particle (or a burst or manual group) lasts. A trail group lasts lifetime plus duration after its last
     * emission.
     */
    float lifetime;
    /** Not read through this type or through BurstInfo. */
    int pad10[2];
    /**
     * fadeIn is the fade-in time in seconds, also used by trails to stagger drawn particle ages; duration is the
     * fade-out time at the end of lifetime.
     */
    float fadeIn, duration;
    /** Base colour 0x00BBGGRR; alpha is added at draw time. Manual groups use their own per-particle colours. */
    unsigned int colour;
    /** Width of the random range of the per-particle spin rate, in degrees per second, centred on 0. */
    float spread;
    /**
     * size is the sprite half-size before division by clip depth; growthX and growthY scale width and height by 1 plus
     * a factor times the life fraction (manual groups use age).
     */
    float size, growthX, growthY;
    /** Added to vertical velocity: each frame step for bursts, per second for streams, once at emission for trails. */
    float gravity;
    /**
     * velocity is the mean start velocity; variation is the width of the random range around it. Bursts apply them per
     * frame step, streams per second.
     */
    float velocity[3], variation[3];
    /** Per-axis displacement of a trail particle per degree of accumulated spin. */
    float trailOffset[3];
    /** Read as BurstInfo friction and bounce. */
    int pad5c[2];
    /** Start delay in seconds given to new groups of this kind, despite the name. */
    float fade;
} ParticleInfo;

/**
 * Up to 100 particles thrown from one point at once, either following straight paths or falling and bouncing on a
 * floor.
 * @behavior particleNewBurst fills a type 4 slot from particleinfos; particleBurstTick integrates it when flags bit 0
 * is set, particleBurstGfx draws it. The pool frees it when the age reaches lifetime.
 * @invariant count MUST NOT exceed 100; it comes from the particleinfos entry and is not checked.
 */
typedef struct {
    /** pad is the pool type, type indexes particleinfos, flags bit 0 selects floor physics. */
    int pad, type, flags;
    /** Age and lifetime in seconds. */
    float time, lifetime;
    /** Handle address to clear on free and the number of particles. */
    int owner, count;
    /** origin is the spawn point; floor is the height particles bounce on when bit 0 of flags is set. */
    float origin[3], floor;
    /** rate (0) and the view mask. */
    int rate, mask;
    /** Start delay copied from the ParticleInfo entry. */
    float fade;
    /** Pool links and room list area, unused because bursts are not room culled. */
    unsigned char pad38[928 - 56];
    /**
     * Particle positions, 16 bytes apart so a simulated position can be transformed directly; without physics they stay
     * at the spawn point.
     */
    float pos[100][4];
    /** velocity is per particle movement per frame step; offset is each particle's spin rate in degrees per second. */
    float velocity[100][3], offset[100];
} BurstGroup;

/**
 * One pool slot of a shattering pane: the first holds the header and 80 shard matrices, its three child slots hold
 * vertex, texture coordinate and motion data.
 * @behavior particleNewGlass takes a type 7 slot, which getgroup chains to three child slots (types 8 to 10). Their
 * matrix areas are reused as GlassQuads, GlassQuads and GlassData. particleGlassTick and particleGlassGfx walk the
 * chain. The head expires after 1.7 s and freeing it frees the children; at most 12 heads exist.
 * @hazard The code follows next three times without a null check, so a head MUST have its full child chain.
 */
typedef struct GlassGroup {
    /**
     * type is the pool type, index is -1, flags holds 0x4 for room culling and, on the head, 0x100 for the variant with
     * reflected shard direction and grey tint. Children get flags 4 in US 1.1 and 0 otherwise.
     */
    int type, index, flags;
    /** age in seconds and life, 1.7 on the head and 0 on children. */
    float age, life;
    /** owner is the handle address to clear on free (bg.c passes 0); state is set to 0 and not otherwise read. */
    int owner, state;
    /** Neither origin nor floor is written by the glass code. */
    float origin[3], floor;
    /** rate is 0; mask is the view mask. */
    int rate, mask;
    /** Start delay, set to 0. */
    float fade;
    /** Busy word of the pool slot; not accessed by the glass code. */
    int pad38;
    /** Next slot of the chain (the pool child link). */
    struct GlassGroup *next;
    /** pad40 is the pool list links; rooms is the room list, filled for the head and in US 1.1 for the children too. */
    unsigned char pad40[8], rooms[928 - 72];
    /**
     * On the head, the world matrix of each shard, translation in elements 12 to 14. On child slots, raw storage for
     * GlassQuads or GlassData.
     */
    float matrix[80][16];
} GlassGroup;

/**
 * A moving emitter that leaves up to 100 particles along its path, such as a smoke or debris trail.
 * @behavior particleNewTrail fills a type 6 slot (at most 10 alive); specialfx.c moves its origin, particleTrailTick
 * appends particles at the current origin and particleTrailGfx draws them. The group frees itself when its rate is 0
 * and either it never emitted or lifetime has passed since the last emission.
 * @invariant count never exceeds 100.
 * @note The arrays are not reused: once 100 particles exist no more are emitted.
 */
typedef struct {
    /** pad is the pool type, type indexes particleinfos, flags is 0. */
    int pad, type, flags;
    /** time is the group age in seconds; lifetime is the particle lifetime plus fade-out time. */
    float time, lifetime;
    /** Address of the handle to clear on free and the number of particles emitted. */
    int owner, count;
    /** origin is the current emitter position; floor is not used. */
    float origin[3], floor;
    /** Particles per second after split-screen scaling; 0 stops emission. */
    int rate;
    /** View mask, start delay, pool links and unused room area. */
    unsigned char pad30[928 - 48];
    /** Emitter position at the time each particle was emitted. */
    float pos[100][3];
    /** Spin rate of each particle in degrees per second. */
    float offset[100];
    /** Velocity of each particle in world units per second. */
    float velocity[100][3];
    /** Group age at the most recent emission. */
    float last;
} TrailGroup;

/**
 * Second view of a particleinfos entry naming the words burst physics needs: gravity, floor friction and bounce.
 * @behavior particleBurstTick casts the particleinfos table to it and indexes by group type, so it MUST stay the same
 * size as ParticleInfo (104 bytes).
 */
typedef struct {
    /** The first 13 words (ParticleInfo texture to growthY); not read through this type. */
    int pad[13];
    /** Added to the vertical velocity each frame step. */
    float gravity;
    /** ParticleInfo velocity, variation and trailOffset; not read through this type. */
    int pad38[9];
    /**
     * friction multiplies the horizontal velocity on each floor hit; bounce multiplies the reversed vertical velocity.
     */
    float friction, bounce;
    /** ParticleInfo fade (start delay); not read through this type. */
    int pad64;
} BurstInfo;

/**
 * A continuous emitter whose particles occupy a 100-entry ring buffer, such as a fountain or jet.
 * @behavior particleNewStream fills a type 5 slot; particleStreamTick emits from origin at rate and integrates velocity
 * and gravity, particleStreamGfx draws live entries. It frees itself once rate is 0 and either nothing was emitted or
 * the newest particle has outlived lifetime.
 * @invariant count and the write position stay within 0 to 100.
 */
typedef struct {
    /**
     * pad is the pool type, type indexes particleinfos, flags bit 0 records the constructor flag and is not read by
     * stream code.
     */
    int pad, type, flags;
    /** time is the group age; lifetime is the particle lifetime in seconds. */
    float time, lifetime;
    /** Address of the handle to clear on free and the number of ring entries in use. */
    int owner, count;
    /** origin is the emitter position, moved with particleUpdatePos; floor is the height argument, not read. */
    float origin[3], floor;
    /** Particles per second; changed with particleUpdateRate. */
    int rate;
    /** View mask, start delay, pool links and unused room area. */
    unsigned char pad30[928 - 48];
    /** Fractional ring write position, wrapped by subtracting 100. */
    float cursor;
    /** Position and velocity of each particle in world units and units per second. */
    float pos[100][3], velocity[100][3];
    /** start is the group age when each particle was emitted; offset is its spin rate in degrees per second. */
    float start[100], offset[100];
} StreamGroup;

/**
 * Whole-slot view of a particle group used by the per-frame update and draw loops to age, cull and dispatch every type.
 * @behavior particleTick and particleGfx index the 100 pool slots as this type; particleTick also casts each slot to
 * the type-specific view. It skips free slots, counts the start delay, expires types flagged in particletypeinfos and
 * refreshes visibility.
 * @invariant sizeof MUST stay 6048 bytes, the pool stride.
 */
typedef struct {
    /**
     * type is the pool type (-1 when free) and selects the handler; index is the particleinfos index for trail, burst,
     * manual and stream groups.
     */
    int type, index;
    /**
     * 0x1 burst physics or stream flag, 0x2 and 0x4 enable room visibility tests, 0x8 to 0x40 visible to players 0 to
     * 3, 0x80 processed, 0x100 glass variant. A group with only 0x2 and no visible bit is not updated.
     */
    int flags;
    /** age in seconds and life, the age at which expiring types are freed. */
    float age, life;
    /** Owner, count, origin, height and rate words; see PGroup. */
    unsigned char pad14[28];
    /**
     * Local players that may draw the group; 0 means all. A single-bit mask lets pulses and tracers be moved and drawn
     * in their first frame.
     */
    unsigned int viewmask;
    /**
     * Seconds before the group starts; subtracted from age and zeroed when reached. Update and draw are skipped until
     * then.
     */
    float delay;
    /** Pool busy flag, child and list links. */
    unsigned char pad38[16];
    /** Room list passed to bgIsAnyRoomsVisibleByPlayer for culled groups. */
    int rooms[(928 - 72) / 4];
    /** Type-specific payload from byte 928. */
    /**
     * The type-specific tail of a particle slot, read according to the pool type.
     * @behavior Shares the pool slot's lifetime. Only pulse (also for sprite sparks), explosion and tracer members are
     * used; other types are reached by casting the whole slot.
     */
    union {
        /** Valid for pulse groups (type 14); its type word is also read for sprite spark groups (type 1). */
        /**
         * Pulse payload updated by particleTick: colour type, position, velocity and sprite angles.
         * @behavior Same bytes as Pulse type, pos, dir and angle, written by particleNewPulse.
         */
        struct {
            /** Index into pulsedefs for colour and texture. */
            int type;
            /** pos advances by vel each frame; the 20 angle entries are re-randomised in degrees when time passes. */
            float pos[3], vel[3], angle[20];
        } pulse;
        /** Valid for explosion groups (type 12). */
        /**
         * Explosion payload read when drawing and lighting: the explosion kind.
         * @behavior Same word as ExplosionGroup kind.
         */
        struct {
            /** Index into explosiondefs for colour and size. */
            int kind;
        } explosion;
        /** Valid for tracer groups (type 3). */
        /**
         * Tracer payload moved by particleTick each frame.
         * @behavior Same bytes as PGroup pos and vec, written by particleNewTracer.
         */
        struct {
            /**
             * pos is the streak start and vel the per-frame movement, also giving the streak direction; vel is scaled
             * by 1.2 in the EU version.
             */
            float pos[3], vel[3];
        } tracer;
        /** Sizes the union to the rest of the 6048-byte slot; not accessed by name. */
        unsigned char storage[6048 - 928];
    } data;
} TickGroup;

/**
 * Entry of the particletextures table: a particle texture's name, pixel size and loaded texture number.
 * @behavior Static table of 11 entries. particlePreload queues the names, particleRestart fills tex through the PRTex
 * view, and the draw functions read the size and number.
 */
typedef struct {
    /** Texture name passed to the preload system. */
    char *name;
    /**
     * w and h are the texture size in pixels, used for sprite texture coordinates; tex is the loaded texture number, -1
     * until restart.
     */
    int w, h, tex;
} ParticleTex;

/**
 * Allocation and expiry rules for one of the 16 particle pool types.
 * @behavior Entries of the static particletypeinfos table, read by getgroup and particleTick.
 */
typedef struct {
    /**
     * A pointer-sized value in the data, not a texture number as far as use shows; it is not read by the particle code.
     */
    int textureId;
    /** Pool type of a second slot allocated with each group, or -1. Only glass chains: 7 to 8 to 9 to 10. */
    int child;
    /** Despite the name, non-zero means particleTick frees the group once its age reaches its lifetime. */
    int respawns;
    /** Most groups of this type alive at once, or -1 for no limit; at the limit the oldest is freed. */
    int max;
} PTypeInfo;

/**
 * Colour and size of one kind of explosion.
 * @behavior Entries of the static explosiondefs table (6 kinds), indexed by ExplosionGroup kind.
 */
typedef struct {
    /** Sprite and light colour 0x00BBGGRR. */
    int colour;
    /**
     * Sprite size factor before perspective division; divided by 500 it gives the spread of sprite positions in world
     * units.
     */
    float radius;
} ExplosionDef;

/**
 * Per-shard colour and motion state of a shattering pane, stored in the third child slot of the glass group.
 * @behavior Overlays GlassGroup matrix of that slot. particleNewGlass sets the header words and colours, glassSetQuad
 * is given it to set shard motion, particleGlassTick animates it and particleGlassGfx reads colour, texture and
 * program.
 * @invariant count is 80, matching the array sizes.
 */
typedef struct {
    /** Four vertex colours per shard, 0xAABBGGRR; the tick rewrites the alpha byte to fade the shard out. */
    unsigned int colour[80][4];
    /**
     * velocity in world units per second (gravity and drag applied), rotation in the units matrixTransRotZXY takes,
     * spin the rotation change per second.
     */
    float velocity[80][3], rotation[80][3], spin[80][3];
    /** Seconds per shard; a shard does not move or rotate its matrix while this is negative. */
    float age[80];
    /**
     * texture indexes the current texture buffer (negative treated as 0); mode is the material value from the caller;
     * count is the shard count; program selects the microcode tables, 2 when mode is 1 and 0 otherwise.
     */
    int texture, mode, count, program;
} GlassData;

/**
 * Four 4-float vertices for each of 80 glass shards.
 * @behavior Overlays GlassGroup matrix of the first child slot (positions) and of the second (texture coordinates).
 * glassSetQuad fills them and particleGlassGfx copies them into the DMA packet.
 */
typedef struct {
    /** Indexed by shard, vertex and component; only the first three components of a vertex are sent. */
    float v[80][4][4];
} GlassQuads;

/**
 * A group of up to 100 sprites whose positions, colours, spins and transform are set by the owning effect rather than
 * simulated.
 * @behavior particleNewManual fills a type 11 slot; specialfx.c then writes matrix, pos, colour and spin.
 * particleManualTick does nothing, particleManualGfx draws it, and the pool frees it when the age reaches lifetime.
 * @invariant count MUST NOT exceed 100.
 * @note The constructor does not initialise matrix, pos, colour or spin, so the owner MUST set them before the first
 * draw.
 */
typedef struct {
    /** pad is the pool type, type indexes particleinfos, flags is 0. */
    int pad, type, flags;
    /** Age and lifetime in seconds. */
    float age, lifetime;
    /** Address of the owner's handle, cleared on free, and the number of sprites. */
    int owner, count;
    /**
     * Origin, height, rate, view mask, start delay and pool links, the constructor writing them through PGroup; the
     * room area is unused.
     */
    unsigned char rest[928 - 28];
    /**
     * matrix is multiplied into the view-projection matrix for all sprites; pos is each sprite's local position, colour
     * its 0x00BBGGRR value and spin its rotation rate in degrees per second.
     */
    float matrix[16], pos[100][3], colour[100], spin[100];
} ManualGroup;

/**
 * A 40-byte entry of the current texture buffer, of which the glass renderer uses the DMA packet that selects the
 * texture.
 * @behavior Reached through thistexbuf; the texture system owns the entries and particleGlassGfx only reads them, for
 * the first two shards of a pane.
 */
typedef struct {
    /** Not read through this type. */
    int pad[8];
    /** Address of an 8-quadword DMA packet that selects the texture. */
    void *kick;
    /** Not read through this type. */
    int end;
} GlassTexSlot;

/**
 * The particle code's view of the current player record: player index, field of view and camera matrices.
 * @behavior currentplayer points at the player being rendered; the particle code only reads it.
 * @note The matrix names are swapped with respect to use: view (offset 1760) is used as the projection matrix and
 * projection (offset 1764) as the world-to-view matrix, matching CamPlayer.
 */
typedef struct {
    /** index is the local player number 0 to 3, used for view masks and visibility bits; pad is not accessed. */
    int index, pad[64];
    /** Vertical field of view in degrees; sprite sizes are scaled by 60 divided by it. */
    float fov;
    /** Player fields not accessed through this type. */
    unsigned char pad108[1760 - 264];
    /**
     * view points at the projection matrix and projection at the world-to-view matrix; particleGfx multiplies them in
     * that order.
     */
    float *view, *projection;
} ParticlePlayer;

#endif
