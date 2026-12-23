#ifndef DL_LAYOUT_H
#define DL_LAYOUT_H

#include "texbuf.h"

#include "dmatag.h"

#include "types.h"

typedef struct { u32 w[12]; } ClipTagVif;

typedef struct { u32 w[20]; } BlendVif;

typedef struct {
    unsigned long lo : 32;
    unsigned long FBMSK : 32;
} DlGsFrame;

#endif
