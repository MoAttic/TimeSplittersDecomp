#ifndef MM_MAIN_LAYOUT_H
#define MM_MAIN_LAYOUT_H

#include "mm_types.h"

#include "types.h"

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
    int kind;
    u32 flags;
    int cost;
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

typedef struct { u8 pad[34]; short cursorx; short pad24; short cursory; } MmLassoFront;

typedef char *HelpText;

typedef struct { int edge[4]; } MmMargins;

typedef struct MmItemN {
    u16 typeId;
    u16 type;
    struct MmItemN *next;
} MmItemN;

typedef struct { int tag, size; } MapChunk;

typedef struct { int unused, count; u16 tileset, tune; char name[32], desc[128]; } MapHeader;

typedef struct { int type, packed; u16 seals, count; u32 light; u8 r,g,pad[2]; int x, level, z, dir; } MapTile;

typedef struct { short id; u16 type; } MapItem;

#endif
