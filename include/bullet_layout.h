#ifndef BULLET_LAYOUT_H
#define BULLET_LAYOUT_H

#include "gun_layout.h"

struct ParticleList;

/**
 * One slot of the fixed pool of shots, grenades, rockets and mines.
 * @behavior bulletReset allocates 50 slots of 276 bytes; 0 to 19 hold shots and 20 to 49 mines, each group a doubly
 * linked list by index. bulletNew recycles the tail slot, gunFire fills it, bulletTick advances it and bulletFree
 * releases its props and particles.
 * @invariant type is 0 for a free slot; next and prev are -1 at the list ends.
 */
typedef struct Bullet {
    /** Bullet type; 0 free, 8 to 18 explosive, 14 to 16 mines. */
    int type;
    /** Index of the next slot in the group list, or -1. */
    int next;
    /** Index of the previous slot, or -1. */
    int prev;
    /** color: Red, green and blue of the bullet's effects, 0 to 1. pos: Current position. */
    float color[3], pos[3];
    /** last: Previous position, initially equal to pos. velocity: Movement per frame. */
    float last[3], velocity[3];
    /**
     * Tumble rate in degrees per frame of thrown models. For type 15, [1] is the turn rate of its rotating part,
     * which grows while the mine lives.
     */
    float spin[3];
    /** Seconds since firing; reset by mine state changes and ricochets, preloaded for a charged grenade. */
    float age;
    /** damage: Damage passed to propDamage. glassDamage: Damage applied to glass panes; strong types use 1 instead. */
    float damage, glassDamage;
    /** Secondary colour, also the colour of the glass shards this bullet throws. */
    float tint[3];
    /** Main projectile or mine prop, or null. Owned by the bullet. */
    Prop *model;
    /** room: Current room. source: Shot source: 1 player, 2 computer character, 3 remote controlled prop. */
    int room, source;
    /** Player or character number of the shooter, or -1; -1 also disowns a replaced mine. */
    int player;
    /** Tracer or pulse particle handles: [0] for other viewports, [1] for the shooter's own; 0 for none. */
    int trail[2];
    /** Mine sequence step: waiting, armed, popping, launched. */
    int state;
    /** Angle in degrees of the rotating part of a type 15 mine; zeroed at launch. */
    float timer;
    /** Unit normal of the surface the bullet stuck to; also the mine's launch direction. */
    float axis[3];
    /**
     * extra1: Second mine part that drops off when the mine triggers. extra2: Third mine part, thrown and then exploded.
     * Both are owned by the bullet.
     */
    Prop *extra1, *extra2;
    /** Height the dropped part bounces on. */
    float floorY;
    /** Ricochet chance from the fire mode, squared at each ricochet; cleared by reversing glass. */
    float ricochetChance;
    /** Set to 1 when the bullet ricochets; zeroed at launch. */
    int ricocheted;
    /** hitPoint: Hit point on the room prop. hitNormal: Surface normal of that hit. */
    float hitPoint[3], hitNormal[3];
    /** Room prop the flight path hits, or null. */
    Prop *hitProp;
    /** Object instance reported by the room prop line test. */
    int hitInst;
    /** hitPart: Part of that hit. hitChunk: Chunk of that hit. hitPoly: Polygon of that hit. */
    int hitPart, hitChunk, hitPoly;
    /** trailEmitter: Trail particle group, or null. glowEmitter: Second one, or null. Released on disconnect. */
    struct ParticleList *trailEmitter, *glowEmitter;
    /** Bounce counter of tumbling projectiles; zeroed at launch. */
    int bounces;
    /** 1 until the first trace, which also tests from the shooter to the bullet. */
    int first;
    /** Prop that fired the bullet. Not owned. */
    Prop *owner;
    /** Prop the bullet or mine is stuck to, or null. */
    Prop *attachProp;
    /** Part index of the attachment on attachProp, -1 for none. */
    int attachPart;
    /** attachPos: Position in that part's space. attachNormal: Normal in that space. */
    float attachPos[3], attachNormal[3];
    /** Sound handle stopped when a launched mine explodes, -1 when none. */
    int sound;
    /** Mine beep counter; zeroed at launch. */
    int beepCount;
    /** Fade factor, set to 1 at launch. */
    float fade;
    /**
     * viewFlag: 1 when the local player fired while aiming. id: Effect marker of the shot; 0 for extra pellets, set to
     * 1 when a type 2 to 4 shot ricochets.
     */
    int viewFlag, id;
} Bullet;

/** A room prop, for testing shots against room geometry. */
typedef Prop BulletRoomProp;
/** The player record bulletExplodeMines reads the prop of. */
typedef GunPlayer BulletPlayer;
/** The character record that holds the bullets attached to it. */
typedef GunChr BulletChr;

#endif
