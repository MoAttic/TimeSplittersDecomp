#ifndef BULLET_LAYOUT_H
#define BULLET_LAYOUT_H

/**
 * View of a prop owned by a bullet, with the motion fields the mine code drives.
 * @behavior gunFire creates the props and stores them on the bullet; disconnect deletes them with propDelete.
 * updateProximityProps positions them and moves the falling and thrown parts.
 */
typedef struct {
    /** pad0: First three prop words. room: Room the prop is in. */
    int pad0[3], room;
    /**
     * Offset of Prop.flags10. Bit 1 is toggled to hide or show attached mines, bit 0x20 is cleared to skip line hits,
     * and bit 0x40000000 is cleared once a mine part starts to fall.
     */
    unsigned int flags;
    /** Prop fields not accessed here. */
    int pad14[3];
    /** The prop's object instance; its first word is the model, whose first word is the part count. */
    int **instance;
    /** Prop fields not accessed here. */
    int pad24[3];
    /**
     * pos: World position. vel: Velocity per frame of a falling or thrown part, kept at the offset of Prop.fpos. rx:
     * Rotation about x in degrees. ry: Rotation about y in degrees. pad50: Prop fields not accessed here. rz: Rotation
     * about z in degrees.
     */
    float pos[3], vel[3], rx, ry, pad50[2], rz;
} BulletOb;

/**
 * View of one 80-byte model part record that exposes its point list.
 * @behavior The part records sit directly before the model header; updateProximityProps reads the attachment points of
 * a mine model through the first one.
 */
typedef struct {
    /** Part data not accessed here. */
    int pad[18];
    /** Point coordinates, three floats each; point 0 places the arming light and point 1 the bomb. */
    float *points;
    /** Keeps the record at 80 bytes. */
    int pad4c;
} BulletPart;

/**
 * View of a room prop with its object instance, for testing shots against room geometry.
 * @behavior bulletInitialiseStraightLineTest reads it through roomprops, and the prop pointer is kept in Bullet.hitprop
 * when the line hits.
 */
typedef struct {
    /** Prop fields before the object. */
    unsigned char pad0[32];
    /** The room prop's object instance. */
    void *ob;
} BulletRoomProp;

/**
 * View of the prop that fired a bullet, with what the first trace needs to find the muzzle side.
 * @behavior Bullet.owner points at it; the bullet does not own it. The trace temporarily clears flag 0x20 so the
 * shooter cannot hit itself, then restores the flags.
 */
typedef struct {
    /** pad0: First three prop words. room: Room of the prop. */
    int pad0[3], room;
    /** Offset of Prop.flags10; bit 0x20 enables line hits. */
    unsigned int flags;
    /** Prop fields not accessed here. */
    int pad20[7];
    /** World position, used as trace start for owners that are neither player, character nor remote. */
    float pos[3];
    /** Prop fields not accessed here. */
    unsigned char pad60[292];
    /**
     * Character record. Word 0 is the character number, words 702 to 704 the trace start for a character, and words 24
     * and 30 the controlled prop and its room for owner kind 3.
     */
    int *chr;
    /** Player record: floats 38 to 40 are the trace start and word 199 the room. */
    int *player;
} BulletOwnerProp;

/**
 * One slot of the fixed pool of shots, grenades, rockets and mines.
 * @behavior bulletReset allocates 50 slots; 0 to 19 hold shots and 20 to 49 mines, each group a doubly linked list by
 * index. bulletNew recycles the tail slot, gunFire fills it, bulletTick advances it and bulletFree releases its props
 * and particles. gun.c names the same record FireEffect.
 * @invariant type is 0 for a free slot; next and prev are -1 at the list ends.
 */
typedef struct {
    /** Bullet type; 0 free, 8 to 18 explosive, 14 to 16 mines. */
    int type;
    /** Index of the next slot in the group list, or -1. */
    int next;
    /** Index of the previous slot, or -1. */
    int prev;
    /** Tracer colour set by gunFire (FireEffect.color). */
    unsigned char padC[12];
    /** Current world position. */
    float pos[3];
    /** Previous position (FireEffect.last). */
    unsigned char pad24[12];
    /** Velocity per frame. */
    float dir[3];
    /** Three rotation values in degrees used by tumbling projectiles. */
    int pad3c[3];
    /** Seconds since firing; reset by mine state changes and ricochets. */
    float age;
    /** Damage passed to propDamage (a float). */
    int pad4c;
    /** Damage applied to glass panes; strong types use 1 instead. */
    float f80;
    /** Colour of the glass shards this bullet throws. */
    float v84[3];
    /** Main projectile or mine prop, or null. Owned by the bullet. */
    BulletOb *ob96;
    /** Current room. */
    int room;
    /** Shot source: 1 player, 2 computer character, 3 remote controlled prop. */
    int ownerKind;
    /** Player or character number of the shooter, or -1. */
    int ownerIndex;
    /** First tracer or pulse particle handle, 0 for none. */
    int smokeId;
    /** Second tracer or pulse particle handle, seen from the shooter's own view; 0 for none. */
    int sparkId;
    /** Mine sequence step: waiting, armed, popping, launched. */
    int state;
    /** Accumulated spin angle of a type 15 mine, in degrees. */
    int pad7c;
    /** Unit normal of the surface the bullet stuck to; also the mine's launch direction. */
    float axis[3];
    /** Second mine part that drops off when the mine triggers. Owned by the bullet. */
    BulletOb *ob140;
    /** Third mine part, thrown and then exploded. Owned by the bullet. */
    BulletOb *ob144;
    /** Height the dropped part bounces on. */
    float floorY;
    /** Ricochet chance from the gun's fire mode (a float), squared at each ricochet; cleared by reversing glass. */
    int glassHit;
    /** Set to 1 when the bullet ricochets. */
    int pad9c;
    /** Hit point on the room prop. */
    float v160[3];
    /** Surface normal of that hit. */
    float v172[3];
    /** Room prop the flight path hits, or null. */
    void *hitprop;
    /** Object instance reported by the room prop line test. */
    int hitres;
    /** Part of that hit. */
    int hitInstA;
    /** Chunk of that hit. */
    int hitInstB;
    /** Polygon of that hit. */
    int hitInstC;
    /** Trail particle emitter, or null; stopped and released on disconnect. */
    int *trailEmitter;
    /** Second trail particle emitter, or null; stopped and released on disconnect. */
    int *glowEmitter;
    /**
     * pad212: Bounce counter of tumbling projectiles. first: 1 until the first trace, which also tests from the shooter
     * to the bullet.
     */
    int pad212, first;
    /** Prop that fired the bullet. Not owned. */
    BulletOwnerProp *owner;
    /** Prop the bullet or mine is stuck to, or null. */
    void *attachprop;
    /**
     * padE4: Attachment data: the hit part index (-1 none), then the position and normal in that part's space. sound:
     * Sound handle stopped when a launched mine explodes; gunFire sets -1. pad104: Words used for the mine beep
     * counter, the fade factor, a view flag set at firing and the shot id.
     */
    int padE4[7], sound, pad104[4];
} Bullet;

/**
 * View of an 1820-byte player record that exposes the player's prop for blame.
 * @behavior The bullet code looks up the prop of a player-owned mine when it explodes.
 */
typedef struct {
    /** Player data not accessed here. */
    unsigned char pad0[384];
    /** The player's prop. */
    void *prop;
    /** Rest of the record. */
    unsigned char pad184[1432];
} BulletPlayer;

/**
 * View of a 4624-byte character record with its prop and the bullets attached to it.
 * @behavior Used to blame explosions and, in disconnect, to drop references to a bullet slot before it is reused. The
 * entries are borrowed pointers into the bullet pool.
 * @invariant A recycled bullet MUST NOT stay listed in attached; disconnect clears matching entries of the owner index.
 */
typedef struct {
    /** Character data not accessed here. */
    unsigned char pad0[3020];
    /** The character's prop. */
    void *prop;
    /** Character data not accessed here. */
    unsigned char padbd0[1520];
    /** Up to 20 mines placed by this character or player, 0 for free. */
    Bullet *attached[20];
} BulletChr;

#endif
