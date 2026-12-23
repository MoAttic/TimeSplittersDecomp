/* TimeSplitters (USA) v2.00, gun/bullet.c. */

typedef struct {
    int pad0[3], room;
    unsigned int flags;
    int pad14[3];
    int **instance;
    int pad24[3];
    float pos[3], vel[3], rx, ry, pad50[2], rz;
} BulletOb;

typedef struct {
    int pad[18];
    float *points;
    int pad4c;
} BulletPart;

typedef struct {
    unsigned char pad0[32];
    void *ob;
} BulletRoomProp;

typedef struct {
    int pad0[3], room;
    unsigned int flags;
    int pad20[7];
    float pos[3];
    unsigned char pad60[292];
    int *chr;
    int *player;
} BulletOwnerProp;

typedef struct {
    int type;
    int next;
    int prev;
    unsigned char padC[12];
    float pos[3];
    unsigned char pad24[12];
    float dir[3];
    int pad3c[3];
    float age;
    int pad4c;
    float f80;
    float v84[3];
    BulletOb *ob96;
    int room;
    int unk104;
    int unk108;
    int unk112;
    int unk116;
    int state;
    int pad7c;
    float axis[3];
    BulletOb *ob140;
    BulletOb *ob144;
    float floorY;
    int unk152;
    int pad9c;
    float v160[3];
    float v172[3];
    void *hitprop;
    int hitres;
    int unk192;
    int unk196;
    int unk200;
    int *unk204;
    int *unk208;
    int pad212, first;
    BulletOwnerProp *owner;
    void *attachprop;
    int padE4[7], sound, pad104[4];
} Bullet;

extern int glasshitreverse;
void StatsAdd(int stat, int chr, float val);
void bgProcessGlasshits(int type, void *, float val, float *pos);

extern BulletRoomProp **roomprops;
void *obGetLastHitInst(int *part, int *chunk, int *poly);
int obInstLineTest(void *ob, float *a, float *b, int flag, float *out1, float *out2);
void obConfirmLastHitInst(void);
void obSetLastHitInst(void *inst, int part, int chunk, int poly);

extern Bullet *bullets;
extern int bullethead[2];
extern int bullettail[2];
void *memAlloc(int size, int align);
void bulletRestart(void);
void disconnect(int idx, int group);
int bulletGetGroupType(int type);
void addhead(int idx, int group);
void addtail(int idx, int group);
unsigned int newrnd(void);
void soundDelayStartEx(int sfx, float *pos, int delay, int);
extern int *ricochetsoundarrays[];

__asm__(".include \"asm/data/gun/bullet.c.0/data.s\"");
__asm__(".include \"asm/data/gun/bullet.c.0/sbss.s\"");

void bulletRestart(void) {
    int i;
    for (i = 0; i < 50; i++) {
        bullets[i].type = 0;
        bullets[i].ob96 = 0;
        bullets[i].ob144 = 0;
        bullets[i].ob140 = 0;
        bullets[i].unk112 = 0;
        bullets[i].unk116 = 0;
        bullets[i].unk204 = 0;
        bullets[i].unk208 = 0;
        bullets[i].next = i + 1;
        bullets[i].prev = i - 1;
        bullets[i].unk108 = -1;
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
void bulletReset(void) {
    bullets = memAlloc(13808, 1);
    bulletRestart();
}
typedef struct {
    unsigned char pad0[384];
    void *prop;
    unsigned char pad184[1432];
} BulletPlayer;

typedef struct {
    unsigned char pad0[3020];
    void *prop;
    unsigned char padbd0[1520];
    Bullet *attached[20];
} BulletChr;

extern BulletPlayer *players;
extern BulletChr *chrinfo;
void propDelete(BulletOb *);
void particleUpdateRate(int *, float);
void particleFree(int);

void disconnect(int idx, int group) {
    Bullet *b = &bullets[idx];
    int prev = b->prev;
    int next = b->next;
    int i;
    if (b->unk108 >= 0) {
        BulletChr *chr = &chrinfo[b->unk108];
        for (i = 0; i < 20; i++) {
            if (chr->attached[i] == b)
                chr->attached[i] = 0;
        }
    }
    if (b->ob96) {
        propDelete(b->ob96);
        b->ob96 = 0;
    }
    if (b->ob144) {
        propDelete(b->ob144);
        b->ob144 = 0;
    }
    if (b->ob140) {
        propDelete(b->ob140);
        b->ob140 = 0;
    }
    if (b->unk204) {
        particleUpdateRate(b->unk204, 0.0f);
        b->unk204[5] = 0;
        b->unk204 = 0;
    }
    if (b->unk208) {
        particleUpdateRate(b->unk208, 0.0f);
        b->unk208[5] = 0;
        b->unk208 = 0;
    }
    if (b->unk112) {
        particleFree(b->unk112);
        b->unk112 = 0;
    }
    if (b->unk116) {
        particleFree(b->unk116);
        b->unk116 = 0;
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

int bulletGetGroupType(int type) {
    if (type < 17) {
        if (type >= 14) {
            return 1;
        }
    }
    return 0;
}
int bulletTypeExplosive(int type) {
    if (type < 19) {
        if (type >= 8) {
            return 1;
        }
    }
    return 0;
}

void addhead(int idx, int group) {
    Bullet *b = &bullets[idx];
    bullets[bullethead[group]].prev = idx;
    b->next = bullethead[group];
    b->prev = -1;
    bullethead[group] = idx;
}

void addtail(int idx, int group) {
    Bullet *b = &bullets[idx];
    bullets[bullettail[group]].next = idx;
    b->next = -1;
    b->prev = bullettail[group];
    bullettail[group] = idx;
}

Bullet *bulletNew(int type) {
    int group = bulletGetGroupType(type);
    int idx = bullettail[group];
    disconnect(idx, group);
    addhead(idx, group);
    return &bullets[idx];
}

void bulletFree(Bullet *b) {
    int idx = b - bullets;
    int group = bulletGetGroupType(b->type);
    b->type = 0;
    disconnect(idx, group);
    addtail(idx, group);
}
void soundStart(int, float *);
void particleNewExplosion(int, int, float *, int, float *, float *, void *, int);
void particleNewSmoke(int, float *);
void decalNewDecal(int, int, int, float *, float *);
int bgLineTest(int, float *, float *, int, float *, float *, int *, int, int, void **);
extern float updateframesf;
void soundStop(int handle);
void matrixTransRotZXY(float *m, float x, float y, float z, float rx, float ry, float rz);
void matrixVecMul(float *m, float *v);
int propMovingPropInRange(float *pos, int room, float range);

void updateProximityProps(Bullet *b, void *owner)
{
    float matrix[16] __attribute__((aligned(16)));
    float point[4], normal[4], delta[4];
    float *p;
    BulletOb *base = b->ob96;
    int *model = *base->instance;
    BulletPart *part = (BulletPart *)model - model[0];
    matrixTransRotZXY(matrix, base->pos[0], base->pos[1], base->pos[2],
                      base->rx * 3.1415927f / 180.0f, base->ry * 3.1415927f / 180.0f,
                      base->rz * 3.1415927f / 180.0f);
    if (b->state < 2) {
        p = part->points;
        b->ob140->pos[0] = p[0];
        b->ob140->pos[1] = p[1];
        b->ob140->pos[2] = p[2];
        matrixVecMul(matrix, b->ob140->pos);
        b->ob140->room = b->ob96->room;
        b->ob140->rx = b->ob96->rx;
        b->ob140->ry = b->ob96->ry;
        b->ob140->rz = b->ob96->rz;
    } else {
        b->ob140->rx += updateframesf * 16.0f;
        b->ob140->rz -= updateframesf * 12.0f;
        b->ob140->pos[0] += b->ob140->vel[0] * updateframesf;
        b->ob140->pos[1] += b->ob140->vel[1] * updateframesf;
        b->ob140->pos[2] += b->ob140->vel[2] * updateframesf;
        b->ob140->vel[1] -= updateframesf * 0.006f;
        if (b->axis[1] > 0.95f && b->ob140->pos[1] < b->floorY) {
            b->ob140->pos[1] = b->floorY;
            b->ob140->vel[0] *= 0.5f;
            b->ob140->vel[1] *= -0.5f;
            b->ob140->vel[2] *= 0.5f;
        }
        b->ob140->flags &= ~0x40000000;
    }
    if (b->state < 4) {
        p = part->points + 3;
        b->ob144->pos[0] = p[0];
        b->ob144->pos[1] = p[1];
        b->ob144->pos[2] = p[2];
        matrixVecMul(matrix, b->ob144->pos);
        b->ob144->room = b->ob96->room;
        b->ob144->rx = b->ob96->rx;
        b->ob144->ry = b->ob96->ry;
        b->ob144->rz = b->ob96->rz;
    } else {
        void *glass;
        int hit;
        delta[0] = b->ob144->vel[0] * updateframesf;
        delta[1] = b->ob144->vel[1] * updateframesf;
        delta[2] = b->ob144->vel[2] * updateframesf;
        hit = bgLineTest(b->ob144->room, b->ob144->pos, delta, 0, point, normal, &b->ob144->room, 48, 0, &glass);
        if (glass) {
            float white[3] = {1.0f, 1.0f, 1.0f};
            bgProcessGlasshits(b->type, glass, b->f80, white);
        }
        if (b->age > 0.65f || hit) {
            if (b->sound >= 0)
                soundStop(b->sound);
            soundStart(98 + newrnd() % 6, b->ob144->pos);
            particleNewExplosion(0, 0, b->ob144->pos, b->type, b->pos, b->dir, owner, 0);
            particleNewSmoke(0, b->ob144->pos);
            decalNewDecal(b->type, b->room, hit, hit ? point : b->ob144->pos, normal);
            bulletFree(b);
            return;
        }
        b->ob144->pos[0] += delta[0];
        b->ob144->pos[1] += delta[1];
        b->ob144->pos[2] += delta[2];
        b->ob144->vel[1] -= updateframesf * 0.006f;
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
        b->floorY = b->ob96->pos[1];
        b->ob140->vel[0] = b->axis[0] * 0.1f + (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 0.1f;
        b->ob140->vel[1] = newrnd() * (1.0f / 4294967296.0f) * 0.1f + 0.1f;
        b->ob140->vel[2] = b->axis[2] * 0.1f + (newrnd() * (1.0f / 4294967296.0f) - 0.5f) * 0.1f;
        b->state++;
        break;
    case 3:
        if (b->age > 0.75f) {
            b->ob144->vel[0] = b->axis[0] * 0.08f;
            b->ob144->vel[1] = b->axis[1] * 0.15f;
            b->ob144->vel[2] = b->axis[2] * 0.08f;
            b->state++;
            b->age = 0.0f;
        }
        break;
    case 4:
        b->state++;
        break;
    }
}

__asm__(".include \"asm/data/gun/bullet.c.0/rodata.0024_00b0.s\"");
void bulletInitialiseStraightLineTest(Bullet *b) {
    int part, chunk, poly;
    void *lastinst = obGetLastHitInst(&part, &chunk, &poly);
    if (obInstLineTest(roomprops[b->room]->ob, b->pos, b->dir, 1, b->v160, b->v172)) {
        b->hitprop = roomprops[b->room];
        obConfirmLastHitInst();
        b->hitres = (int)obGetLastHitInst(&b->unk192, &b->unk196, &b->unk200);
        obSetLastHitInst(lastinst, part, chunk, poly);
    } else {
        b->hitprop = 0;
    }
}
void remoteGetPivotePos(BulletOwnerProp *, float *);
void bulletProcessGlasshits(Bullet *, void *);

void *bulletStraightLineTest(Bullet *b, float *dir, float *point, float *normal, void **glass) {
    float origin[3], delta[3], d[3];
    int flags = b->owner->flags;
    int oldroom;
    void *hit, *inst;
    register void *result asm("$2");
    if (b->first) {
        BulletOb *remote = 0;
        int saved = 0;
        int room;
        register unsigned mask asm("$2");
        b->first = 0;
        if (b->unk104 == 1) {
            origin[0] = ((float *)b->owner->player)[38];
            origin[1] = ((float *)b->owner->player)[39];
            origin[2] = ((float *)b->owner->player)[40];
            room = b->owner->player[199];
        } else if (b->unk104 == 2) {
            origin[0] = ((float *)b->owner->chr)[702];
            origin[1] = ((float *)b->owner->chr)[703];
            origin[2] = ((float *)b->owner->chr)[704];
            room = b->owner->room;
        } else if (b->unk104 == 3) {
            register int *chr asm("$3");
            remoteGetPivotePos(b->owner, origin);
            mask = ~32U;
            chr = b->owner->chr;
            __asm__("" : "+r"(chr));
            remote = (BulletOb *)chr[24];
            room = chr[30];
            saved = remote->flags;
            __asm__("" : : "m"(saved), "r"(mask));
            mask = remote->flags & mask;
            __asm__("" : "+r"(mask));
            remote->flags = mask;
        } else {
            origin[0] = b->owner->pos[0];
            origin[1] = b->owner->pos[1];
            origin[2] = b->owner->pos[2];
            room = b->owner->room;
        }
        delta[0] = b->pos[0] - origin[0];
        delta[1] = b->pos[1] - origin[1];
        delta[2] = b->pos[2] - origin[2];
        b->owner->flags &= ~32;
        hit = (void *)bgLineTest(room, origin, delta, 0, point, normal, &b->room, 48, 0, glass);
        bulletInitialiseStraightLineTest(b);
        if (remote) remote->flags = saved;
        if (hit) goto done;
        if (glass && *glass) bulletProcessGlasshits(b, *glass);
    }
    oldroom = b->room;
    hit = (void *)bgLineTest(oldroom, b->pos, dir, 0, point, normal, &b->room, 114, 0, glass);
    inst = b->hitprop;
    result = inst;
    if (inst) {
        __asm__("" : "+r"(result));
        d[0] = b->v160[0] - (b->pos[0] + dir[0]);
        d[1] = b->v160[1] - (b->pos[1] + dir[1]);
        d[2] = b->v160[2] - (b->pos[2] + dir[2]);
        if (dir[0]*d[0] + dir[1]*d[1] + dir[2]*d[2] <= 0.0f) {
            if (hit) {
                d[0] = point[0] - b->v160[0];
                d[1] = point[1] - b->v160[1];
                d[2] = point[2] - b->v160[2];
                if (dir[0]*d[0] + dir[1]*d[1] + dir[2]*d[2] <= 0.0f) goto done;
            }
            hit = result;
            obSetLastHitInst((void *)b->hitres, b->unk192, b->unk196, b->unk200);
            b->owner->flags = flags;
            point[0] = b->v160[0];
            point[1] = b->v160[1];
            point[2] = b->v160[2];
            normal[0] = b->v172[0];
            normal[1] = b->v172[1];
            normal[2] = b->v172[2];
            return hit;
        }
    }
    if (oldroom != b->room) {
        bulletInitialiseStraightLineTest(b);
        inst = b->hitprop;
        if (inst) {
            d[0] = b->v160[0] - (b->pos[0] + dir[0]);
            d[1] = b->v160[1] - (b->pos[1] + dir[1]);
            d[2] = b->v160[2] - (b->pos[2] + dir[2]);
            if (dir[0]*d[0] + dir[1]*d[1] + dir[2]*d[2] <= 0.0f) {
                if (hit) {
                    d[0] = point[0] - b->v160[0];
                    d[1] = point[1] - b->v160[1];
                    d[2] = point[2] - b->v160[2];
                    if (dir[0]*d[0] + dir[1]*d[1] + dir[2]*d[2] <= 0.0f) goto done;
                }
                obSetLastHitInst((void *)b->hitres, b->unk192, b->unk196, b->unk200);
                b->owner->flags = flags;
                point[0] = b->v160[0];
                point[1] = b->v160[1];
                point[2] = b->v160[2];
                normal[0] = b->v172[0];
                normal[1] = b->v172[1];
                normal[2] = b->v172[2];
                if (b->ob96) b->ob96->room = b->room;
                return inst;
            }
        }
    }
done:
    b->owner->flags = flags;
    if (b->ob96) b->ob96->room = b->room;
    return hit;
}

int bulletNonStraightLineTest(Bullet *b, float *dir, float *point, float *normal, void **glass) {
    float pos[3], origin[3], delta[3];
    int flags = b->owner->flags;
    int mask, hit;
    pos[0] = b->pos[0];
    pos[1] = b->pos[1];
    pos[2] = b->pos[2];
    if (b->type == 19) pos[1] -= 0.07f;
    mask = b->type >= 14 && b->type <= 16 ? 4 : 0;
    if (b->first) {
        BulletOb *remote = 0;
        int saved = 0;
        int room;
        b->first = 0;
        if (b->unk104 == 1) {
            origin[0] = ((float *)b->owner->player)[38];
            origin[1] = ((float *)b->owner->player)[39];
            origin[2] = ((float *)b->owner->player)[40];
            room = b->owner->player[199];
        } else if (b->unk104 == 2) {
            origin[0] = ((float *)b->owner->chr)[702];
            origin[1] = ((float *)b->owner->chr)[703];
            origin[2] = ((float *)b->owner->chr)[704];
            room = b->owner->room;
        } else if (b->unk104 == 3) {
            remoteGetPivotePos(b->owner, origin);
            remote = (BulletOb *)b->owner->chr[24];
            room = b->owner->chr[30];
            saved = remote->flags;
            remote->flags &= ~32;
        } else {
            origin[0] = b->owner->pos[0];
            origin[1] = b->owner->pos[1];
            origin[2] = b->owner->pos[2];
            room = b->owner->room;
        }
        delta[0] = pos[0] - origin[0];
        delta[1] = pos[1] - origin[1];
        delta[2] = pos[2] - origin[2];
        b->owner->flags &= ~32;
        hit = bgLineTest(room, origin, delta, 0, point, normal, &b->room, 112, mask, glass);
        if (remote) remote->flags = saved;
        if (hit) {
            b->owner->flags = flags;
            return hit;
        }
        if (glass && *glass) bulletProcessGlasshits(b, *glass);
    }
    hit = bgLineTest(b->room, pos, dir, 0, point, normal, &b->room, 112, mask, glass);
    b->owner->flags = flags;
    if (b->ob96) b->ob96->room = b->room;
    return hit;
}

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
                    if (b->unk108 >= 0) {
                        if (b->unk104 == 1) owner = players[b->unk108].prop;
                        else if (b->unk104 == 2) owner = chrinfo[b->unk108].prop;
                    }
                    soundStart(98 + newrnd() % 6, b->pos);
                    particleNewExplosion(0, 0, b->pos, b->type, b->pos, b->dir, owner, 0);
                    particleNewSmoke(0, b->pos);
                    decalNewDecal(b->type, b->room, 0, b->pos, 0);
                    bulletFree(b);
                }
            }
        }
    }
}

__asm__(".include \"asm/data/gun/bullet.c.0/lit4.0030_00e0.s\"");
void bulletGetMinesAttachedToProp(void *prop, int *a, int *b, int *c) {
    int i;
    *a = 0;
    *b = 0;
    *c = 0;
    for (i = 20; i < 50; i++) {
        Bullet *bul = &bullets[i];
        if (bul->type != 0 && bul->attachprop == prop) {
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
void bulletExplodeRemoteMine(Bullet *b) {
    void *owner = 0;
    if (b->unk104 == 1 && b->unk108 >= 0) owner = players[b->unk108].prop;
    else if (b->unk104 == 2 && b->unk108 >= 0) owner = chrinfo[b->unk108].prop;
    soundStart(98 + newrnd() % 6, b->pos);
    particleNewExplosion(0, 0, b->pos, b->type, b->pos, b->dir, owner, 0);
    particleNewSmoke(0, b->pos);
    decalNewDecal(b->type, b->room, 0, b->pos, 0);
    bulletFree(b);
}
void ricochetsfx(int type, float *pos) {
    int *sounds = ricochetsoundarrays[type];
    unsigned int len = 0;
    while (sounds[len] != 0) {
        len++;
    }
    soundDelayStartEx(sounds[newrnd() % len], pos, type ? 5 : 15, 0);
}
__asm__(".include \"asm/fn/bulletTick.s\"");
void bulletGfx(void) {
    int i;
    for (i = 0; i < 20; i++) {
    }
}

void bulletEnd(void) {
}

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
Bullet *bulletGetClosest(float *pos, float *distance) {
    Bullet *closest;
#ifdef VERSION_US_2_0
    extern const float bulletMaxDistance[];
    float best = bulletMaxDistance[0];
#else
    float best = 3.402823466e38f;
#endif
    register int i asm("$7");
    float d[3];
    closest = 0;
    for (i = 0; i < 20; i++) {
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
            __asm__("" : : "r"(i));
            break;
        }
    }
#ifdef VERSION_US_1_1
    *distance = sqrtf(best);
#else
    if (closest) *distance = sqrtf(best);
#endif
    return closest;
}
void bulletProcessGlasshits(Bullet *b, void *param1) {
    float f = b->f80;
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
        b->unk152 = 0;
    }
    if (b->unk108 >= 0 && b->unk104 == 1 && b->owner != 0) {
        StatsAdd(32, b->owner->chr[0], 1.0f);
    }
    bgProcessGlasshits(b->type, param1, f, b->v84);
}
void bulletMakeAttachedMinesInvisible(void *prop) {
    int i;
    for (i = 20; i < 50; i++) {
        Bullet *b = &bullets[i];
        if (b->type != 0) {
            if (b->attachprop == prop) {
                if (b->ob96 != 0) {
                    b->ob96->flags &= ~1U;
                }
                if (b->ob140 != 0) {
                    b->ob140->flags &= ~1U;
                }
                if (b->ob144 != 0) {
                    b->ob144->flags &= ~1U;
                }
            } else {
                if (b->ob96 != 0) {
                    b->ob96->flags |= 1U;
                }
                if (b->ob140 != 0) {
                    b->ob140->flags |= 1U;
                }
                if (b->ob144 != 0) {
                    b->ob144->flags |= 1U;
                }
            }
        }
    }
}

__asm__("	.pushsection .text,\"ax\",@progbits
	.p2align 3
	.popsection
");
