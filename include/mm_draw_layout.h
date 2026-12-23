#ifndef MM_DRAW_LAYOUT_H
#define MM_DRAW_LAYOUT_H

typedef unsigned char u8;

typedef unsigned short u16;

typedef short s16;

typedef struct {
    int unk00[5];
    int numpages;
    int unk18[2];
    s16 unk20;
    s16 cursorx;
    s16 unk24;
    s16 cursory;
} MmDrawFront;

typedef struct { u8 dir, x, z, level, width; } TileDoor;

typedef struct {
    int w, h, nlevels;
    u8 *rows[4];
    int count;
    TileDoor doors[16];
    void *rot;
} FbTile;

typedef struct Item {
    u16 type, id;
    struct Item *next;
} Item;

typedef struct FbObj {
    int type;
    int flags, unk8;
    int x, z;
    int level;
    int rot;
    int unk1c[2];
    FbTile *tiles[4];
    Item *items;
    struct FbObj *next;
} FbObj;

typedef struct {
    u8 type;
    u8 phase;
} MmLightInfo;

typedef unsigned int u32;

typedef long long s64;

typedef struct {
    int x0, x1, xc, w, hw;
    int y0, y1, yc, h, hh;
} MmWindow;

typedef struct { int type, pad[2]; float xyz[3]; int other; } TilePad;

typedef struct { int unused, count, extra; TilePad pads[0]; } PadBlock;

#ifdef VERSION_US_1_1
typedef struct { char *name; u8 type, pad[3]; } LightType;
#else
typedef struct { s16 name; u8 type, pad; } LightType;
#endif

#endif
