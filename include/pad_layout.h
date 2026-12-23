#ifndef PAD_LAYOUT_H
#define PAD_LAYOUT_H

typedef struct {
    unsigned char pad0[72];
    int gametype;
} PadGameParms;

typedef struct {
    unsigned char pad0[832];
    float pos[3];
    float dir[3];
} PadPlayer;

typedef struct {
    int pad[4];
    void *data;
    int size;
} PadPreload;

typedef struct {
    int id;
    float x, y, z;
    int rot;
    unsigned short seal;
} PadTile;

typedef struct { int x0, x1, xc, w, hw, y0; } PiWindow;

#endif
