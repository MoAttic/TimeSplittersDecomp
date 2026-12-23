#ifndef SOUND_LAYOUT_H
#define SOUND_LAYOUT_H

#include "types.h"

typedef struct {
    int pad0[4];
    u32 data;
    u32 size;
} SoundPreloadFile;

typedef struct {
    int pad0;
    u32 file;
    u16 attack, decay, sustainRate, sustainLevel, release, pitch, rangeScale;
    u16 flags;
    u32 bufOffset;
    u32 data;
    u32 size;
} SoundEntry;

typedef struct {
    u8 pad[152];
    float pos[3];
    u8 pad164[1600];
    float (*view)[4];
    u8 pad1768[52];
} SoundPlayer;

typedef struct {
	int pad0;
	u32 file;
	u16 attack, decay, sustainRate, sustainLevel, release, pitch, rangeScale;
	u16 flags;
	u32 bufOffset;
	void * data;
	int size;
} SoundSlot;

#endif
