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

#endif
