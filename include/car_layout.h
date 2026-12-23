#ifndef CAR_LAYOUT_H
#define CAR_LAYOUT_H

typedef unsigned char u8;

typedef unsigned short u16;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    u8 pad1c[0x34 - 0x1c];
    float rotation[3];
    u8 pad40[0x50 - 0x40];
    float f50;
    float f54;
    float f58;
    float f5c;
    float turn;
    int unk64;
    float f68;
    int unk6c;
} CarData;

typedef struct {
    int n;
    int count;
} CarModel;

typedef struct {
    CarModel *model;
    float (*mtx)[4][4];
    u8 pad8[292 - 8];
    u16 flags;
} CarObInst;

typedef struct {
    int pad0;
    int id;
    int pad8;
    int health;
    int flags;
    int unk14[3];
    CarObInst *obinst;
    int unk24[3];
    float pos[3];
    int unk3c[73];
    CarData *cardata;
    int unk164[11];
    void (*damage_fn)(void *, ...);
    int unk194[26];
    float bb_min_x;
    float unk200;
    float bb_min_z;
} Prop;

typedef struct {
    int type;
    float pos[3];
    float angle;
    float radius;
    unsigned char pad18[20];
} PathNode;

typedef struct {
    int type;
    float pos[3];
    float angle;
    float radius;
    unsigned char pad18[4];
    float pitch;
    float yaw;
    float roll;
    float turn;
} PathRelNode;

typedef struct {
    int type;
    float pos[3];
    float param10;
    float param14;
    float param18;
    float param1c;
    float param20;
    float param24;
    float param28;
} CarNode;

typedef struct {
    int unk0;
    CarNode *first;
    int unk8;
    CarNode *node;
    u8 pad10[0x1c - 0x10];
    float target[3];
    float last[3];
    float f34;
    float f38;
    float f3c;
    float f40;
    float f44;
    float f48;
    float f4c;
    float f50;
    int unk54;
} CarPathData;

typedef struct {
    float p0[3];
    float p1[3];
} CarPair;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    CarPair *a;
    CarPair *b;
    u8 pad18[0x34 - 0x18];
    float rot[3];
    u8 pad40[0x44 - 0x40];
    float speed;
    u8 pad48[0x50 - 0x48];
    float height;
    int frames;
    u8 pad58[0x60 - 0x58];
    float turn;
    int pad;
    float rotor;
    int sound;
} CarTickData;

typedef unsigned int u32;

typedef struct {
    u8 pad0[72];
    float *pos;
    u8 pad4c[80 - 76];
} CarPart;

typedef float (*CarMtxPtr)[4];

typedef struct {
    float x, y, z;
} VehicleVector;

#endif
