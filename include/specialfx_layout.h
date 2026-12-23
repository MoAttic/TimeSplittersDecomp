#ifndef SPECIALFX_LAYOUT_H
#define SPECIALFX_LAYOUT_H

typedef struct SpecialFxProp {
    unsigned char pad0[8];
    int type;
    unsigned char pad0c[20];
    void *inst;
    unsigned char pad24[12];
    float pos[3];
    unsigned char pad3c[12];
    float pitch;
    unsigned char pad4c[276];
    float *data;
    unsigned char pad164[180];
    struct SpecialFxProp *child;
} SpecialFxProp;

typedef struct {
    unsigned char pad[20];
    int texnum;
} SpecialFxTexture;

typedef struct {
    int pad[6], count;
    unsigned char rest[928 - 28];
    float matrix[16], pos[100][3], colour[100], spin[100];
} FxManual;

typedef struct {
    int type;
    int direction;
    int owner;
    float pos[3];
    float dir[3];
    float vel[3];
    float time;
    float rnd;
    SpecialFxProp *props[4];
    void *particles[2];
    float velocity[3];
} SpecialFxGroup;

typedef struct {
    int type;
    int phase, locked;
    SpecialFxProp *prop;
    float time;
    int detached, special, colour;
} SpawnFxGroup;

typedef struct {
    float x, y, z;
} SpecialFxVector;

typedef struct { unsigned short qwc; unsigned char pad, id; void *addr; int rest[2]; } FxTag;

typedef struct { int pad[8]; void *kick; int end; } FxTexture;

typedef struct { int pad; FxTexture *tex; } FxBuffer;

typedef struct {
    unsigned char pad[260];
    float fov;
    unsigned char rest[1496];
    void *projection;
    void *viewMatrix;
} SpecialFxPlayer;

typedef struct {
    int pad[6], team;
    char rest[2992];
    SpecialFxProp *prop;
} SpawnChr;

typedef struct {
    int pad[18];
    int mode, reserved, flags;
} SpecialfxGameParms;

#endif
