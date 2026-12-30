#include "../../include/bullet_layout.h"
#include "../../include/bullet.h"
/* TimeSplitters (USA) v2.00, gun/bullet.c. */
#include "../../include/timer.h"
#include "../../include/particle.h"
#include "../../include/decal.h"
#include "../../include/matrix.h"
void statsAdd(int stat, int chr, float val);
void bgProcessGlasshits(int type, void *, float val, float *pos);

void *obGetLastHitInst(int *part, int *chunk, int *poly);
int obInstLineTest(void *ob, float *a, float *b, int flag, float *out1, float *out2);
void obConfirmLastHitInst(void);
void obSetLastHitInst(void *inst, int part, int chunk, int poly);




void *memAlloc(int size, int align);
void bulletRestart(void);
void disconnect(int idx, int group);
int bulletGetGroupType(int type);
void addhead(int idx, int group);
void addtail(int idx, int group);
unsigned int newrnd(void);
int soundDelayStartEx(int sfx, float *pos, int delay, int);


/**
 * Controller rumble of a hit, one pair per bullet type.
 *
 * @behavior explosionDamage in prop.c copies the pair of the bullet type that hit a player into that player's rumble
 *     fields. Explosive types and type -1 do not read the table.
 */
float dualshockbulletdamage[20][2] = {
    { 0.0f, 0.0f },
    { 0.9f, 0.7f },
    { 0.9f, 0.7f },
    { 0.9f, 0.8f },
    { 1.0f, 0.8f },
    { 1.0f, 0.8f },
    { 1.0f, 0.8f },
    { 1.0f, 0.8f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 0.0f, 0.0f },
    { 1.0f, 0.8f },
    { 0.0f, 0.0f },
};

/** Ricochet sounds of surface type 0, ended by 0. */
int ricochetsounds_0[] = {
    121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 0,
};

/** Ricochet sounds for wood, first variant, ended by 0. */
int ricochetsounds_wood1[] = {
    385, 0,
};

/** Ricochet sounds for wood, second variant, ended by 0. */
int ricochetsounds_wood2[] = {
    386, 0,
};

/** Ricochet sounds for stone, ended by 0. */
int ricochetsounds_stone[] = {
    387, 411, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 0,
};

/** Ricochet sounds for tile, ended by 0. */
int ricochetsounds_tile[] = {
    388, 0,
};

/** Ricochet sounds for paper, first variant, ended by 0. */
int ricochetsounds_paper1[] = {
    389, 0,
};

/** Ricochet sounds for paper, second variant, ended by 0. */
int ricochetsounds_paper2[] = {
    390, 0,
};

/** Ricochet sounds for glass, first variant, ended by 0. */
int ricochetsounds_glass1[] = {
    391, 0,
};

/** Ricochet sounds for glass, second variant, ended by 0. */
int ricochetsounds_glass2[] = {
    392, 0,
};

/** Ricochet sounds for water, first variant, ended by 0. */
int ricochetsounds_water1[] = {
    393, 0,
};

/** Ricochet sounds for water, second variant, ended by 0. */
int ricochetsounds_water2[] = {
    394, 0,
};

/** Ricochet sounds for a dirt floor, ended by 0. */
int ricochetsounds_dirtfloor[] = {
    395, 0,
};

/** Ricochet sounds for metal, variant 1, ended by 0. */
int ricochetsounds_metal1[] = {
    396, 407, 408, 0,
};

/** Ricochet sounds for metal, variant 2, ended by 0. */
int ricochetsounds_metal2[] = {
    397, 0,
};

/** Ricochet sounds for metal, variant 3, ended by 0. */
int ricochetsounds_metal3[] = {
    398, 410, 0,
};

/** Ricochet sounds for metal, variant 4, ended by 0. */
int ricochetsounds_metal4[] = {
    399, 0,
};

/** Ricochet sounds for metal, variant 5, ended by 0. */
int ricochetsounds_metal5[] = {
    400, 0,
};

/** Ricochet sounds for metal, variant 6, ended by 0. */
int ricochetsounds_metal6[] = {
    401, 0,
};

/** Ricochet sounds for metal, variant 7, ended by 0. */
int ricochetsounds_metal7[] = {
    402, 0,
};

/** Ricochet sounds for a chain fence, ended by 0. */
int ricochetsounds_chainfence[] = {
    403, 0,
};

/** Ricochet sounds for a body, ended by 0. */
int ricochetsounds_body[] = {
    404, 0,
};

/** Ricochet sounds for a duck, ended by 0. */
int ricochetsounds_duck[] = {
    405, 0,
};

/** Ricochet sounds for a robot, variant 1, ended by 0. */
int ricochetsounds_robot1[] = {
    406, 0,
};

/** Ricochet sounds for a robot, variant 2, ended by 0. */
int ricochetsounds_robot2[] = {
    407, 0,
};

/** Ricochet sounds for a robot, variant 3, ended by 0. */
int ricochetsounds_robot3[] = {
    408, 0,
};

/** Ricochet sounds for other surfaces, variant 1, ended by 0. */
int ricochetsounds_misc1[] = {
    409, 0,
};

/** Ricochet sounds for other surfaces, variant 2, ended by 0. */
int ricochetsounds_misc2[] = {
    410, 0,
};

/** Ricochet sounds for other surfaces, variant 3, ended by 0. */
int ricochetsounds_misc3[] = {
    411, 387, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 0,
};

/** Ricochet sounds for other surfaces, variant 4, ended by 0. */
int ricochetsounds_misc4[] = {
    412, 0,
};

/** Ricochet sounds for other surfaces, variant 5, ended by 0. */
int ricochetsounds_misc5[] = {
    413, 0,
};

/** Ricochet sounds for other surfaces, variant 6, ended by 0. */
int ricochetsounds_misc6[] = {
    414, 0,
};

/** Ricochet sounds for other surfaces, variant 7, ended by 0. */
int ricochetsounds_misc7[] = {
    415, 0,
};

/** Ricochet sounds for other surfaces, variant 8, ended by 0. */
int ricochetsounds_misc8[] = {
    416, 0,
};

/** Ricochet sounds for other surfaces, variant 9, ended by 0. */
int ricochetsounds_misc9[] = {
    417, 0,
};

/** Ricochet sounds for other surfaces, variant 10, ended by 0. */
int ricochetsounds_misc10[] = {
    418, 0,
};

/** Ricochet sound list of each surface type, indexed by the `type` of `ricochetsfx`. */
int *ricochetsoundarrays[] = {
    ricochetsounds_0, ricochetsounds_wood1, ricochetsounds_wood2,
    ricochetsounds_stone, ricochetsounds_tile, ricochetsounds_paper1,
    ricochetsounds_paper2, ricochetsounds_glass1, ricochetsounds_glass2,
    ricochetsounds_water1, ricochetsounds_water2, ricochetsounds_dirtfloor,
    ricochetsounds_metal1, ricochetsounds_metal2, ricochetsounds_metal3,
    ricochetsounds_metal4, ricochetsounds_metal5, ricochetsounds_metal6,
    ricochetsounds_metal7, ricochetsounds_chainfence, ricochetsounds_body,
    ricochetsounds_duck, ricochetsounds_robot1, ricochetsounds_robot2,
    ricochetsounds_robot3, ricochetsounds_misc1, ricochetsounds_misc2,
    ricochetsounds_misc3, ricochetsounds_misc4, ricochetsounds_misc5,
    ricochetsounds_misc6, ricochetsounds_misc7, ricochetsounds_misc8,
    ricochetsounds_misc9, ricochetsounds_misc10,
};
/** Pool of bullet slots. */
Bullet *bullets __attribute__((section(".sbss"))) = 0;
/** First slot of the shot and mine lists. */
int bullethead[2] __attribute__((section(".sbss"))) = { 0 };
/** Last slot of the shot and mine lists. */
int bullettail[2] __attribute__((section(".sbss"))) = { 0 };

/**
 * Returns every bullet slot to the free state and rebuilds the two group lists.
 *
 * @behavior Clears type, prop, particle and emitter references and the owner index of all 50 slots,
 *     then links slots 0 to 19 as list 0 (shots) and slots 20 to 49 as list 1 (mines).
 * @note It only forgets the references. No prop or particle is released.
 */
void bulletRestart(void) {
    int i;
    for (i = 0; i < 50; i++) {
        bullets[i].type = 0;
        bullets[i].model = 0;
        bullets[i].extra2 = 0;
        bullets[i].extra1 = 0;
        bullets[i].trail[0] = 0;
        bullets[i].trail[1] = 0;
        bullets[i].trailEmitter = 0;
        bullets[i].glowEmitter = 0;
        bullets[i].next = i + 1;
        bullets[i].prev = i - 1;
        bullets[i].player = -1;
    }
    bullethead[0] = 0;
    bullettail[0] = 19;
    bullets[bullethead[0]].prev = -1;
    bullets[bullettail[0]].next = -1;
    bullethead[1] = 20;
    bullettail[1] = 49;
    bullets[bullethead[1]].prev = -1;
    bullets[bullettail[1]].next = -1;
}
/**
 * Module reset entry that allocates the bullet pool.
 *
 * @behavior Allocates 13808 bytes with `memAlloc`, stores them in `bullets` and calls
 *     `bulletRestart`.
 * @hazard The allocation is not checked before it is written.
 */
void bulletReset(void) {
    bullets = memAlloc(13808, 1);
    bulletRestart();
}

void propDelete(Prop *);

/**
 * Strips a bullet slot of everything it owns and takes it out of its group list.
 *
 * @behavior Removes the slot from its owner's `mines` entries, deletes its three props, stops
 *     its trail and glow emitters, frees its trail particles and unlinks it, updating
 *     `bullethead` or `bullettail` when it was at an end.
 * @param idx bullet slot index, 0 to 49.
 * @param group list that holds the slot, 0 for shots or 1 for mines.
 * @note The slot type is left unchanged.
 * @hazard The caller MUST relink the slot with `addhead` or `addtail` straight after, or it drops
 *     out of the pool.
 */
void disconnect(int idx, int group) {
    Bullet *b = &bullets[idx];
    int prev = b->prev;
    int next = b->next;
    int i;
    if (b->player >= 0) {
        BulletChr *chr = &chrinfo[b->player];
        for (i = 0; i < 20; i++) {
            if (chr->mines[i] == b)
                chr->mines[i] = 0;
        }
    }
    if (b->model) {
        propDelete(b->model);
        b->model = 0;
    }
    if (b->extra2) {
        propDelete(b->extra2);
        b->extra2 = 0;
    }
    if (b->extra1) {
        propDelete(b->extra1);
        b->extra1 = 0;
    }
    if (b->trailEmitter) {
        particleUpdateRate(b->trailEmitter, 0.0f);
        b->trailEmitter->owner = 0;
        b->trailEmitter = 0;
    }
    if (b->glowEmitter) {
        particleUpdateRate(b->glowEmitter, 0.0f);
        b->glowEmitter->owner = 0;
        b->glowEmitter = 0;
    }
    if (b->trail[0]) {
        particleFree((ParticleList *)b->trail[0]);
        b->trail[0] = 0;
    }
    if (b->trail[1]) {
        particleFree((ParticleList *)b->trail[1]);
        b->trail[1] = 0;
    }
    if (next >= 0) {
        bullets[next].prev = prev;
        b->prev = -1;
    } else {
        bullettail[group] = prev;
    }
    if (prev >= 0) {
        bullets[prev].next = next;
        b->next = -1;
    } else {
        bullethead[group] = next;
    }
}

/**
 * Picks the pool list that serves a bullet type, so mines do not compete with shots for slots.
 *
 * @behavior Pure range test with no side effects.
 * @param type bullet type.
 * @return 1 for the mine types 14 to 16, otherwise 0.
 */
int bulletGetGroupType(int type) {
    if (type < 17) {
        if (type >= 14) {
            return 1;
        }
    }
    return 0;
}
/**
 * Classifies a bullet type as explosive for damage handling.
 *
 * @behavior Pure range test with no side effects.
 * @param type bullet type.
 * @return 1 for types 8 to 18, otherwise 0.
 */
int bulletTypeExplosive(int type) {
    if (type < 19) {
        if (type >= 8) {
            return 1;
        }
    }
    return 0;
}

/**
 * Puts an unlinked slot at the head of a group list.
 *
 * @behavior Updates the slot's links, the old head's `prev` and `bullethead`.
 * @param idx bullet slot index. It MUST NOT already be in the list.
 * @param group list index, 0 or 1. The list MUST NOT be empty.
 */
void addhead(int idx, int group) {
    Bullet *b = &bullets[idx];
    bullets[bullethead[group]].prev = idx;
    b->next = bullethead[group];
    b->prev = -1;
    bullethead[group] = idx;
}

/**
 * Puts an unlinked slot at the tail of a group list.
 *
 * @behavior Updates the slot's links, the old tail's `next` and `bullettail`.
 * @param idx bullet slot index. It MUST NOT already be in the list.
 * @param group list index, 0 or 1. The list MUST NOT be empty.
 */
void addtail(int idx, int group) {
    Bullet *b = &bullets[idx];
    bullets[bullettail[group]].next = idx;
    b->next = -1;
    b->prev = bullettail[group];
    bullettail[group] = idx;
}

/**
 * Hands out a bullet slot from the pool of the given type, recycling a live one when none is free.
 *
 * @behavior Takes the tail slot of the group list, releases whatever it held with `disconnect` and
 *     moves it to the head.
 * @param type bullet type, used only to choose the list.
 * @return the slot. It is never null. Its fields other than the released resources are stale and
 *     the caller MUST fill them.
 */
Bullet *bulletNew(int type) {
    int group = bulletGetGroupType(type);
    int idx = bullettail[group];
    disconnect(idx, group);
    addhead(idx, group);
    return &bullets[idx];
}

/**
 * Ends a bullet and makes its slot the next one handed out.
 *
 * @behavior Sets the type to 0, releases the slot's resources and owner references and moves it to
 *     the tail of its list, which `bulletNew` takes from.
 * @param b a slot inside `bullets`. It MUST NOT be used after the call.
 */
void bulletFree(Bullet *b) {
    int idx = b - bullets;
    int group = bulletGetGroupType(b->type);
    b->type = 0;
    disconnect(idx, group);
    addtail(idx, group);
}
int bgLineTest(int, float *, float *, int, float *, float *, int *, int, int, void **);

void soundStop(int handle);
int propMovingPropInRange(float *pos, int room, float range);

/**
 * Runs one frame of a proximity mine: its arming light, its pop up and the bomb it throws.
 *
 * @behavior Places the light and bomb props on the mine body until they detach. A detached light
 *     falls, bouncing off the launch height when the mine faces up. A detached bomb flies and, on
 *     hitting the world or after 0.65 s, plays a blast sound, spawns explosion, smoke and decal and
 *     frees the bullet. `state` steps from 0 (arm after 3 s) through 1 (wait for a moving prop
 *     within 5.0), 2 (pop the light), 3 (launch the bomb once `age` passes 0.75) and 4.
 * @param b proximity mine bullet (type 16). Its props `model`, `extra1` and `extra2` MUST exist.
 * @param owner prop credited with the explosion. It MAY be null.
 * @note A thrown bomb that crosses glass reports it with `bgProcessGlasshits`.
 * @hazard `b` is freed when the bomb explodes.
 */
void updateProximityProps(Bullet *b, void *owner)
{
    float matrix[4][4] __attribute__((aligned(16)));
    float point[4], normal[4], delta[4];
    float *p;
    Prop *base = b->model;
    int *model = (int *)base->ob->model;
    ObPart *part = (ObPart *)model - model[0];
    matrixTransRotZXY(matrix, base->pos[0], base->pos[1], base->pos[2],
                      base->pitch * 3.1415927f / 180.0f, base->yaw * 3.1415927f / 180.0f,
                      base->rollOffset * 3.1415927f / 180.0f);
    if (b->state < 2) {
        p = (float *)part->points;
        b->extra1->pos[0] = p[0];
        b->extra1->pos[1] = p[1];
        b->extra1->pos[2] = p[2];
        matrixVecMul(matrix, b->extra1->pos);
        b->extra1->room = b->model->room;
        b->extra1->pitch = b->model->pitch;
        b->extra1->yaw = b->model->yaw;
        b->extra1->rollOffset = b->model->rollOffset;
    } else {
        b->extra1->pitch += updateframesf * 16.0f;
        b->extra1->rollOffset -= updateframesf * 12.0f;
        b->extra1->pos[0] += b->extra1->fpos[0] * updateframesf;
        b->extra1->pos[1] += b->extra1->fpos[1] * updateframesf;
        b->extra1->pos[2] += b->extra1->fpos[2] * updateframesf;
        b->extra1->fpos[1] -= updateframesf * 0.006f;
        if (b->axis[1] > 0.95f && b->extra1->pos[1] < b->floorY) {
            b->extra1->pos[1] = b->floorY;
            b->extra1->fpos[0] *= 0.5f;
            b->extra1->fpos[1] *= -0.5f;
            b->extra1->fpos[2] *= 0.5f;
        }
        b->extra1->flags10 &= ~0x40000000;
    }
    if (b->state < 4) {
        p = (float *)part->points + 3;
        b->extra2->pos[0] = p[0];
        b->extra2->pos[1] = p[1];
        b->extra2->pos[2] = p[2];
        matrixVecMul(matrix, b->extra2->pos);
        b->extra2->room = b->model->room;
        b->extra2->pitch = b->model->pitch;
        b->extra2->yaw = b->model->yaw;
        b->extra2->rollOffset = b->model->rollOffset;
    } else {
        void *glass;
        int hit;
        delta[0] = b->extra2->fpos[0] * updateframesf;
        delta[1] = b->extra2->fpos[1] * updateframesf;
        delta[2] = b->extra2->fpos[2] * updateframesf;
        hit = bgLineTest(b->extra2->room, b->extra2->pos, delta, 0, point, normal, &b->extra2->room, 48, 0, &glass);
        if (glass) {
            float white[3] = {1.0f, 1.0f, 1.0f};
            bgProcessGlasshits(b->type, glass, b->glassDamage, white);
        }
        if (b->age > 0.65f || hit) {
            if (b->sound >= 0)
                soundStop(b->sound);
            soundStart(98 + newrnd() % 6, b->extra2->pos);
            particleNewExplosion(0, 0, b->extra2->pos, b->type, b->pos, b->velocity, (int)owner, 0);
            particleNewSmoke(0, b->extra2->pos);
            decalNewDecal(b->type, b->room, (DecalProp *)hit, hit ? point : b->extra2->pos, normal);
            bulletFree(b);
            return;
        }
        b->extra2->pos[0] += delta[0];
        b->extra2->pos[1] += delta[1];
        b->extra2->pos[2] += delta[2];
        b->extra2->fpos[1] -= updateframesf * 0.006f;
    }
    switch (b->state) {
    case 0:
        if (b->age > 3.0f) {
            b->age = 0.0f;
            b->state++;
        }
        break;
    case 1:
        if (propMovingPropInRange(b->pos, b->room, 5.0f))
            b->state++;
        break;
    case 2:
        b->floorY = b->model->pos[1];
        b->extra1->fpos[0] = b->axis[0] * 0.1f + (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 0.1f;
        b->extra1->fpos[1] = newrnd() * (1.0f / 4294967296.0f) * 0.1f + 0.1f;
        b->extra1->fpos[2] = b->axis[2] * 0.1f + (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 0.1f;
        b->state++;
        break;
    case 3:
        if (b->age > 0.75f) {
            b->extra2->fpos[0] = b->axis[0] * 0.08f;
            b->extra2->fpos[1] = b->axis[1] * 0.15f;
            b->extra2->fpos[2] = b->axis[2] * 0.08f;
            b->state++;
            b->age = 0.0f;
        }
        break;
    case 4:
        b->state++;
        break;
    }
}

/**
 * Finds where a shot would strike the prop of its current room, ahead of tracing the world.
 *
 * @behavior Line tests the prop instance of `b->room`. On a hit it stores the prop, point, normal
 *     and hit instance on the bullet, confirms the hit and then restores the previous global last
 *     hit. On a miss it clears `hitProp`.
 * @param b bullet whose position, direction and room drive the test.
 * @hazard `roomprops[b->room]` is dereferenced without a null check.
 */
void bulletInitialiseStraightLineTest(Bullet *b) {
    int part, chunk, poly;
    void *lastinst = obGetLastHitInst(&part, &chunk, &poly);
    if (obInstLineTest(roomprops[b->room]->ob, b->pos, b->velocity, 1, b->hitPoint, b->hitNormal)) {
        b->hitProp = roomprops[b->room];
        obConfirmLastHitInst();
        b->hitInst = (int)obGetLastHitInst(&b->hitPart, &b->hitChunk, &b->hitPoly);
        obSetLastHitInst(lastinst, part, chunk, poly);
    } else {
        b->hitProp = 0;
    }
}
void remoteGetPivotePos(Prop *, float *);
void bulletProcessGlasshits(Bullet *, void *);

/**
 * Finds the first thing a straight flying bullet strikes during one movement step, either world or
 * room prop.
 *
 * @behavior On the first call it also traces from the shooter to the bullet, so walls between them
 *     are not skipped, and tests the room prop. It then traces the step through the world, updating
 *     `b->room`, and retests the prop when the room changes. The prop hit wins when it lies within
 *     the step and no nearer than the world hit is found. The owner's flag 0x20 is cleared during
 *     the traces and restored.
 * @param b bullet being traced.
 * @param dir movement of this step, three floats.
 * @param point receives the hit point, three floats.
 * @param normal receives the hit normal, three floats.
 * @param[out] glass receives the number of glass panes the trace recorded, carried in a pointer
 *     sized slot. It MAY be null.
 * @return 0 for no hit, the `bgLineTest` result for a world hit, or the struck prop.
 * @note A glass hit on the shooter to bullet segment is processed only when nothing else blocks it.
 */
void *bulletStraightLineTest(Bullet *b, float *dir, float *point, float *normal, void **glass) {
    float origin[3], delta[3], d[3];
    int flags = b->owner->flags10;
    int oldroom;
    void *hit, *inst, *result;
    if (b->first) {
        Prop *remote = 0;
        int saved = 0;
        int room;
        b->first = 0;
        if (b->source == 1) {
            origin[0] = ((GunPlayer *)b->owner->handlerFlags)->eye[0];
            origin[1] = ((GunPlayer *)b->owner->handlerFlags)->eye[1];
            origin[2] = ((GunPlayer *)b->owner->handlerFlags)->eye[2];
            room = ((GunPlayer *)b->owner->handlerFlags)->room;
        } else if (b->source == 2) {
            origin[0] = ((GunChr *)b->owner->door)->origin[0];
            origin[1] = ((GunChr *)b->owner->door)->origin[1];
            origin[2] = ((GunChr *)b->owner->door)->origin[2];
            room = b->owner->room;
        } else if (b->source == 3) {
            RTRemote *turret;
            remoteGetPivotePos(b->owner, origin);
            turret = (RTRemote *)b->owner->door;
            remote = turret->target;
            room = turret->room;
            saved = remote->flags10;
            remote->flags10 &= ~32;
        } else {
            origin[0] = b->owner->pos[0];
            origin[1] = b->owner->pos[1];
            origin[2] = b->owner->pos[2];
            room = b->owner->room;
        }
        delta[0] = b->pos[0] - origin[0];
        delta[1] = b->pos[1] - origin[1];
        delta[2] = b->pos[2] - origin[2];
        b->owner->flags10 &= ~32;
        hit = (void *)bgLineTest(room, origin, delta, 0, point, normal, &b->room, 48, 0, glass);
        bulletInitialiseStraightLineTest(b);
        if (remote) remote->flags10 = saved;
        if (hit) {
            b->owner->flags10 = flags;
            if (b->model) b->model->room = b->room;
            return hit;
        }
        if (glass && *glass) bulletProcessGlasshits(b, *glass);
    }
    oldroom = b->room;
    hit = (void *)bgLineTest(oldroom, b->pos, dir, 0, point, normal, &b->room, 114, 0, glass);
    inst = result = b->hitProp;
    if (inst) {
        d[0] = b->hitPoint[0] - (b->pos[0] + dir[0]);
        d[1] = b->hitPoint[1] - (b->pos[1] + dir[1]);
        d[2] = b->hitPoint[2] - (b->pos[2] + dir[2]);
        if (dir[0]*d[0] + dir[1]*d[1] + dir[2]*d[2] <= 0.0f) {
            if (hit) {
                d[0] = point[0] - b->hitPoint[0];
                d[1] = point[1] - b->hitPoint[1];
                d[2] = point[2] - b->hitPoint[2];
                if (dir[0]*d[0] + dir[1]*d[1] + dir[2]*d[2] <= 0.0f) {
                    b->owner->flags10 = flags;
                    if (b->model) b->model->room = b->room;
                    return hit;
                }
            }
            hit = result;
            obSetLastHitInst((void *)b->hitInst, b->hitPart, b->hitChunk, b->hitPoly);
            b->owner->flags10 = flags;
            point[0] = b->hitPoint[0];
            point[1] = b->hitPoint[1];
            point[2] = b->hitPoint[2];
            normal[0] = b->hitNormal[0];
            normal[1] = b->hitNormal[1];
            normal[2] = b->hitNormal[2];
            return hit;
        }
    }
    if (oldroom != b->room) {
        bulletInitialiseStraightLineTest(b);
        inst = b->hitProp;
        if (inst) {
            d[0] = b->hitPoint[0] - (b->pos[0] + dir[0]);
            d[1] = b->hitPoint[1] - (b->pos[1] + dir[1]);
            d[2] = b->hitPoint[2] - (b->pos[2] + dir[2]);
            if (dir[0]*d[0] + dir[1]*d[1] + dir[2]*d[2] <= 0.0f) {
                if (hit) {
                    d[0] = point[0] - b->hitPoint[0];
                    d[1] = point[1] - b->hitPoint[1];
                    d[2] = point[2] - b->hitPoint[2];
                    if (dir[0]*d[0] + dir[1]*d[1] + dir[2]*d[2] <= 0.0f) {
                        b->owner->flags10 = flags;
                        if (b->model) b->model->room = b->room;
                        return hit;
                    }
                }
                obSetLastHitInst((void *)b->hitInst, b->hitPart, b->hitChunk, b->hitPoly);
                b->owner->flags10 = flags;
                point[0] = b->hitPoint[0];
                point[1] = b->hitPoint[1];
                point[2] = b->hitPoint[2];
                normal[0] = b->hitNormal[0];
                normal[1] = b->hitNormal[1];
                normal[2] = b->hitNormal[2];
                if (b->model) b->model->room = b->room;
                return inst;
            }
        }
    }
    b->owner->flags10 = flags;
    if (b->model) b->model->room = b->room;
    return hit;
}

/**
 * World line test for thrown and arcing bullets, which ignore the room prop test.
 *
 * @behavior On the first call it traces from the shooter to the bullet and returns at once on a
 *     hit. Otherwise it traces the movement step, updates `b->room` and moves the body prop to that
 *     room. The owner's flag 0x20 is cleared during the traces and restored.
 * @param b bullet being traced.
 * @param dir movement of this step, three floats.
 * @param point receives the hit point, three floats.
 * @param normal receives the hit normal, three floats.
 * @param[out] glass receives the number of glass panes the trace recorded, carried in a pointer
 *     sized slot. It MAY be null.
 * @return the `bgLineTest` result, 0 for no hit.
 * @note Type 19 is traced from 0.07 below its position. Mine types 14 to 16 pass an extra mask of
 *     4.
 */
int bulletNonStraightLineTest(Bullet *b, float *dir, float *point, float *normal, void **glass) {
    float pos[3], origin[3], delta[3];
    int flags = b->owner->flags10;
    int mask, hit;
    pos[0] = b->pos[0];
    pos[1] = b->pos[1];
    pos[2] = b->pos[2];
    if (b->type == 19) pos[1] -= 0.07f;
    mask = b->type >= 14 && b->type <= 16 ? 4 : 0;
    if (b->first) {
        Prop *remote = 0;
        int saved = 0;
        int room;
        b->first = 0;
        if (b->source == 1) {
            origin[0] = ((GunPlayer *)b->owner->handlerFlags)->eye[0];
            origin[1] = ((GunPlayer *)b->owner->handlerFlags)->eye[1];
            origin[2] = ((GunPlayer *)b->owner->handlerFlags)->eye[2];
            room = ((GunPlayer *)b->owner->handlerFlags)->room;
        } else if (b->source == 2) {
            origin[0] = ((GunChr *)b->owner->door)->origin[0];
            origin[1] = ((GunChr *)b->owner->door)->origin[1];
            origin[2] = ((GunChr *)b->owner->door)->origin[2];
            room = b->owner->room;
        } else if (b->source == 3) {
            remoteGetPivotePos(b->owner, origin);
            remote = ((RTRemote *)b->owner->door)->target;
            room = ((RTRemote *)b->owner->door)->room;
            saved = remote->flags10;
            remote->flags10 &= ~32;
        } else {
            origin[0] = b->owner->pos[0];
            origin[1] = b->owner->pos[1];
            origin[2] = b->owner->pos[2];
            room = b->owner->room;
        }
        delta[0] = pos[0] - origin[0];
        delta[1] = pos[1] - origin[1];
        delta[2] = pos[2] - origin[2];
        b->owner->flags10 &= ~32;
        hit = bgLineTest(room, origin, delta, 0, point, normal, &b->room, 112, mask, glass);
        if (remote) remote->flags10 = saved;
        if (hit) {
            b->owner->flags10 = flags;
            return hit;
        }
        if (glass && *glass) bulletProcessGlasshits(b, *glass);
    }
    hit = bgLineTest(b->room, pos, dir, 0, point, normal, &b->room, 112, mask, glass);
    b->owner->flags10 = flags;
    if (b->model) b->model->room = b->room;
    return hit;
}

/**
 * Sets off the mines caught by a blast.
 *
 * @behavior For each mine within `radius` that has a clear line to the centre: a proximity mine
 *     (type 16) still in state 0 or 1 jumps to state 2 to start its trigger sequence. Types 14 and
 *     15 explode at once with sound, explosion, smoke and decal, and are freed.
 * @param pos blast centre, three floats.
 * @param radius blast radius in world units. The test is strictly inside.
 */
void bulletExplodeMines(float *pos, float radius) {
    int i;
    float d[3];
    float limit = radius * radius;
    for (i = 20; i < 50; i++) {
        Bullet *b = &bullets[i];
        if (b->type >= 14 && b->type <= 16) {
            d[0] = pos[0] - b->pos[0];
            d[1] = pos[1] - b->pos[1];
            d[2] = pos[2] - b->pos[2];
            if (d[0]*d[0] + d[1]*d[1] + d[2]*d[2] < limit &&
                !bgLineTest(b->room, b->pos, d, 0, 0, 0, 0, 0, 0, 0)) {
                if (b->type == 16) {
                    if (b->state < 2) b->state = 2;
                } else {
                    void *owner = 0;
                    if (b->player >= 0) {
                        if (b->source == 1) owner = players[b->player].prop;
                        else if (b->source == 2) owner = chrinfo[b->player].prop;
                    }
                    soundStart(98 + newrnd() % 6, b->pos);
                    particleNewExplosion(0, 0, b->pos, b->type, b->pos, b->velocity, (int)owner, 0);
                    particleNewSmoke(0, b->pos);
                    decalNewDecal(b->type, b->room, 0, b->pos, 0);
                    bulletFree(b);
                }
            }
        }
    }
}

/**
 * Reports how many mines of each kind are stuck to a prop.
 *
 * @behavior Scans mine slots 20 to 49 and counts the live ones whose `attachProp` is `prop`.
 * @param prop prop to match.
 * @param[out] a number of type 16 (proximity) mines.
 * @param[out] b number of type 14 (remote) mines.
 * @param[out] c number of type 15 mines.
 */
void bulletGetMinesAttachedToProp(void *prop, int *a, int *b, int *c) {
    int i;
    *a = 0;
    *b = 0;
    *c = 0;
    for (i = 20; i < 50; i++) {
        Bullet *bul = &bullets[i];
        if (bul->type != 0 && bul->attachProp == prop) {
            switch (bul->type) {
            case 16:
                (*a)++;
                break;
            case 14:
                (*b)++;
                break;
            case 15:
                (*c)++;
                break;
            }
        }
    }
}
/**
 * Detonates one placed mine and credits its owner.
 *
 * @behavior Plays one of sounds 98 to 103, spawns explosion, smoke and decal at the mine and frees
 *     it. The blast is credited to the owning player or character prop, or to nobody.
 * @param b live mine. It MUST NOT be used after the call.
 */
void bulletExplodeRemoteMine(Bullet *b) {
    void *owner = 0;
    if (b->source == 1 && b->player >= 0) owner = players[b->player].prop;
    else if (b->source == 2 && b->player >= 0) owner = chrinfo[b->player].prop;
    soundStart(98 + newrnd() % 6, b->pos);
    particleNewExplosion(0, 0, b->pos, b->type, b->pos, b->velocity, (int)owner, 0);
    particleNewSmoke(0, b->pos);
    decalNewDecal(b->type, b->room, 0, b->pos, 0);
    bulletFree(b);
}
/**
 * Plays a ricochet fitting the surface that was struck.
 *
 * @behavior Picks a random entry of the zero terminated sound list `ricochetsoundarrays[type]` and
 *     queues it at `pos` with volume 5 for type 0 and 15 otherwise.
 * @param type surface type index into `ricochetsoundarrays`.
 * @param pos sound position, three floats.
 * @hazard An empty list divides by zero.
 */
void ricochetsfx(int type, float *pos) {
    int *sounds = ricochetsoundarrays[type];
    unsigned int len = 0;
    while (sounds[len] != 0) {
        len++;
    }
    soundDelayStartEx(sounds[newrnd() % len], pos, type ? 5 : 15, 0);
}
/** Frames per second the frame count based timers are scaled by. */
#ifdef VERSION_EU
#define BULLET_FPS 50.0f
#else
#define BULLET_FPS 60.0f
#endif
/** State handed to obInstSetOverrideStates to fade a type 19 model; the US 1.1 build numbers it one higher. */
#ifdef VERSION_US_1_1
#define BULLET_FADE_STATE 4
#else
#define BULLET_FADE_STATE 3
#endif

int soundStart(int sound, float *pos);
double atan2(double y, double x);
double sqrt(double x);
float sqrtf(float x);
void propDamage(Prop *target, float damage, Prop *source, float *point, int type, float *pos, float *velocity,
                Bullet *bullet, int flags);
void obInstSetOverrideStates(void *inst, int state, int color, int blend, unsigned char alpha);
void obInstSetAnim(void *inst, int anim, float speed);
int chrLineTestChr(Prop *prop, float *start, float *direction, float *end, int mode, float *pos, float *normal,
                   int flags);
int chrGetLastHitPart(void);
void sceVu0InversMatrix(float (*out)[4], float (*in)[4]);
void sceVu0CopyMatrix(float (*out)[4], float (*in)[4]);
void sceVu0UnitMatrix(float (*out)[4]);

/**
 * Stores a bullet's position and type on the character record of its shooter.
 *
 * @behavior Writes `clearedAfterShot` and `bulletType` of `chrinfo[b->player]`. gunTick zeroes the position again
 *     0.6 s after the shooter's last shot.
 * @param b bullet whose position and type are recorded.
 * @hazard `b->player` is used as an index without a range check; the caller MUST know it is not -1.
 */
static inline void bulletRecordShot(Bullet *b)
{
    chrinfo[b->player].clearedAfterShot[0] = b->pos[0];
    chrinfo[b->player].clearedAfterShot[1] = b->pos[1];
    chrinfo[b->player].clearedAfterShot[2] = b->pos[2];
    chrinfo[b->player].bulletType = b->type;
}

/**
 * Advances every live bullet, grenade, rocket and mine by one frame.
 *
 * @behavior For each live slot it moves the bullet by its velocity and ages it, then acts by type: 2 to 7 are
 *     straight shots that hit, damage and may ricochet; 8 to 13 and 17 to 19 are projectiles that fly, bounce,
 *     trail particles and explode, burst or come to rest; 14 to 16 are mines that stick to what they hit and
 *     follow it. The shooter's own prop is taken out of the line tests while its shot is young.
 * @bug Type 19 records its position on the shooter's character without testing that `player` is not -1.
 * @hazard `model` of projectiles and mines is used without a null check, and a mine reads the model of the prop
 *     it is stuck to on the assumption that the prop still exists.
 * @note A bullet with a shooter player has prop flag 0x20 set on that player's prop after its step, even when the
 *     flag was left alone before it. A computer shooter has it cleared for every step.
 * @note US 1.1 turns the rotating part of a type 15 mine by a fixed amount each call; the other builds scale it by
 *     the frame time.
 */
void bulletTick(void)
{
    int i;
    for (i = 0; i < 50; i++) {
        Bullet *b = &bullets[i];
        float delta[3];
        float dir[3];
        float reflected[3];
        float point[3];
        float normal[3];
        float matrix[4][4] __attribute__((aligned(16)));
        /* An inverse of matrix; a stuck mine uses its first two rows as a position and a normal. */
        float work[4][4] __attribute__((aligned(16)));
        float scale;
        void *glass;
        float impulse, incidence;
        Prop *owner;
        if (b->type == 0)
            continue;
        owner = 0;
        if (b->player >= 0) {
            if (b->source == 1 || b->source == 4) {
                owner = players[b->player].prop;
                if (b->age <= 0.05f)
                    owner->flags10 &= ~32;
            } else if (b->source == 2) {
                owner = chrinfo[b->player].prop;
                owner->flags10 &= ~32;
            }
        }
        delta[0] = b->velocity[0] * updateframesf;
        delta[1] = b->velocity[1] * updateframesf;
        delta[2] = b->velocity[2] * updateframesf;
        b->age += updateframesf / BULLET_FPS;
        switch (b->type) {
        case 2: case 3: case 4:
            if (updateframesi > 0) {
                Prop *hit;
                if (b->age >= 2.0f) {
                    bulletFree(b);
                    break;
                }
                hit = bulletStraightLineTest(b, delta, point, normal, &glass);
                if (glass)
                    bulletProcessGlasshits(b, glass);
                if (hit) {
                    float speed, mirror;
                    int hitType = hit->type;
                    speed = b->velocity[0] * b->velocity[0] + b->velocity[1] * b->velocity[1]
                            + b->velocity[2] * b->velocity[2];
                    scale = 1.0f / speed;
                    dir[0] = b->velocity[0] * scale;
                    dir[1] = b->velocity[1] * scale;
                    dir[2] = b->velocity[2] * scale;
                    incidence = dir[0] * normal[0] + dir[1] * normal[1] + dir[2] * normal[2];
                    mirror = incidence + incidence;
                    reflected[0] = dir[0] - mirror * normal[0];
                    reflected[1] = dir[1] - mirror * normal[1];
                    reflected[2] = dir[2] - mirror * normal[2];
                    if (hitType == 8) {
                        soundStart(404, point);
                    } else {
                        int surface = 0;
                        int part, chunk;
                        ObInstance *inst = obGetLastHitInst(&part, &chunk, 0);
                        if (inst) {
                            ObPart *parts = (ObPart *)inst->model - inst->model->numparts;
                            ObPart *struck = parts + part;
                            ObVifChunk *chunks = struck->chunks[0];
                            if (chunks && chunks[chunk].texture != -1) {
                                ObTexInfo *textures = (ObTexInfo *)inst->model->texture;
                                surface = ((TexCache *)thistexbuf)->flags[textures[chunks[chunk].texture].offset];
                            }
                        }
                        ricochetsfx(surface, point);
                        particleNewSparks(0, point, reflected);
                        particleNewSmoke(0, point);
                        decalNewDecal(b->type, b->room, (DecalProp *)hit, point, normal);
                    }
                    propDamage(hit, b->damage, owner, point, b->type, b->pos, b->velocity, b, 0);
                    bulletExplodeMines(point, 0.15f);
                    if (b->trail[0]) {
                        particleFree((ParticleList *)b->trail[0]);
                        b->trail[0] = 0;
                    }
                    if (b->trail[1]) {
                        particleFree((ParticleList *)b->trail[1]);
                        b->trail[1] = 0;
                    }
                    if (b->ricochetChance < newrnd() * (1.0f / 4294967296.0f) || hitType == 8) {
                        bulletFree(b);
                    } else {
                        b->ricochetChance *= b->ricochetChance;
                        b->ricocheted = 1;
                        b->pos[0] = point[0] + normal[0] * 0.01f;
                        b->pos[1] = point[1] + normal[1] * 0.01f;
                        b->pos[2] = point[2] + normal[2] * 0.01f;
                        b->velocity[0] = reflected[0] * speed;
                        b->velocity[1] = reflected[1] * speed;
                        b->velocity[2] = reflected[2] * speed;
                        b->trail[0] = (int)particleNewTracer((int)b->trail, b->pos, b->velocity, 15);
                        bulletInitialiseStraightLineTest(b);
                        b->id = 1;
                        b->age = 0.0f;
                    }
                } else {
                    b->pos[0] += delta[0];
                    b->pos[1] += delta[1];
                    b->pos[2] += delta[2];
                }
            }
            break;
        case 5: case 6: case 7:
            if (updateframesi > 0) {
                Prop *hit;
                if (b->age >= 2.0f) {
                    bulletFree(b);
                    break;
                }
                hit = bulletStraightLineTest(b, delta, point, normal, &glass);
                if (glass)
                    bulletProcessGlasshits(b, glass);
                if (hit) {
                    float speed, mirror;
                    int hitType = hit->type;
                    int colour = -1;
                    speed = b->velocity[0] * b->velocity[0] + b->velocity[1] * b->velocity[1]
                            + b->velocity[2] * b->velocity[2];
                    scale = 1.0f / speed;
                    dir[0] = b->velocity[0] * scale;
                    dir[1] = b->velocity[1] * scale;
                    dir[2] = b->velocity[2] * scale;
                    incidence = dir[0] * normal[0] + dir[1] * normal[1] + dir[2] * normal[2];
                    mirror = incidence + incidence;
                    reflected[0] = dir[0] - mirror * normal[0];
                    reflected[1] = dir[1] - mirror * normal[1];
                    reflected[2] = dir[2] - mirror * normal[2];
                    if (b->trail[0]) {
                        colour = ((ParticleList *)b->trail[0])->data.pulse.type;
                        particleFree((ParticleList *)b->trail[0]);
                        b->trail[0] = 0;
                    }
                    if (b->trail[1]) {
                        colour = ((ParticleList *)b->trail[1])->data.pulse.type;
                        particleFree((ParticleList *)b->trail[1]);
                        b->trail[1] = 0;
                    }
                    if (hitType == 8) {
                        soundStart(404, point);
                    } else {
                        soundDelayStartEx(174 + (newrnd() & 3), point, 20, 0);
                        particleNewSpriteSparks(0, colour, point, reflected);
                        decalNewDecal(b->type, b->room, (DecalProp *)hit, point, normal);
                    }
                    propDamage(hit, b->damage, owner, point, b->type, b->pos, b->velocity, b, 0);
                    bulletExplodeMines(point, 0.3f);
                    if (speed < 0.5f || b->ricochetChance < newrnd() * (1.0f / 4294967296.0f) || hitType == 8) {
                        bulletFree(b);
                    } else {
                        b->pos[0] = point[0] + normal[0] * 0.01f;
                        b->pos[1] = point[1] + normal[1] * 0.01f;
                        b->pos[2] = point[2] + normal[2] * 0.01f;
                        b->velocity[0] = reflected[0] * speed;
                        b->velocity[1] = reflected[1] * speed;
                        b->velocity[2] = reflected[2] * speed;
                        if (colour >= 0)
                            b->trail[0] = (int)particleNewPulse((int)b->trail, colour, b->pos, b->velocity, 15);
                        bulletInitialiseStraightLineTest(b);
                        b->age = 0.0f;
                    }
                } else {
                    b->pos[0] += delta[0];
                    b->pos[1] += delta[1];
                    b->pos[2] += delta[2];
                }
            }
            break;
        case 8: case 9:
            if (updateframesi > 0) {
                Prop *hit;
                if (b->age >= 3.0f) {
                    bulletFree(b);
                    break;
                }
                hit = (Prop *)bulletNonStraightLineTest(b, delta, point, normal, &glass);
                if (glass)
                    bulletProcessGlasshits(b, glass);
                if (hit) {
                    soundStart(98 + newrnd() % 6, point);
                    particleNewExplosion(0, 0, point, b->type, b->pos, b->velocity, (int)owner, (int *)hit);
                    particleNewBurst(0, 13, b->pos, 0, 0.0f);
                    if (b->trailEmitter)
                        particleUpdateRate(b->trailEmitter, 0.0f);
                    decalNewDecal(b->type, b->room, (DecalProp *)hit, point, normal);
                    propDamage(hit, 0.0f, owner, point, b->type, b->pos, b->velocity, b, 0);
                    bulletFree(b);
                } else {
                    int j;
                    b->pos[0] += delta[0];
                    b->pos[1] += delta[1];
                    b->pos[2] += delta[2];
                    for (j = 0; j < updateframesi; j++) {
                        b->velocity[0] *= 1.02f;
                        b->velocity[1] = b->velocity[1] * 1.02f + 0.0005f;
                        b->velocity[2] *= 1.02f;
                    }
                    b->model->pos[0] = b->pos[0];
                    b->model->pos[1] = b->pos[1];
                    b->model->pos[2] = b->pos[2];
                    if (!b->trailEmitter || b->trailEmitter->count >= 100) {
                        if (b->trailEmitter) {
                            particleUpdateRate(b->trailEmitter, 0.0f);
                            b->trailEmitter->owner = 0;
                        }
                        b->trailEmitter = (ParticleList *)particleNewTrail((int)&b->trailEmitter, 1, b->pos, 60);
                    } else {
                        particleUpdatePos(b->trailEmitter, b->model->pos);
                    }
                }
            }
            break;
        case 10: case 11: case 12: case 13:
            if (updateframesi > 0) {
                Prop *hit = (Prop *)bulletNonStraightLineTest(b, delta, point, normal, &glass);
                if (b->type == 10 || b->type == 13)
                    hit = 0;
                if (glass)
                    bulletProcessGlasshits(b, glass);
                if (b->age >= 3.0f || hit) {
                    int explosion = 0;
                    switch (b->type) {
                    case 10: explosion = 4; break;
                    case 11: explosion = 2; break;
                    case 12: explosion = 3; break;
                    }
                    soundStart(98 + newrnd() % 6, b->pos);
                    particleNewExplosion(0, explosion, b->pos, b->type, b->pos, b->velocity, (int)owner, (int *)hit);
                    if (b->trailEmitter)
                        particleUpdateRate(b->trailEmitter, 0.0f);
                    particleNewBurst(0, 13, b->pos, 0, 0.0f);
                    decalNewDecal(b->type, b->room, (DecalProp *)hit, hit ? point : b->pos, normal);
                    bulletFree(b);
                } else if (delta[0] != 0.0f || delta[1] != 0.0f || delta[2] != 0.0f) {
                    if (bulletNonStraightLineTest(b, delta, point, normal, 0)) {
                        b->pos[0] = point[0] + normal[0] * 0.01f;
                        b->pos[1] = point[1] + normal[1] * 0.01f;
                        b->pos[2] = point[2] + normal[2] * 0.01f;
                        impulse = b->velocity[0] * normal[0] + b->velocity[1] * normal[1] + b->velocity[2] * normal[2];
                        impulse *= -2.0f;
                        b->velocity[0] = (b->velocity[0] + normal[0] * impulse) * 0.7f;
                        b->velocity[1] = (b->velocity[1] + normal[1] * impulse) * 0.7f;
                        b->velocity[2] = (b->velocity[2] + normal[2] * impulse) * 0.7f;
                        if (b->velocity[0] * b->velocity[0] + b->velocity[1] * b->velocity[1]
                                + b->velocity[2] * b->velocity[2] < 0.05f * 0.05f) {
                            b->velocity[0] = 0.0f;
                            b->velocity[1] = 0.0f;
                            b->velocity[2] = 0.0f;
                        } else if (updateframesi > 0) {
                            b->velocity[1] += updateframesf * (-0.5f / BULLET_FPS);
                            switch (++b->bounces) {
                            case 1: soundStart(179, b->pos); break;
                            case 2: soundStart(180, b->pos); break;
                            case 3: soundStart(181, b->pos); break;
                            case 4: soundStart(182, b->pos); break;
                            }
                        }
                        b->model->pos[0] = b->pos[0];
                        b->model->pos[1] = b->pos[1];
                        b->model->pos[2] = b->pos[2];
                    } else {
                        b->pos[0] += delta[0];
                        b->pos[1] += delta[1];
                        b->pos[2] += delta[2];
                        b->velocity[1] += updateframesf * (-0.5f / BULLET_FPS);
                        b->velocity[0] *= 0.99f;
                        b->velocity[1] *= 0.99f;
                        b->velocity[2] *= 0.99f;
                        b->model->pos[0] = b->pos[0];
                        b->model->pos[1] = b->pos[1];
                        b->model->pos[2] = b->pos[2];
                        b->model->rollAxis[0] = newrnd() * (1.0f / 4294967296.0f);
                        b->model->rollAxis[1] = newrnd() * (1.0f / 4294967296.0f);
                        b->model->rollAxis[2] = newrnd() * (1.0f / 4294967296.0f);
                        scale = 1.0 / sqrt(b->model->rollAxis[0] * b->model->rollAxis[0]
                                           + b->model->rollAxis[1] * b->model->rollAxis[1]
                                           + b->model->rollAxis[2] * b->model->rollAxis[2]);
                        b->model->rollAxis[0] *= scale;
                        b->model->rollAxis[1] *= scale;
                        b->model->rollAxis[2] *= scale;
                    }
                    if (!b->trailEmitter || b->trailEmitter->count >= 100) {
                        int smoke;
                        switch (b->type) {
                        case 10: smoke = 4; break;
                        case 11: smoke = 5; break;
                        case 12: smoke = 6; break;
#ifdef VERSION_US_1_1
                        case 13: smoke = 7; break;
#else
                        case 13:
                        default: smoke = 7; break;
#endif
                        }
                        if (b->trailEmitter) {
                            particleUpdateRate(b->trailEmitter, 0.0f);
                            b->trailEmitter->owner = 0;
                        }
                        b->trailEmitter = (ParticleList *)particleNewTrail((int)&b->trailEmitter, smoke, b->pos, 20);
                    } else {
                        particleUpdatePos(b->trailEmitter, b->model->pos);
                    }
                }
                if (b->model && b->model->roll > 0.0f) {
                    b->model->roll *= 0.95f;
                    b->model->rollAngle += b->model->roll;
                    while (b->model->rollAngle > 360.0f)
                        b->model->rollAngle -= 360.0f;
                }
            }
            if (b->player >= 0)
                bulletRecordShot(b);
            break;
        case 17: case 18: {
            float fuse = b->type == 17 ? 1.7f : 1.0f;
            if (b->age >= fuse) {
                soundStart(98 + newrnd() % 6, b->pos);
                particleNewExplosion(0, 4, b->pos, b->type, b->pos, b->velocity, (int)owner, 0);
                if (b->trailEmitter)
                    particleUpdateRate(b->trailEmitter, 0.0f);
                if (b->glowEmitter)
                    particleUpdateRate(b->glowEmitter, 0.0f);
                particleNewBurst(0, 13, b->pos, 0, 0.0f);
                decalNewDecal(b->type, b->room, 0, b->pos, 0);
                bulletFree(b);
            } else {
                if (delta[0] != 0.0f || delta[1] != 0.0f || delta[2] != 0.0f) {
                    Prop *hit = (Prop *)bulletNonStraightLineTest(b, delta, point, normal, &glass);
                    if (glass)
                        bulletProcessGlasshits(b, glass);
                    if (hit) {
                        b->pos[0] = point[0] + normal[0] * 0.01f;
                        b->pos[1] = point[1] + normal[1] * 0.01f;
                        b->pos[2] = point[2] + normal[2] * 0.01f;
                        impulse = b->velocity[0] * normal[0] + b->velocity[1] * normal[1] + b->velocity[2] * normal[2];
                        impulse *= -2.0f;
                        b->velocity[0] = (b->velocity[0] + normal[0] * impulse) * 0.7f;
                        b->velocity[1] = (b->velocity[1] + normal[1] * impulse) * 0.7f;
                        b->velocity[2] = (b->velocity[2] + normal[2] * impulse) * 0.7f;
                        if (b->velocity[0] * b->velocity[0] + b->velocity[1] * b->velocity[1]
                                + b->velocity[2] * b->velocity[2] < 0.05f * 0.05f) {
                            b->velocity[0] = 0.0f;
                            b->velocity[1] = 0.0f;
                            b->velocity[2] = 0.0f;
                            b->spin[0] = b->model->pitch;
                            b->spin[1] = b->model->yaw;
                            b->spin[2] = b->model->rollOffset;
                        } else {
                            b->velocity[1] += updateframesf * (-0.5f / BULLET_FPS);
                            b->spin[0] *= -0.9f;
                            b->spin[1] *= 0.9f;
                            b->spin[2] *= 0.9f;
                            switch (++b->bounces) {
                            case 1: soundStart(179, b->pos); break;
                            case 2: soundStart(180, b->pos); break;
                            case 3: soundStart(181, b->pos); break;
                            case 4: soundStart(182, b->pos); break;
                            }
                        }
                        b->model->pos[0] = b->pos[0];
                        b->model->pos[1] = b->pos[1];
                        b->model->pos[2] = b->pos[2];
                    } else {
                        b->pos[0] += delta[0];
                        b->pos[1] += delta[1];
                        b->pos[2] += delta[2];
                        b->velocity[1] += updateframesf * (-0.5f / BULLET_FPS);
                        b->velocity[0] *= 0.99f;
                        b->velocity[1] *= 0.99f;
                        b->velocity[2] *= 0.99f;
                        b->model->pos[0] = b->pos[0];
                        b->model->pos[1] = b->pos[1];
                        b->model->pos[2] = b->pos[2];
                        b->model->pitch += b->spin[0];
                        if (b->model->pitch < 0.0f)
                            b->model->pitch += 360.0f;
                        if (b->model->pitch >= 360.0f)
                            b->model->pitch -= 360.0f;
                        b->model->yaw += b->spin[1];
                        if (b->model->yaw < 0.0f)
                            b->model->yaw += 360.0f;
                        if (b->model->yaw >= 360.0f)
                            b->model->yaw -= 360.0f;
                        b->model->rollOffset += b->spin[2];
                        if (b->model->rollOffset < 0.0f)
                            b->model->rollOffset += 360.0f;
                        if (b->model->rollOffset >= 360.0f)
                            b->model->rollOffset -= 360.0f;
                    }
                    if (!b->trailEmitter || b->trailEmitter->count >= 100) {
                        if (b->trailEmitter) {
                            particleUpdateRate(b->trailEmitter, 0.0f);
                            b->trailEmitter->owner = 0;
                        }
                        b->trailEmitter = (ParticleList *)particleNewTrail((int)&b->trailEmitter, 2, b->pos, 10);
                    } else {
                        particleUpdatePos(b->trailEmitter, b->model->pos);
                    }
                } else {
                    b->model->pitch = b->spin[0] + 90.0f;
                    b->model->yaw = b->spin[1];
                    b->model->rollOffset = b->spin[2];
                    b->spin[0] *= 0.95f;
                    b->spin[1] *= 0.95f;
                    b->spin[2] *= 0.95f;
                }
                if (!b->glowEmitter || b->glowEmitter->count >= 100) {
                    if (b->glowEmitter) {
                        particleUpdateRate(b->glowEmitter, 0.0f);
                        b->glowEmitter->owner = 0;
                    }
                    b->glowEmitter = (ParticleList *)particleNewTrail((int)&b->glowEmitter, 3, b->pos, 80);
                } else {
                    particleUpdatePos(b->glowEmitter, b->model->pos);
                }
            }
            if (b->player >= 0)
                bulletRecordShot(b);
            break;
        }
        case 19:
            if (updateframesi > 0) {
                if (delta[0] != 0.0f || delta[1] != 0.0f || delta[2] != 0.0f) {
                    Prop *hit = (Prop *)bulletNonStraightLineTest(b, delta, point, normal, &glass);
                    if (glass)
                        bulletProcessGlasshits(b, glass);
                    if (hit) {
                        if (hit->type == 8)
                            propDamage(hit, b->damage, owner, point, b->type, b->pos, b->velocity, b, 0);
                        b->pos[0] = point[0] + normal[0] * 0.01f;
                        b->pos[1] = point[1] + normal[1] * 0.01f + 0.07f;
                        b->pos[2] = point[2] + normal[2] * 0.01f;
                        impulse = b->velocity[0] * normal[0] + b->velocity[1] * normal[1] + b->velocity[2] * normal[2];
                        impulse *= -2.0f;
                        b->velocity[0] = (b->velocity[0] + normal[0] * impulse) * 0.4f;
                        b->velocity[1] = (b->velocity[1] + normal[1] * impulse) * 0.5f;
                        b->velocity[2] = (b->velocity[2] + normal[2] * impulse) * 0.4f;
                        if (b->velocity[0] * b->velocity[0] + b->velocity[1] * b->velocity[1]
                                + b->velocity[2] * b->velocity[2] < 0.0064f
                                && hit->type != 8 && normal[1] > 0.8f) {
                            b->model->pitch = atan2(normal[2], normal[1]) * 180.0 / 3.1415927f + 90.0;
                            b->model->rollOffset
                                = -(atan2(normal[0], sqrtf(normal[1] * normal[1] + normal[2] * normal[2])) * 180.0
                                    / 3.1415927f);
                            b->model->yaw = 0.0f;
                            b->fade = 1.0f;
                            b->velocity[0] = 0.0f;
                            b->velocity[1] = 0.0f;
                            b->velocity[2] = 0.0f;
                        } else {
                            b->velocity[1] += updateframesf * (-0.5f / BULLET_FPS);
                            b->spin[0] *= -0.9f;
                            b->spin[1] *= 0.9f;
                            b->spin[2] *= 0.9f;
                            b->bounces++;
                            soundStart(136, b->pos);
                        }
                        b->model->pos[0] = b->pos[0];
                        b->model->pos[1] = b->pos[1];
                        b->model->pos[2] = b->pos[2];
                    } else {
                        b->pos[0] += delta[0];
                        b->pos[1] += delta[1];
                        b->pos[2] += delta[2];
                        b->velocity[1] += updateframesf * (-0.5f / BULLET_FPS);
                        b->velocity[0] *= 0.99f;
                        b->velocity[1] *= 0.99f;
                        b->velocity[2] *= 0.99f;
                        b->model->pos[0] = b->pos[0];
                        b->model->pos[1] = b->pos[1];
                        b->model->pos[2] = b->pos[2];
                        b->model->pitch += b->spin[0];
                        if (b->model->pitch < 0.0f)
                            b->model->pitch += 360.0f;
                        if (b->model->pitch >= 360.0f)
                            b->model->pitch -= 360.0f;
                        b->model->yaw += b->spin[1];
                        if (b->model->yaw < 0.0f)
                            b->model->yaw += 360.0f;
                        if (b->model->yaw >= 360.0f)
                            b->model->yaw -= 360.0f;
                        b->model->rollOffset += b->spin[2];
                        if (b->model->rollOffset < 0.0f)
                            b->model->rollOffset += 360.0f;
                        if (b->model->rollOffset >= 360.0f)
                            b->model->rollOffset -= 360.0f;
                    }
                } else {
                    obInstSetOverrideStates(b->model->ob, BULLET_FADE_STATE, -1, -1, (int)(b->fade * 127.0f));
                    b->fade -= updateframesf * 0.005f;
                    if (b->fade <= 0.0f) {
                        bulletFree(b);
                        b = 0;
                    }
                }
            }
            if (b)
                bulletRecordShot(b);
            break;
        case 14: case 15: case 16:
            if (updateframesi > 0) {
                if (b->type == 15 && b->age >= 6.0f) {
                    soundStart(98 + newrnd() % 6, b->pos);
                    particleNewExplosion(0, 0, b->pos, b->type, b->pos, b->velocity, (int)owner, 0);
                    particleNewSmoke(0, b->pos);
                    decalNewDecal(b->type, b->room, 0, b->pos, 0);
                    bulletFree(b);
                } else if (delta[0] != 0.0f || delta[1] != 0.0f || delta[2] != 0.0f) {
                    Prop *hit = (Prop *)bulletNonStraightLineTest(b, delta, point, normal, &glass);
                    if (glass)
                        bulletProcessGlasshits(b, glass);
                    if (hit) {
                        soundStart(194, b->pos);
                        if (hit->type == 2) {
                            b->attachProp = 0;
                            b->attachPart = -1;
                        } else if (hit->type == 8) {
                            ObPart *parts = (ObPart *)hit->ob->model - hit->ob->model->numparts;
                            float scale = 1.0f / sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
                            delta[0] *= scale;
                            delta[1] *= scale;
                            delta[2] *= scale;
                            chrLineTestChr(hit, b->pos, delta, 0, 1, point, normal, 2);
                            b->attachProp = hit;
                            b->attachPart = parts[chrGetLastHitPart()].matrix;
                            if (b->attachPart < 0) {
                                if (parts[chrGetLastHitPart()].parent >= 0)
                                    b->attachPart = parts[parts[chrGetLastHitPart()].parent].matrix;
                                if (b->attachPart < 0) {
                                    if (parts[chrGetLastHitPart()].child >= 0)
                                        b->attachPart = parts[parts[chrGetLastHitPart()].child].matrix;
                                }
                            }
                        } else {
                            int hitPart;
                            ObPart *parts = (ObPart *)hit->ob->model - hit->ob->model->numparts;
                            obGetLastHitInst(&hitPart, 0, 0);
                            b->attachProp = hit;
                            b->attachPart = parts[hitPart].matrix;
                        }
                        b->model->pitch = atan2(normal[2], normal[1]) * 180.0 / 3.1415927f;
                        b->model->rollOffset
                            = -(atan2(normal[0], sqrtf(normal[1] * normal[1] + normal[2] * normal[2])) * 180.0
                                / 3.1415927f);
                        b->model->yaw = 0.0f;
                        if (b->attachProp) {
                            float scale;
                            if (hit->mode == 2)
                                matrixRotZXY(matrix, hit->pitch * 3.1415927f / 180.0f, hit->yaw * 3.1415927f / 180.0f,
                                             hit->rollOffset * 3.1415927f / 180.0f);
                            else
                                matrixRotY(matrix, hit->yaw * 3.1415927f / 180.0f);
                            point[0] -= hit->pos[0];
                            point[1] -= hit->pos[1];
                            point[2] -= hit->pos[2];
                            sceVu0InversMatrix(work, matrix);
                            matrixVecMul(work, point);
                            matrixVecMul(work, normal);
                            if (b->attachPart >= 0) {
                                sceVu0CopyMatrix(matrix, hit->ob->mtx[b->attachPart]);
                                point[0] -= matrix[3][0];
                                point[1] -= matrix[3][1];
                                point[2] -= matrix[3][2];
                                matrix[3][0] = 0.0f;
                                matrix[3][1] = 0.0f;
                                matrix[3][2] = 0.0f;
                                sceVu0InversMatrix(work, matrix);
                                matrixVecMul(work, point);
                                matrixVecMul(work, normal);
                            }
                            scale = 1.0f / sqrtf(normal[0] * normal[0] + normal[1] * normal[1]
                                                 + normal[2] * normal[2]);
                            normal[0] *= scale;
                            normal[1] *= scale;
                            normal[2] *= scale;
                            b->attachPos[0] = point[0];
                            b->attachPos[1] = point[1];
                            b->attachPos[2] = point[2];
                            b->attachNormal[0] = normal[0];
                            b->attachNormal[1] = normal[1];
                            b->attachNormal[2] = normal[2];
                        }
                        b->pos[0] = point[0] + normal[0] * 0.015f;
                        b->pos[1] = point[1] + normal[1] * 0.015f;
                        b->pos[2] = point[2] + normal[2] * 0.015f;
                        b->axis[0] = normal[0];
                        b->axis[1] = normal[1];
                        b->axis[2] = normal[2];
                        b->velocity[0] = 0.0f;
                        b->velocity[1] = 0.0f;
                        b->velocity[2] = 0.0f;
                        b->model->pos[0] = b->pos[0];
                        b->model->pos[1] = b->pos[1];
                        b->model->pos[2] = b->pos[2];
                    } else {
                        b->pos[0] += delta[0];
                        b->pos[1] += delta[1];
                        b->pos[2] += delta[2];
                        b->velocity[1] += updateframesf * (-0.5f / BULLET_FPS);
                        b->model->pos[0] = b->pos[0];
                        b->model->pos[1] = b->pos[1];
                        b->model->pos[2] = b->pos[2];
                        b->model->yaw += 12.0f;
                    }
                } else if (b->attachProp) {
                    if (b->attachProp->type == 8 && (((GunChr *)b->attachProp->door)->animFlags & 0x20)) {
                        b->attachProp = 0;
                        b->velocity[1] = updateframesf * (-0.5f / BULLET_FPS);
                    } else {
                        Prop *prop = b->attachProp;
                        work[0][0] = b->attachPos[0];
                        work[0][1] = b->attachPos[1];
                        work[0][2] = b->attachPos[2];
                        work[1][0] = b->attachNormal[0];
                        work[1][1] = b->attachNormal[1];
                        work[1][2] = b->attachNormal[2];
                        if (b->attachPart >= 0) {
                            sceVu0CopyMatrix(matrix, prop->ob->mtx[b->attachPart]);
                            matrixVecMulAligned(matrix, work[0]);
                            matrix[3][0] = 0.0f;
                            matrix[3][1] = 0.0f;
                            matrix[3][2] = 0.0f;
                            matrixVecMulAligned(matrix, work[1]);
                        }
                        if (prop->mode == 2)
                            matrixTransRotZXY(matrix, prop->pos[0], prop->pos[1], prop->pos[2],
                                              prop->pitch * 3.1415927f / 180.0f, prop->yaw * 3.1415927f / 180.0f,
                                              prop->rollOffset * 3.1415927f / 180.0f);
                        else
                            matrixTransRotY(matrix, prop->pos[0], prop->pos[1], prop->pos[2],
                                            prop->yaw * 3.1415927f / 180.0f);
                        matrixVecMulAligned(matrix, work[0]);
                        matrix[3][0] = 0.0f;
                        matrix[3][1] = 0.0f;
                        matrix[3][2] = 0.0f;
                        matrixVecMulAligned(matrix, work[1]);
                        b->model->pos[0] = b->pos[0] = work[0][0];
                        b->model->pos[1] = b->pos[1] = work[0][1];
                        b->model->pos[2] = b->pos[2] = work[0][2];
                        b->axis[0] = work[1][0];
                        b->axis[1] = work[1][1];
                        b->axis[2] = work[1][2];
                        b->model->pitch = atan2(work[1][2], work[1][1]) * 180.0 / 3.1415927f;
                        b->model->rollOffset
                            = -(atan2(work[1][0], sqrtf(work[1][1] * work[1][1] + work[1][2] * work[1][2])) * 180.0
                                / 3.1415927f);
                        b->model->yaw = 0.0f;
                    }
                }
                if (b->type == 16)
                    updateProximityProps(b, owner);
            }
            if (b->type == 15) {
#ifdef VERSION_US_1_1
                b->spin[1] += 0.1f;
                b->timer += b->spin[1];
#else
                b->spin[1] += updateframesf * 0.1f;
                b->timer += b->spin[1] * updateframesf;
#endif
                if (b->timer > 360.0f)
                    b->timer -= 360.0f;
                obInstSetAnim(b->model->ob, 1, 0.0f);
                if (!(b->model->flags10 & 0x100)) {
                    sceVu0UnitMatrix(b->model->ob->mtx[0]);
                    sceVu0UnitMatrix(b->model->ob->mtx[2]);
                    matrixRotY(b->model->ob->mtx[1], b->timer * 3.1415927f / 180.0f);
                }
                if (b->beepCount < (int)(b->age * 2.0f - 1.0f)) {
                    if (++b->beepCount < 10)
                        soundStart(191, b->pos);
                    if (b->beepCount == 10)
                        soundStart(192, b->pos);
                }
            }
            if (b->type == 16 && b->beepCount < (int)(b->age * 0.5f)) {
                soundStart(193, b->pos);
                b->beepCount++;
            }
            break;
        }
        if (owner)
            owner->flags10 |= 32;
    }
}
/**
 * Draw hook of the bullet module.
 *
 * @behavior Runs an empty loop over the 20 shot slots and draws nothing.
 */
void bulletGfx(void) {
    int i;
    for (i = 0; i < 20; i++) {
    }
}

/**
 * Teardown hook of the bullet module.
 *
 * @behavior Does nothing.
 */
void bulletEnd(void) {
}

/**
 * Gives the display colour of a bullet type.
 *
 * @behavior Writes three floats and has no other effect.
 * @param type bullet type.
 * @param[out] rgb red, green and blue in 0 to 1. Types outside 2 to 18 give black.
 */
void bulletGetBulletColour(int type, float *rgb) {
    switch (type) {
    case 2: case 3: case 4:
        rgb[0] = 1.0f; rgb[1] = 1.0f; rgb[2] = 0.4f;
        break;
    case 5:
        rgb[0] = 1.0f; rgb[1] = 0.0f; rgb[2] = 0.0f;
        break;
    case 6:
        rgb[0] = 0.0f; rgb[1] = 1.0f; rgb[2] = 0.0f;
        break;
    case 7:
        rgb[0] = 0.0f; rgb[1] = 0.0f; rgb[2] = 1.0f;
        break;
    case 8: case 9:
        rgb[0] = 1.0f; rgb[1] = 1.0f; rgb[2] = 0.5f;
        break;
    case 10: case 11: case 12: case 13: case 14:
    case 15: case 16: case 17: case 18:
        rgb[0] = 0.3f; rgb[1] = 0.3f; rgb[2] = 0.1f;
        break;
    default:
        rgb[0] = 0.0f; rgb[1] = 0.0f; rgb[2] = 0.0f;
        break;
    }
}
float sqrtf(float);
/**
 * Finds the shot bullet nearest to a point, for effects that react to passing fire.
 *
 * @behavior Scans shot slots 0 to 19 for types 2 to 8, 10, 11, 17 and 18 and keeps the smallest
 *     distance.
 * @param pos point to measure from, three floats.
 * @param[out] distance distance to the returned bullet.
 * @return the closest bullet, or null when there is none in range.
 * @note US 2.0 only considers bullets whose squared distance is below `bulletMaxDistance[0]`. The
 *     other builds have no limit.
 * @note The single pass `do` block around the scan keeps the original register assignment.
 * @bug US 1.1 writes `distance` even when it returns null. The other builds leave it untouched.
 */
Bullet *bulletGetClosest(float *pos, float *distance) {
    Bullet *closest;
#ifdef VERSION_US_2_0

    float best = bulletMaxDistance[0];
#else
    float best = 3.402823466e38f;
#endif
    int i;
    float d[3];
    closest = 0;
    i = 0;
    do {
        for (; i < 20; i++) {
            Bullet *b = &bullets[i];
            float dsq;
            switch (b->type) {
            case 2: case 3: case 4: case 5: case 6: case 7:
            case 8: case 10: case 11: case 17: case 18:
                d[0] = b->pos[0] - pos[0];
                d[1] = b->pos[1] - pos[1];
                d[2] = b->pos[2] - pos[2];
                dsq = d[0]*d[0] + d[1]*d[1] + d[2]*d[2];
                if (dsq < best) {
                    best = dsq;
                    closest = b;
                }
                break;
            }
        }
    } while (0);
#ifdef VERSION_US_1_1
    *distance = sqrtf(best);
#else
    if (closest) *distance = sqrtf(best);
#endif
    return closest;
}
/**
 * Forwards a bullet's glass hit to the background and records the shooter's statistic.
 *
 * @behavior Calls `bgProcessGlasshits` with the bullet damage, raised to 1.0 for types 5 to 7 and
 *     10 to 19. A player owner gains 1 on stat 32. When `glasshitreverse` is set, `b->ricochetChance` is
 *     cleared first.
 * @param b bullet that hit the glass. Its type, damage and `tint` are forwarded.
 * @param param1 number of glass panes recorded by the line test, passed through as a pointer sized
 *     value.
 */
void bulletProcessGlasshits(Bullet *b, void *param1) {
    float f = b->glassDamage;
    switch (b->type) {
    case 5:
    case 6:
    case 7:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        f = 1.0f;
        break;
    }
    if (glasshitreverse != 0) {
        b->ricochetChance = 0;
    }
    if (b->player >= 0 && b->source == 1 && b->owner != 0) {
        statsAdd(32, ((GunChr *)b->owner->door)->chrnum, 1.0f);
    }
    bgProcessGlasshits(b->type, param1, f, b->tint);
}
/**
 * Hides the mines stuck to one prop, typically the viewing player, so they do not block that view.
 *
 * @behavior Clears flag bit 0 on the props of every live mine attached to `prop`, and sets that bit
 *     on the props of every other live mine.
 * @param prop prop whose mines are hidden.
 * @note Because it also shows all other mines, each viewport MUST call it before drawing.
 */
void bulletMakeAttachedMinesInvisible(void *prop) {
    int i;
    for (i = 20; i < 50; i++) {
        Bullet *b = &bullets[i];
        if (b->type != 0) {
            if (b->attachProp == prop) {
                if (b->model != 0) {
                    b->model->flags10 &= ~1U;
                }
                if (b->extra1 != 0) {
                    b->extra1->flags10 &= ~1U;
                }
                if (b->extra2 != 0) {
                    b->extra2->flags10 &= ~1U;
                }
            } else {
                if (b->model != 0) {
                    b->model->flags10 |= 1U;
                }
                if (b->extra1 != 0) {
                    b->extra1->flags10 |= 1U;
                }
                if (b->extra2 != 0) {
                    b->extra2->flags10 |= 1U;
                }
            }
        }
    }
}

