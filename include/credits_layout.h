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

#endif
