#ifndef DL_LAYOUT_H
#define DL_LAYOUT_H

typedef unsigned char u8;

typedef unsigned short u16;

typedef unsigned int u32;

typedef struct {
    u16 qwc;
    u8 pad2;
    u8 id;
    u32 next;
    u32 pad8[2];
} DmaTag;

typedef struct {
    u32 pad[8];
    void *kick;
    u32 pad24;
} TexBufEntry;

#endif
