#ifndef ANIM_LAYOUT_H
#define ANIM_LAYOUT_H

typedef struct {
    int kind[3];
    int mode;
} AnimCurUnk58;

typedef struct {
    unsigned char pad0[88];
    AnimCurUnk58 *info;
    int pad5c;
    int slot1;
    unsigned char pad64[40];
    float speed;
    unsigned char pad90[8];
    int complete0;
    int reserved9c;
    int flag;
    unsigned char padA4[52];
    int complete1;
} CurAnim;

typedef struct {
    int pad0[2];
    int locked;
} AnimChrSub;

typedef struct AnimChr {
    unsigned char pad0[32];
    CurAnim *cur;
    unsigned char pad24[308];
    int slotBank;
    int reserved15c;
    AnimChrSub *sub;
} AnimChr;

typedef struct {
    unsigned char pad0[8];
    int kind;
} AnimUpdateChr;

typedef struct {
    int kind;
    int id;
    int type;
    unsigned char padc[340];
    AnimUpdateChr *chr;
} AnimUpdateProp;

typedef struct {
    int kind;
    int numparts;
} AnimUpdateModel;

typedef struct {
    AnimUpdateModel *model;
    float (*mtx)[16];
    unsigned char pad8[88];
    int state;
    unsigned char pad64[144];
    AnimUpdateProp *prop;
} AnimUpdateOb;

typedef struct {
    int numparts;
} CalModel;

typedef struct {
    int anim;
    float frame;
    float pos[3], prev[3], delta[3], speed;
    int pad[2], complete;
} PropState;

typedef struct {
    void *model;
    union { float (*mtx)[4]; float (*parts)[16]; } u;
    unsigned char pad8[88];
    PropState state;
    unsigned char pad9c[88];
    struct { int pad[4]; unsigned int flags; } *prop;
} PropOb;

typedef struct {
    int tag;
    int type;
    int kind;
    int n;
    int x16;
    float *data;
    int pad18[2];
} EadTrack;

typedef struct {
    signed char type;
    signed char mtxidx;
    signed char pad2;
    signed char child;
    signed char next;
    signed char pad5[75];
} CalPart;

typedef struct {
    float (*mtx)[16];
} CalDoubleAlt;

typedef struct {
    CalModel *model;
    union {
        float (*mtx)[16];
        float *f;
    } u;
    unsigned char pad8[80];
    CalDoubleAlt *alt;
} CalDoubleOb;

typedef struct {
    int anim;
    float frame, pos[3], prev[3], x, y, z, speed, pad, time;
    int done, side;
} AnimSlot;

typedef struct {
    unsigned char pad[88];
    AnimCurUnk58 *model;
    int pad92;
    AnimSlot a, b;
    float blend, reserved228, weight;
    int flag;
} AnimObject;

typedef struct {
    int id;
    short type, head;
    int mode;
    unsigned char pad[2828];
    float scale;
    unsigned char pad2[124];
    float turn;
    float angle;
} AnimActor;

typedef struct {
    int pad[8];
    AnimObject *ob;
    int pad2[3];
    float pos[3], pad3[5], angle;
    int pad4[65], variant, pad5;
    AnimActor *actor;
} AnimProp;

typedef struct {
    int pad0;
    float *bones;
    int pad8;
    int mode;
} EadSkel;

typedef struct {
    unsigned char pad0[88];
    EadSkel *skel;
    unsigned char pad5c[4];
    int anim;
} EadModel;

typedef struct {
    int tag;
    int type;
    int kind;
    int n;
    int x16;
    float *data;
    int pad18[2];
} EarTrack;

typedef struct {
    unsigned char pad0[12];
    int mode;
} EarSkel;

typedef struct {
    unsigned char pad0[88];
    EarSkel *skel;
    unsigned char pad5c[4];
    int anim;
} EarModel;

typedef struct {
    unsigned char pad0[2840];
    float scale;
} EarChr;

typedef struct {
    unsigned char pad0[32];
    EarModel *model;
    unsigned char pad24[352 - 36];
    EarChr *chr;
} EarOb;

typedef struct {
    unsigned char pad[200];
    float hitReactTime;
} AnimHitReact;

typedef struct {
    unsigned char pad0[16];
    int boneA;
    int boneB;
} AhuSub;

typedef struct {
    unsigned char pad0[92];
    AhuSub *sub;
} AhuCur;

typedef struct {
    unsigned char pad0[32];
    AhuCur *cur;
    unsigned char pad24[164];
    float time;
    unsigned char padcc[4];
    float mtx0[4][4];
    float mtx1[4][4];
    int bone0;
    int bone1;
} AhuOb;

typedef struct {
    int tag;
    int frameCount;
    int kind;
    int prop;
} AnimEntry;

typedef struct {
    CalModel *model;
} CalOb;

typedef struct {
    void *p0;
    void *p4;
    int flag;
    int idx;
    int arg;
} Skeleton;

#endif
