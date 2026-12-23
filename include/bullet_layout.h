#ifndef BULLET_LAYOUT_H
#define BULLET_LAYOUT_H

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
    int ownerKind;
    int ownerIndex;
    int smokeId;
    int sparkId;
    int state;
    int pad7c;
    float axis[3];
    BulletOb *ob140;
    BulletOb *ob144;
    float floorY;
    int glassHit;
    int pad9c;
    float v160[3];
    float v172[3];
    void *hitprop;
    int hitres;
    int hitInstA;
    int hitInstB;
    int hitInstC;
    int *trailEmitter;
    int *glowEmitter;
    int pad212, first;
    BulletOwnerProp *owner;
    void *attachprop;
    int padE4[7], sound, pad104[4];
} Bullet;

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

#endif
