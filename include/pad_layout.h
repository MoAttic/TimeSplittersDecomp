#ifndef PAD_LAYOUT_H
#define PAD_LAYOUT_H

typedef struct {
    u8 pad0[72];
    int gametype;
} PadGameParms;

typedef struct {
    u8 pad0[832];
    float pos[3];
    float dir[3];
} PadPlayer;

typedef struct {
    int pad[4];
    void *data;
    int size;
} PadPreload;

#endif
