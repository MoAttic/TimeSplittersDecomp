#ifndef CREDITS_LAYOUT_H
#define CREDITS_LAYOUT_H

typedef struct { float s, t, q, pad; } CreditST;

typedef struct TunnelData {
    float xyzw[3][12][4][4];
    CreditST st[3][12][4];
    unsigned int col[3][12][4];
    struct TunnelData *next;
    int section;
    unsigned char pad2[8];
} TunnelData;

typedef struct { int unk0; int unk4; int unk8; int type; int id; float wait; float time; } CreditsTextEntry;

typedef struct {
    float pos[3];
    union {
        int data[9];
        struct { int red, green, blue; } rgb[3];
    } channels;
} TunnelPoint;

typedef struct { int x0, x1, xc, w, hw; int y0, y1, yc, h, hh; int sx0, sx1, sxc, sw, shw; int sy0, sy1, syc, sh, shh; float xscale, yscale; int xwide, ywide; } Window;

typedef struct { unsigned char pad0[20]; int texnum; } CreditsPreloadTex;

#ifndef VERSION_US_1_1
typedef struct { int unk0; int unk4; int unk8; int type; short id; short pad12; float wait; float time; } LocalizedCreditsTextEntry;
#endif

typedef struct { unsigned short qwc; unsigned char pad, id; void *addr; int rest[2]; } CreditTag;

typedef struct { int pad[8]; void *kick; int end; } CreditTexture;

typedef struct { int pad; CreditTexture *tex; } CreditBuffer;

#endif
