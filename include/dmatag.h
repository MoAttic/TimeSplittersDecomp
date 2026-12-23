#ifndef DMATAG_H
#define DMATAG_H

#include "types.h"

typedef struct {
    u16 qwc;
    u8 pad2;
    u8 id;
    u32 next;
    u32 pad8[2];
} DmaTag;

typedef struct {
    u16 qwc;
    u8 pad2;
    u8 id;
    void *next;
    u32 pad8[2];
} DmaTagPtr;

#endif
