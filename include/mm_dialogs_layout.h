#ifndef MM_DIALOGS_LAYOUT_H
#define MM_DIALOGS_LAYOUT_H

typedef struct {
    int pad0;
    int pages;
    int pad8;
    int joyflags;
    int pad10;
    int numpages;
    int pad18[2];
    int mouse_x;
    int mouse_y;
} DialogFrontState;

typedef struct {
    unsigned char pad0[32];
    void **slot;
} MmPadIcon;

typedef struct {
    int pad[4];
    unsigned int flags;
    int pad14[3];
    unsigned short *inst;
    int pad24[3];
    float pos[3];
    int pad3c[4];
    float rot;
    int pad50[15];
    int active;
} ZoomProp;

typedef struct {
    unsigned char pad[1760];
    float (*projection)[4];
    float (*view)[4];
} ZoomPlayer;

#endif
