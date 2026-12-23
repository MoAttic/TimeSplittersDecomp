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

typedef struct {
    u32 pad0;
    TexBufEntry *entries;
} TexBuf;

typedef struct { u32 w[12]; } ClipTagVif;

typedef struct { u32 w[20]; } BlendVif;

typedef struct {
    unsigned long lo : 32;
    unsigned long FBMSK : 32;
} DlGsFrame;

#endif
