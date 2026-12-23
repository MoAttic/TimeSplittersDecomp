#ifndef MM_DRAW_LAYOUT_H
#define MM_DRAW_LAYOUT_H

#include "mm_types.h"

#include "types.h"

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

typedef long long s64;

typedef struct {
    int x0, x1, xc, w, hw;
    int y0, y1, yc, h, hh;
} MmWindow;

#endif
