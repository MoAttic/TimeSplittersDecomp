#ifndef SPECIALFX_LAYOUT_H
#define SPECIALFX_LAYOUT_H

#include "chr_layout.h"
#include "dmatag.h"
#include "game_layout.h"
#include "particle_layout.h"
#include "preload_layout.h"
#include "prop_layout.h"
#include "texbuf.h"

/**
 * A prop created or faded by the spawn and special effects.
 * @behavior Effect code creates effect props with specialPropNew or takes the spawning character's prop, rewrites their
 * transform and data, and deletes them according to type. The data of a scenery effect prop (Prop.door) is indexed as
 * floats, and gunData holds an attached prop that is faded with this one.
 */
typedef Prop SpecialFxProp;

/**
 * The preload entry of an effect texture, whose loaded word is the texture number.
 * @behavior specialfxRestart looks up the electric and blast textures and keeps their numbers.
 */
typedef Preload SpecialFxTexture;

/**
 * A manual particle system whose transform and per-particle arrays the effect code fills.
 * @behavior particleNewManual owns the object; specialfx fills the particles once at creation and rotates or scales the
 * matrix each tick. specialfxFree releases it with particleFree.
 */
typedef ManualGroup FxManual;

/**
 * One running special effect: its kind, anchor points, age, random value and the props and particle systems it owns.
 * @behavior 56 slots in fxgroups. specialfxNew claims a free slot, specialfxGroupsTick ages it and runs the handler for
 * type, and specialfxFree deletes the props and particles and marks it free.
 * @invariant type is -1 exactly when the slot is free.
 */
typedef struct {
    /**
     * Effect kind: 0 rocket smoke, 1 ring, 2 and 3 planet, 4 planet glow, 5 rotate, 6 sphere, 7 blast, 8 blast shard, 9
     * pickup, 10 time splitter hands, 11 time splitter radius; -1 free.
     */
    int type;
    /** Rotation direction, 1 or -1, taken from the room argument of specialfxNew. */
    int direction;
    /** Colour number 0 to 3; negative arguments are stored as 0. */
    int owner;
    /** Anchor position. */
    float pos[3];
    /** Second point (first hand for the time splitter effects); pos when none was given. */
    float dir[3];
    /** Third point (second hand for the time splitter effects); pos when none was given. */
    float vel[3];
    /** Age in seconds; MAY start negative to delay the effect. */
    float time;
    /** Random value in 0 to 1: trigger number for smoke, texture offset for the time splitter effects. */
    float rnd;
    /** Effect props owned by the group. */
    SpecialFxProp *props[4];
    /** Particle systems owned by the group. */
    void *particles[2];
    /** Initial velocity of a blast shard. */
    float velocity[3];
} SpecialFxGroup;

/**
 * One spawn or respawn transition: the prop being faded, its timer and colour.
 * @behavior 14 slots in spawngroups. specialfxNewSpawn claims one and starts the matching effects, spawnfxTick fades
 * the prop, and specialfxFreeSpawn marks it free.
 * @hazard The completion branch of spawnfxTick reads prop->child without testing prop for null.
 */
typedef struct {
    /** Spawn style 0 to 6, -1 free; 5 removes a corpse and 6 fades in without locking the caller. */
    int type;
    /**
     * phase: 0 first fade, 1 second fade, 2 finished. locked: Non-zero while the timer is below the lock time of the
     * type.
     */
    int phase, locked;
    /** Prop being faded; may be null. */
    SpecialFxProp *prop;
    /** Seconds since the start. */
    float time;
    /**
     * detached: 1 for types 5 and above, for which no pointer is returned to the caller. special: Set when the area
     * around the prop overlaps two or more rooms; shortens the fades. colour: Colour number 0 to 3, or -1.
     */
    int detached, special, colour;
} SpawnFxGroup;

/**
 * A world position or direction passed to the spawn space tests.
 * @behavior Used by value and by pointer for line tests and wall distances.
 */
typedef struct {
    /** x: X component. y: Y component. z: Z component. */
    float x, y, z;
} SpecialFxVector;

/**
 * DMA tag appended to the display list by the effect quad renderer.
 * @behavior fxRef and quadRenderAligned fill the tag at gfxtag and advance it.
 */
typedef DmaTagPtr FxTag;

/**
 * The current texture buffer as the effect code reaches its texture records.
 * @behavior thistexbuf is declared with this type in the effect code and only read.
 */
typedef TexBuf FxBuffer;

/**
 * View of the current player record giving the camera data used by effect drawing.
 * @behavior currentplayer is declared with this type in the effect code and only read.
 */
typedef struct {
    /** Player fields before the field of view. */
    unsigned char pad[260];
    /** Field of view in degrees; projected sizes scale by 60 divided by it. */
    float fov;
    /** Player fields between field of view and matrices. */
    unsigned char rest[1496];
    /** Projection matrix. */
    void *projection;
    /** View matrix. */
    void *viewMatrix;
} SpecialFxPlayer;

/**
 * A character record passed to specialfxNewSpawn.
 * @behavior Gives the team for the colour choice (1 to 4 pick a fixed colour under team play) and the prop to fade.
 */
typedef CnChr SpawnChr;

/**
 * The game parameters with the game type and option flags used by spawn effects.
 * @behavior curgameparms is declared with this type in the effect code and only read. Game types 6 and 7 halve the lock
 * time outside US 1.1, and flag bit 0 is team play.
 */
typedef GameGameParms SpecialfxGameParms;

#endif
