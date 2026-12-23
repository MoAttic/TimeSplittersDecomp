#ifndef MM_TYPES_H
#define MM_TYPES_H

#include "types.h"

typedef struct { u8 dir, x, z, level, width; } TileDoor;

typedef struct { int type, pad[2]; float xyz[3]; int other; } TilePad;

typedef struct { int unused, count, extra; TilePad pads[0]; } PadBlock;

#ifdef VERSION_US_1_1
typedef struct { char *name; u8 type, pad[3]; } LightType;
#else
typedef struct { short name; u8 type, pad; } LightType;
#endif

#endif
