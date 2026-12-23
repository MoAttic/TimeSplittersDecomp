#ifndef SPECIAL_LAYOUT_H
#define SPECIAL_LAYOUT_H

typedef struct {
    int numparts;
    unsigned char pad4[8];
    int *texture;
} SpecialObModel;

typedef struct {
    SpecialObModel *model;
    float *mtx;
    unsigned char pad8[284];
    unsigned short flags;
} SpecialOb;

typedef struct {
    unsigned char pad0[4];
    int id;
    unsigned char pad8[4];
    int room;
    unsigned int flags;
    unsigned char pad14[12];
    SpecialOb *ob;
    float baseX;
    float baseY;
    float baseZ;
    float x;
    float y;
    float z;
    unsigned char pad3c[12];
    float rx;
    float ry;
    unsigned char pad50[8];
    float rz;
    unsigned char pad5c[48];
    int mode;
    unsigned char pad90[208];
    int *data;
} SpecialProp;

typedef struct {
    unsigned char pad[12];
    int start, count, marker;
} WaterGroup;

typedef struct {
    unsigned char pad[8];
    WaterGroup *groups[2];
    unsigned char pad10[8];
    float (*vertices)[3];
    unsigned char pad1c[20];
    float (*alternate)[3];
    unsigned char pad34[28];
} WaterPart;

typedef struct {
    unsigned char pad0[20];
    int texture;
} WaterPreloadTexture;

typedef struct {
    unsigned char pad0[6];
    signed char count;
    unsigned char pad7[41];
    const float (*positions)[3];
    const float (*vertices)[4];
    const unsigned int *colors;
    unsigned char pad3c[20];
} SpecialModelPart;

typedef struct {
    int pad0[2];
    float angle[3];
    float velocity[3];
} SwingData;

typedef struct {
    unsigned char pad0[52];
    const float (*vertices)[4];
    unsigned char pad38[24];
} Spaceship1Part;

typedef struct {
    unsigned char pad0[2716];
    int state;
    unsigned char pad2720[300];
    SpecialProp *prop;
    unsigned char pad3024[1600];
} HologramChr;

typedef struct {
    unsigned char pad0[44];
    float time;
    unsigned char pad30[12];
    float target[3];
    int moving;
} LiftData;

typedef struct {
    unsigned char pad0[44];
    float scale;
    unsigned char pad30[4];
    float topA;
    float topB;
    unsigned char pad3c[16];
    float redLow;
    float greenLow;
    float blueLow;
    float redHigh;
    float greenHigh;
    float blueHigh;
} PlanetSpawnData;

typedef void SpecialDamageFunc(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction);

typedef struct {
    float values[3];
} WaterParameters;

typedef struct {
    int texture;
    int flags;
    int width;
    int height;
} WaterTextureInfo;

typedef struct {
    float x, y, z;
} SwingVector;

#endif
