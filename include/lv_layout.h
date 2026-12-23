#ifndef LV_LAYOUT_H
#define LV_LAYOUT_H

#include "types.h"

typedef struct {
    int pad0[2];
    u16 tune;
    u16 lock;
} MmFileInfo;

typedef struct {
    int playernum;
    int x1;
    int y1;
    int x2;
    int y2;
    char pad14[276];
    int state;
    char pad12c[84];
    struct LvProp *prop;
    char pad184[1376];
    u32 *matrix;
} LvPlayer;

typedef struct {
    int pad[4];
    u32 flags;
} LvAttachment;

typedef struct {
    char pad[332];
    LvAttachment *right;
    char pad150[104];
    LvAttachment *left;
    char pad1bc[40];
    LvAttachment *extra;
} LvCharacter;

struct LvProp {
    char pad[352];
    LvCharacter *character;
};

typedef struct {
    u16 qwc;
    u8 pad, id;
    void *next;
    int reserved[2];
} LvTag;

#ifdef VERSION_US_1_1
typedef struct {
    int pad[5];
    int tex;
} LvTexture;

typedef struct {
    int pad[2];
    int centrex;
    int reserved[3];
    int bottom, centrey;
    int rest[16];
} LvWindow;

extern LvWindow lvWindow __asm__("window");
#endif

typedef struct {
    float coords[3];
} LvSoundPosition;

#endif
