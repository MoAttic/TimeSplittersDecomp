#ifndef PARTICLE_LAYOUT_H
#define PARTICLE_LAYOUT_H

#include "dmatag.h"
#include "preload_layout.h"
#include "texbuf.h"

/**
 * One 6048-byte slot of the particle pool: the header every group type shares, its room list and the type payload.
 * @behavior particleReset allocates 100 slots. The free list and the 16 per-type used lists link them; getgroup takes
 * one, particleFree returns it, particleTick and particleGfx walk the pool as an array, and systems that hold a group
 * handle move it or change its rate through this type.
 * @invariant sizeof MUST stay 6048 bytes, the pool stride, and a free slot has type -1.
 * @hazard A pointer stays meaningful only until the slot is freed; the slot is then reused for any group type.
 * particleFree clears the registered owner handle, so holders without one MUST drop their pointer themselves.
 */
typedef struct ParticleList {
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
    /** Address of the handle that points at this group, or null. particleFree stores 0 through it and clears it. */
    struct ParticleList **owner;
    /** Number of live particles. */
    int count;
    /** Group origin in world units; particleUpdatePos writes it and it is read as the explosion centre. */
    float origin[3];
    /** Floor or ground height for the types that have one. */
    float floor;
    /** Particles emitted per second by stream and trail groups. */
    int rate;
    /** Bit mask of local player indices that may draw the group; 0 means all. */
    int viewmask;
    /** Seconds before the group starts; zeroed when reached. Update and draw are skipped until then. */
    float delay;
    /** 1 while getgroup is filling the slot and allocating its child, so recycling skips it; 0 afterwards. */
    int busy;
    /** Head of the child slot chain for multi-slot types such as glass, or null. Freed with this slot. */
    struct ParticleList *child;
    /** Previous slot in the used or free list; null at the head. */
    struct ParticleList *prev;
    /** Next slot in the used or free list; null at the tail. */
    struct ParticleList *next;
    /** Room list passed to bgIsAnyRoomsVisibleByPlayer for culled groups. */
    int rooms[(928 - 72) / 4];
    /**
     * The type-specific tail of a particle slot from byte 928, read according to the pool type.
     * @behavior Shares the pool slot's lifetime. The pulse (also for sprite sparks), explosion and tracer members are
     * read through it; other types are reached by casting the whole slot.
     */
    union {
        /**
         * Pulse payload updated by particleTick: colour type, position, velocity and sprite angles. The type word is
         * also read for sprite spark groups (type 1).
         * @behavior Same bytes as Pulse type, pos, dir and angle, written by particleNewPulse.
         */
        struct {
            /** Index into pulsedefs for colour and texture. */
            int type;
            /** pos advances by vel each frame; the 20 angle entries are re-randomised in degrees when time passes. */
            float pos[3], vel[3], angle[20];
        } pulse;
        /**
         * Explosion payload read when drawing and lighting: the explosion kind (type 12).
         * @behavior Same word as ExplosionGroup kind.
         */
        struct {
            /** Index into explosiondefs for colour and size. */
            int kind;
        } explosion;
        /**
         * Tracer payload moved by particleTick each frame (type 3).
         * @behavior Same bytes as PGroup pos and vec, written by particleNewTracer.
         */
        struct {
            /**
             * pos is the streak start and vel the per-frame movement, also giving the streak direction; vel is scaled
             * by 1.2 in the EU version.
             */
            float pos[3], vel[3];
        } tracer;
        /** Glass payload, the largest one: see GlassGroup matrix. It gives the union the rest of the slot. */
        float matrix[80][16];
    } data;
} ParticleList;

/**
 * The pool slot as the per-frame update and draw loops name it.
 * @behavior particleTick and particleGfx index the pool as an array of this type.
 */
typedef ParticleList TickGroup;


/**
 * Common header of a particle group followed by a position and a direction, as used by the ray and tracer groups.
 * @behavior Most particleNew constructors return their slot as a PGroup, which callers keep as a handle.
 * particleNewRay, particleNewTracer, particleNewTrail, particleNewManual and particleNewStream also fill it through
 * this type. The pool owns it; particleTick ages it and frees it when its type expires.
 * @note pos and vec exist only for ray and tracer groups; other group types lay their own data over the same bytes.
 * origin is set by trail, manual and stream groups only, among those built through this type.
 */
typedef struct {
    /** Pool type index (ParticleList type). */
    int poolType;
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
    /** Pool busy word, child link and used or free list links; see ParticleList. */
    int busy;
    /** Child slot, or null. */
    ParticleList *child;
    /** Neighbouring slots in the used or free list. */
    ParticleList *prev, *next;
    /** Room list from byte 72, filled for the room culled types. */
    int rooms[(928 - 72) / 4];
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
    /** poolType is the pool type, groupType is -1 and flags is 4 (room culled). */
    int poolType, groupType, flags;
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
    /** Pool busy word, child link and used or free list links; see ParticleList. */
    int busy;
    /** Child slot, or null. */
    ParticleList *child;
    /** Neighbouring slots in the used or free list. */
    ParticleList *prev, *next;
    /** Room list built by bgCalcRoomArray from the streak bounds and used for culling. */
    int rooms[(928 - 72) / 4];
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
    /** poolType is the pool type, groupType is -1 and flags is 4 (room culled). */
    int poolType, groupType, flags;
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
    /** Pool busy word, child link and used or free list links; see ParticleList. */
    int busy;
    /** Child slot, or null. */
    ParticleList *child;
    /** Neighbouring slots in the used or free list. */
    ParticleList *prev, *next;
    /** Room list used for culling. */
    int rooms[(928 - 72) / 4];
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
 * damage with particleExplosionTick, particleExplosionGfx draws it and particleGetClosestExplosion reads it to light
 * objects. The pool frees it on expiry.
 * @bug particleGetClosestExplosion sums all EXPLOSION_PARTICLES entries of scale, but only count of them are
 * initialised. In split screen count is scaled down, so the rest are stale bytes from the slot's earlier use and can
 * change the reported light.
 * @hazard target is a raw pointer into the caller's data and is not tracked if that data goes away.
 */
typedef struct {
    /** poolType is the pool type, type is the group type (-1) and flags is 4 (room culled). */
    int poolType, type, flags;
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
    /** Pool busy word, child link and used or free list links; see ParticleList. */
    int busy;
    /** Child slot, or null. */
    ParticleList *child;
    /** Neighbouring slots in the used or free list. */
    ParticleList *prev, *next;
    /** Room list used for culling. */
    int rooms[(928 - 72) / 4];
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
    /** poolType is the pool type, groupType is -1 and flags is 4 (room culled). */
    int poolType, groupType, flags;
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
    /** Pool busy word, child link and used or free list links; see ParticleList. */
    int busy;
    /** Child slot, or null. */
    ParticleList *child;
    /** Neighbouring slots in the used or free list. */
    ParticleList *prev, *next;
    /** Room list used for culling. */
    int rooms[(928 - 72) / 4];
    /**
     * pos is the puff centre; no code reads or writes the two words of pad; angle is each puff's random spin rate in degrees per second (-90 to 90),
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
    /** poolType is the pool type, groupType is -1 and flags is 0 (never room culled). */
    int poolType, groupType, flags;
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
    /** Pool busy word, child link and used or free list links; see ParticleList. */
    int busy;
    /** Child slot, or null. */
    ParticleList *child;
    /** Neighbouring slots in the used or free list. */
    ParticleList *prev, *next;
    /** Room list area of the slot, not filled because pulses are not culled. */
    int rooms[(928 - 72) / 4];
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
 * @behavior Entries of the particleinfos table, indexed by the group type of a slot. The data is read-only.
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
    /** No particle code reads these two words. */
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
    /**
     * friction multiplies the horizontal velocity of a burst particle on each floor hit; bounce multiplies the reversed
     * vertical velocity.
     */
    float friction, bounce;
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
    /** poolType is the pool type, type indexes particleinfos, flags bit 0 selects floor physics. */
    int poolType, type, flags;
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
    /** Pool busy word, child link and used or free list links; see ParticleList. */
    int busy;
    /** Child slot, or null. */
    ParticleList *child;
    /** Neighbouring slots in the used or free list. */
    ParticleList *prev, *next;
    /** Room list area of the slot, not filled because bursts are not culled. */
    int rooms[(928 - 72) / 4];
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
 * @hazard The code follows child three times without a null check, so a head MUST have its full child chain.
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
    int busy;
    /** Next slot of the chain (the pool child link). */
    struct GlassGroup *child;
    /** Neighbouring slots in the used or free list. */
    ParticleList *prev, *next;
    /** Room list, filled for the head and in US 1.1 for the children too. */
    int rooms[(928 - 72) / 4];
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
    /** poolType is the pool type, type indexes particleinfos, flags is 0. */
    int poolType, type, flags;
    /** time is the group age in seconds; lifetime is the particle lifetime plus fade-out time. */
    float time, lifetime;
    /** Address of the handle to clear on free and the number of particles emitted. */
    int owner, count;
    /** origin is the current emitter position; floor is not used. */
    float origin[3], floor;
    /** Particles per second after split-screen scaling; 0 stops emission. */
    int rate;
    /** View mask, one bit per player index; 0 means all. */
    int mask;
    /** Start delay in seconds. */
    float fade;
    /** Pool busy word, child link and used or free list links; see ParticleList. */
    int busy;
    /** Child slot, or null. */
    ParticleList *child;
    /** Neighbouring slots in the used or free list. */
    ParticleList *prev, *next;
    /** Room list area of the slot, not filled for this type. */
    int rooms[(928 - 72) / 4];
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
 * A continuous emitter whose particles occupy a 100-entry ring buffer, such as a fountain or jet.
 * @behavior particleNewStream fills a type 5 slot; particleStreamTick emits from origin at rate and integrates velocity
 * and gravity, particleStreamGfx draws live entries. It frees itself once rate is 0 and either nothing was emitted or
 * the newest particle has outlived lifetime.
 * @invariant count and the write position stay within 0 to 100.
 */
typedef struct {
    /**
     * poolType is the pool type, type indexes particleinfos, flags bit 0 records the constructor flag and is not read by
     * stream code.
     */
    int poolType, type, flags;
    /** time is the group age; lifetime is the particle lifetime in seconds. */
    float time, lifetime;
    /** Address of the handle to clear on free and the number of ring entries in use. */
    int owner, count;
    /** origin is the emitter position, moved with particleUpdatePos; floor is the height argument, not read. */
    float origin[3], floor;
    /** Particles per second; changed with particleUpdateRate. */
    int rate;
    /** View mask, one bit per player index; 0 means all. */
    int mask;
    /** Start delay in seconds. */
    float fade;
    /** Pool busy word, child link and used or free list links; see ParticleList. */
    int busy;
    /** Child slot, or null. */
    ParticleList *child;
    /** Neighbouring slots in the used or free list. */
    ParticleList *prev, *next;
    /** Room list area of the slot, not filled for this type. */
    int rooms[(928 - 72) / 4];
    /** Fractional ring write position, wrapped by subtracting 100. */
    float cursor;
    /** Position and velocity of each particle in world units and units per second. */
    float pos[100][3], velocity[100][3];
    /** start is the group age when each particle was emitted; offset is its spin rate in degrees per second. */
    float start[100], offset[100];
} StreamGroup;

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
 * Name particle.h gives the particletextures table when particleRestart fills the texture numbers.
 * @behavior The prtextures symbol aliases particletextures. particleRestart looks up each name and stores tex, then
 * copies some numbers into the smoke, spark, explosion, ray and tracer globals.
 */
typedef ParticleTex PRTex;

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
    /** poolType is the pool type, type indexes particleinfos, flags is 0. */
    int poolType, type, flags;
    /** Age and lifetime in seconds. */
    float age, lifetime;
    /** Address of the owner's handle, cleared on free, and the number of sprites. */
    int owner, count;
    /** Group origin in world units, set by the constructor through PGroup. */
    float origin[3];
    /** Ground height, set to 0 by the constructor. */
    float groundHeight;
    /** rate is 0; mask is the view mask. */
    int rate, mask;
    /** Start delay in seconds. */
    float fade;
    /** Pool busy word, child link and used or free list links; see ParticleList. */
    int busy;
    /** Child slot, or null. */
    ParticleList *child;
    /** Neighbouring slots in the used or free list. */
    ParticleList *prev, *next;
    /** Room list area of the slot, not filled for manual groups. */
    int rooms[(928 - 72) / 4];
    /**
     * matrix is multiplied into the view-projection matrix for all sprites; pos is each sprite's local position, colour
     * its 0x00BBGGRR value and spin its rotation rate in degrees per second.
     */
    float matrix[16], pos[100][3], colour[100], spin[100];
} ManualGroup;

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

/** The current texture buffer, owned by the texture system; particleGlassGfx only reads its records. */
extern TexBuf *thistexbuf;

#endif
