#ifndef MM_MAIN_LAYOUT_H
#define MM_MAIN_LAYOUT_H

typedef unsigned char u8;

typedef unsigned int u32;

typedef struct { u8 dir, x, z, level, width; } TileDoor;

typedef struct {
    int w;
    int h;
    int numlevels;
    u8 *cells[4];
    int count;
    TileDoor doors[16];
    void *rot;
} MmTileDef;

typedef struct MmObj {
    int unk0;
    u32 flags;
    int unk8;
    int x;
    int z;
    int level;
    int dir;
    u8 type, phase, pad[2];
    int light;
    MmTileDef *defs[4];
    void *items;
    struct MmObj *next;
} MmObj;

typedef struct {
    u8 pad0[28];
    u8 r;
    u8 g;
    u8 pad1e[2];
    int light;
} MmTileLight;

typedef struct {
    u8 pad[12];
    int flags;
    int pad10;
    void *page;
    int pad18[2];
    int mouse_x;
    int mouse_y;
    void (*cursor)(void);
} MmMainFront;

#endif
