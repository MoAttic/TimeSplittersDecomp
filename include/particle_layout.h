#ifndef PARTICLE_LAYOUT_H
#define PARTICLE_LAYOUT_H

typedef struct ParticleList {
    unsigned char pad0[8];
    unsigned int flags;
    unsigned char padc[16];
    float x, y, z;
    unsigned char pad28[4];
    int rate;
    int viewmask;
    float fade;
    unsigned char pad38[12];
    struct ParticleList *next;
} ParticleList;

typedef struct {
    unsigned char pad0[12];
    float radius;
    unsigned char pad10[12];
    float pos[3];
    unsigned char pad28[932 - 40];
    int param6;
    float vec936[3];
    float vec948[3];
    int param9;
    int param4;
} ParticleExp;

typedef struct PRGroup {
    int type;
    unsigned char pad4[52];
    int unk38;
    int unk3c;
    struct PRGroup *prev;
    struct PRGroup *next;
    unsigned char pad48[6048 - 72];
} PRGroup;

typedef struct {
    char *name;
    int pad4[2];
    int tex;
} PRTex;

typedef struct {
    int pad0[5];
    int tex;
} PRTexName;

typedef struct PFree {
    int type;
    unsigned char pad4[16];
    struct PFree **owner;
    unsigned char pad18[36];
    struct PFree *link;
    struct PFree *prev;
    struct PFree *next;
} PFree;

typedef struct PGet {
    int type;
    unsigned char pad4[16];
    int unk14;
    unsigned char pad18[24];
    int unk30;
    unsigned char pad34[4];
    int busy;
    struct PGet *child;
    struct PGet *prev;
    struct PGet *next;
} PGet;

typedef struct {
    int pad0;
    int unk04;
    int unk08;
    float unk0c;
    float unk10;
    int unk14;
    int unk18;
    float origin[3];
    float groundHeight;
    int unk2c;
    int unk30;
    float unk34;
    unsigned char pad38[928 - 0x38];
    float pos[3];
    float vec[3];
} PGroup;

typedef struct {
    int pad0, unk04, unk08;
    float unk0c, unk10;
    int unk14, unk18;
    float origin[3], groundHeight;
    int unk2c, unk30;
    float unk34;
    unsigned char pad38[16], rooms[928 - 72];
    float pos[3], velocity[50][3];
} Spark;

typedef struct {
    int pad0, unk04, unk08;
    float unk0c, unk10;
    int unk14, unk18;
    float origin[3], groundHeight;
    int unk2c, unk30;
    float unk34;
    unsigned char pad38[16], rooms[928 - 72];
    int type;
    float pos[3], velocity[30][3];
} SpriteSpark;

#ifdef VERSION_US_1_1
#define EXPLOSION_PARTICLES 70
#else
#define EXPLOSION_PARTICLES 69
#endif

typedef struct {
    int pad, type, flags;
    float time, lifetime;
    int owner, count;
    float origin[3], floor;
    int rate, mask;
    float fade;
    int pad38[4], rooms[214];
    int kind, source;
    float a[3], b[3];
    int arg, *target;
    float pos[EXPLOSION_PARTICLES][3], scale[EXPLOSION_PARTICLES];
} ExplosionGroup;

typedef struct {
    int pad0, unk04, unk08;
    float unk0c, unk10;
    int unk14, unk18;
    float origin[3], groundHeight;
    int unk2c, unk30;
    float unk34;
    unsigned char pad38[16], rooms[928 - 72];
    float pos[3], pad[2], angle[20];
} Smoke;

typedef struct {
    int pad0, unk04, unk08;
    float unk0c, unk10;
    int unk14, unk18;
    float origin[3], groundHeight;
    int unk2c, unk30;
    float unk34;
    unsigned char pad[928 - 56];
    int type;
    float pos[3], dir[3], angle[20];
} Pulse;

typedef struct {
    int texture, blend;
    int count;
    float lifetime;
    int pad10[2];
    float fadeIn, duration;
    unsigned int colour;
    float spread;
    float size, growthX, growthY;
    float gravity;
    float velocity[3], variation[3];
    float trailOffset[3];
    int pad5c[2];
    float fade;
} ParticleInfo;

typedef struct {
    int pad, type, flags;
    float time, lifetime;
    int owner, count;
    float origin[3], floor;
    int rate, mask;
    float fade;
    unsigned char pad38[928 - 56];
    float pos[100][4];
    float velocity[100][3], offset[100];
} BurstGroup;

typedef struct GlassGroup {
    int type, index, flags;
    float age, life;
    int owner, state;
    float origin[3], floor;
    int rate, mask;
    float fade;
    int pad38;
    struct GlassGroup *next;
    unsigned char pad40[8], rooms[928 - 72];
    float matrix[80][16];
} GlassGroup;

typedef struct {
    int pad, type, flags;
    float time, lifetime;
    int owner, count;
    float origin[3], floor;
    int rate;
    unsigned char pad30[928 - 48];
    float pos[100][3];
    float offset[100];
    float velocity[100][3];
    float last;
} TrailGroup;

typedef struct {
    int pad[13];
    float gravity;
    int pad38[9];
    float friction, bounce;
    int pad64;
} BurstInfo;

typedef struct {
    int pad, type, flags;
    float time, lifetime;
    int owner, count;
    float origin[3], floor;
    int rate;
    unsigned char pad30[928 - 48];
    float cursor;
    float pos[100][3], velocity[100][3];
    float start[100], offset[100];
} StreamGroup;

typedef struct {
    int type, index;
    int flags;
    float age, life;
    unsigned char pad14[28];
    unsigned int viewmask;
    float delay;
    unsigned char pad38[16];
    int rooms[(928 - 72) / 4];
    union {
        struct { int type; float pos[3], vel[3], angle[20]; } pulse;
        struct { int kind; } explosion;
        struct { float pos[3], vel[3]; } tracer;
        unsigned char storage[6048 - 928];
    } data;
} TickGroup;

typedef struct {
    char *name;
    int w, h, tex;
} ParticleTex;

typedef struct {
    int unk0;
    int child;
    int unk8;
    int max;
} PTypeInfo;

typedef struct { int colour; float radius; } ExplosionDef;

typedef struct {
    unsigned int colour[80][4];
    float velocity[80][3], rotation[80][3], spin[80][3];
    float age[80];
    int texture, pad, count, program;
} GlassData;

typedef struct { float v[80][4][4]; } GlassQuads;

typedef struct { unsigned short qwc; unsigned char pad, id; void *next; unsigned int rest[2]; } DmaTag;

typedef struct {
    int pad, type, flags;
    float age, lifetime;
    int owner, count;
    unsigned char rest[928 - 28];
    float matrix[16], pos[100][3], colour[100], spin[100];
} ManualGroup;

typedef struct { int pad[8]; void *kick; int end; } GlassTexture;

typedef struct {
    int index, pad[64];
    float fov;
    unsigned char pad108[1760 - 264];
    float *view, *projection;
} ParticlePlayer;

#endif
