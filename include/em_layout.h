#ifndef EM_LAYOUT_H
#define EM_LAYOUT_H

typedef unsigned char u8;

typedef struct {
    u8 pad0[36];
    u8 flags;
} EmTex;

typedef unsigned short u16;

typedef unsigned int u32;

typedef struct {
    int width, height;
    u32 mask;
    u8 order[32];
} TexSize;

typedef struct {
    u32 used;
    int flags;
    TexSize *layout;
} TexPage;

typedef struct {
    void *entries;
    void *texs;
    TexPage map[512];
    u8 flags[512];
    int nextid;
    int start;
    int count;
    int maxtex;
} TexBuf;

typedef unsigned long long EmWord;

typedef struct {
    u16 width, height;
    u32 stride;
    int clampS, clampT;
    u32 address;
    u8 *pixels;
    u32 palette;
    void *colors;
    u32 *commands;
    u8 flags, levels;
    u16 pad;
} EmImage;

#endif
