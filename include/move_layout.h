#ifndef MOVE_LAYOUT_H
#define MOVE_LAYOUT_H

typedef struct {
    unsigned char pad0[292];
    unsigned short numfloors;
} RoomDef;

typedef struct {
    unsigned char pad0[32];
    RoomDef *def;
} RoomRef;

typedef struct {
    int pad[1125], blocked;
    float floor;
    int room;
    void *prop;
    int pad2[5], hit, part;
    int pad3[20];
} SlideChr;

typedef struct {
    unsigned short qwc;
    unsigned char pad2, id;
    unsigned int *next;
    unsigned int pad[2];
} MoveTag;

typedef struct {
    float x, y, z;
} FloorVert;

typedef struct {
    unsigned int nverts;
    unsigned short mask;
    unsigned short flags;
    FloorVert verts[1];
} Floor;

#endif
