#ifndef MOVE_LAYOUT_H
#define MOVE_LAYOUT_H

typedef struct {
    u8 pad0[292];
    u16 numfloors;
} RoomDef;

typedef struct {
    u8 pad0[32];
    RoomDef *def;
} BgRoom;

typedef struct {
    int pad[1125], blocked;
    float floor;
    int room;
    void *prop;
    int pad2[5], hit, part;
    int pad3[20];
} SlideChr;

typedef struct {
    u16 qwc;
    u8 pad2, id;
    u32 *next;
    u32 pad[2];
} MoveTag;

#endif
