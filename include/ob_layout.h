#ifndef OB_LAYOUT_H
#define OB_LAYOUT_H

typedef struct {
    unsigned char pad[152];
} ObBgLight;

typedef struct {
    int (*packets)[4];
    float (*xyz)[3];
} ObGeometry;

typedef struct {
    int pad0[4];
    unsigned int flags;
} OgProp;

typedef struct {
    signed char unk0;
    signed char matrix;
    signed char parent;
    signed char child;
    signed char next;
    unsigned char pad5;
    signed char numlights;
    unsigned char pad7[1];
    int *chunks[2];
    ObBgLight *lights;
    ObGeometry geometry0;
    unsigned char pad1c[16];
    ObGeometry geometry1;
    unsigned char pad34[28];
} ObPart;

typedef struct {
    int offset;
    int pad[2];
    unsigned int flags;
} ObTexInfo;

typedef struct {
    int pad[3], id;
    unsigned char pad10[532];
    unsigned int explosion;
    float pos[3];
} ObLightOwner;

typedef struct {
    int unk0;
    unsigned char pad4[20];
    int unk18;
    int unk1c;
} ObInstDel;

typedef struct {
    unsigned char pad0[12];
    void *texlist;
    unsigned char pad10[20];
    int unk24;
    int buf;
} ObTex;

typedef struct {
    unsigned char pad0[16];
    int *data;
} ObPreloadInfo;

typedef struct {
    unsigned char pad0[36];
    int preloaded;
} ObPreloadTail;

typedef struct {
    unsigned char pad[292];
    unsigned short flags;
} ObFlashState;

typedef struct {
    unsigned char pad[32];
    ObFlashState *state;
} ObFlash;

typedef struct {
    unsigned char pad[12];
    ObFlash *flash;
    float pos[3];
    unsigned char pad1c[164];
} ObHand;

typedef struct {
    unsigned char pad[228];
    float velocity[3];
    unsigned char padf0[168];
    ObHand hand[2];
    unsigned char pad318[980];
    float *viewMatrix;
    unsigned char pad6ec[44];
} ObPlayer;

typedef struct {
    int pad[3];
    float colour[3], pos[3];
} ObBullet;

#endif
