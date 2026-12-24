#ifndef SPECIALFX_LAYOUT_H
#define SPECIALFX_LAYOUT_H

/**
 * View of a prop created or faded by the spawn and special effects.
 * @behavior Effect code creates effect props with specialPropNew or takes the spawning character's prop, rewrites their
 * transform and data, and deletes them according to type.
 */
typedef struct SpecialFxProp {
    /** First two prop words. */
    unsigned char pad0[8];
    /**
     * Prop type: 128 is deleted with specialPropDelete, 4096 (corpse) with propDeleteCorpse, others with propDelete.
     */
    int type;
    /** Prop fields before the instance pointer. */
    unsigned char pad0c[20];
    /** Object instance, whose override states drive the fade. */
    void *inst;
    /** Prop fields before the position. */
    unsigned char pad24[12];
    /** World position. */
    float pos[3];
    /** Prop fields before the pitch. */
    unsigned char pad3c[12];
    /** Rotation set on the four sphere spawn props. */
    float pitch;
    /** Prop fields before the data pointer. */
    unsigned char pad4c[276];
    /** State block of a scenery effect prop, indexed as floats. */
    float *data;
    /** Prop fields before the child pointer. */
    unsigned char pad164[180];
    /** Attached prop that is faded together with this one, or null. */
    struct SpecialFxProp *child;
} SpecialFxProp;

/**
 * View of a preloaded texture entry giving the texture number of an effect texture.
 * @behavior specialfxRestart looks up the electric and blast textures and keeps their numbers.
 */
typedef struct {
    /** Entry fields before the texture number. */
    unsigned char pad[20];
    /** Texture number. */
    int texnum;
} SpecialFxTexture;

/**
 * View of a manual particle system: its particle count, transform and per-particle arrays.
 * @behavior particleNewManual owns the object; specialfx fills the particles once at creation and rotates or scales the
 * matrix each tick. specialfxFree releases it with particleFree.
 */
typedef struct {
    /** pad: Particle system header words. count: Number of particles to initialise. */
    int pad[6], count;
    /** Header data not accessed. */
    unsigned char rest[928 - 28];
    /**
     * matrix: Transform of the whole system. pos: Particle positions relative to the matrix. colour: Particle colours,
     * packed RGB stored through a float member. spin: Per-particle angle or phase value.
     */
    float matrix[16], pos[100][3], colour[100], spin[100];
} FxManual;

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
typedef struct {
    /** Quadword count of the referenced data. */
    unsigned short qwc;
    /** pad: Tag byte not written. id: Tag id, set to 48 (reference). */
    unsigned char pad, id;
    /** Referenced data. */
    void *addr;
    /** Upper words of the tag, not written. */
    int rest[2];
} FxTag;

/**
 * One 40-byte texture entry of the current texture buffer, holding its selection packet.
 * @behavior quadRenderAligned links the packet of the chosen texture into the display list with 8 quadwords.
 */
typedef struct {
    /** Entry data not accessed. */
    int pad[8];
    /** Address of the texture selection packet. */
    void *kick;
    /** Last word of the entry, not accessed. */
    int end;
} FxTexture;

/**
 * View of the current texture buffer that reaches its texture entry table.
 * @behavior thistexbuf is declared with this type in the effect code and only read.
 */
typedef struct {
    /** First word of the buffer. */
    int pad;
    /** Texture entries indexed by texture number. */
    FxTexture *tex;
} FxBuffer;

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
 * View of a character record passed to specialfxNewSpawn.
 * @behavior Gives the team for the colour choice and the prop to fade.
 */
typedef struct {
    /** pad: Record fields before the team. team: Team number; under team play 1 to 4 pick a fixed colour. */
    int pad[6], team;
    /** Record fields before the prop pointer. */
    char rest[2992];
    /** Prop of the character. */
    SpecialFxProp *prop;
} SpawnChr;

/**
 * View of the game parameters with the game type and option flags used by spawn effects.
 * @behavior curgameparms is declared with this type in the effect code and only read.
 */
typedef struct {
    /** Parameter words before the game type. */
    int pad[18];
    /**
     * mode: Game type; types 6 and 7 halve the lock time outside US 1.1. reserved: Word between game type and flags,
     * not accessed. flags: Option flags; bit 0 is team play.
     */
    int mode, reserved, flags;
} SpecialfxGameParms;

#endif
