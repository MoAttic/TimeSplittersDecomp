#ifndef TEXBUF_H
#define TEXBUF_H

#include "types.h"

typedef struct {
    u32 pad[8];
    void *kick;
    u32 pad24;
} TexBufEntry;

typedef struct {
    u32 pad0;
    TexBufEntry *entries;
} TexBuf;

#endif
