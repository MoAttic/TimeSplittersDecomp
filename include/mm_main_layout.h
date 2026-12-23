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

typedef unsigned short u16;

typedef struct { u8 pad[34]; short cursorx; short pad24; short cursory; } MmLassoFront;

typedef char *HelpText;

typedef struct { int edge[4]; } MmMargins;

typedef struct MmItemN {
    u16 unk0;
    u16 type;
    struct MmItemN *next;
} MmItemN;

typedef struct { int type, pad[2]; float xyz[3]; int other; } TilePad;

typedef struct { int unused, count, extra; TilePad pads[0]; } PadBlock;

typedef struct { int tag, size; } MapChunk;

typedef struct { int unused, count; u16 tileset, tune; char name[32], desc[128]; } MapHeader;

typedef struct { int type, unk4; u16 unk8, count; u32 light; u8 r,g,pad[2]; int x, level, z, dir; } MapTile;

typedef struct { short id; u16 type; } MapItem;

#endif
