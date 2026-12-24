#ifndef SOUND_LAYOUT_H
#define SOUND_LAYOUT_H

#include "types.h"
#include "preload_layout.h"

/**
 * The preload record of a sound file, returned by preloadGetFile; soundResetAfter copies arg, the loaded file data, and
 * loaded, its size, into the sound table.
 */
typedef Preload SoundPreloadFile;

/**
 * One entry of the static sound table as playback uses it: file, envelope, pitch, volume, flags and where the sample is
 * in sound memory.
 * @behavior Alias of the SoundDef array sounds (1215 entries). The definition values are static data; soundReset,
 * soundLoad and soundResetAfter maintain bufOffset, data, size and flag 0x80.
 */
typedef struct {
    /** Sound name string; not accessed through this type. */
    char *name;
    /** File name pointer of the sample, passed to the file and preload functions. */
    u32 file;
    /**
     * ADSR attack value (0 to 127), declared with decay, sustainRate, sustainLevel, release, pitch and rangeScale: the
     * other envelope values, the SPU pitch and the volume percentage.
     */
    u16 attack, decay, sustainRate, sustainLevel, release, pitch, rangeScale;
    /**
     * 0x1 gun, 0x2 character, 0x4 front end, 0x8 level specific with the level number in bits 8 to 15, 0x10 special
     * (streamed), 0x80 preloaded for this level.
     */
    u16 flags;
    /** Sound memory address of the loaded sample; 0 means not loaded and the sound will not start. */
    u32 bufOffset;
    /** EE address of the preloaded file, or 0. */
    u32 data;
    /** Sample size in bytes. */
    u32 size;
} SoundEntry;

/**
 * View of a player record with the eye position and view matrix used to attenuate and pan sounds.
 * @behavior The global players pointer is typed this way in the sound code; records are owned by the player module.
 * @invariant The size is 1820 bytes, the players stride.
 */
typedef struct {
    /** Player fields ahead of the eye position. */
    u8 pad[152];
    /** Eye position used to find the nearest listener. */
    float pos[3];
    /** Player fields ahead of the matrix pointer. */
    u8 pad164[1600];
    /** View matrix, or null; used for stereo panning only when there is one local player. */
    float (*view)[4];
    /** Remainder of the player record. */
    u8 pad1768[52];
} SoundPlayer;

/**
 * The sound table entry as the delayed sound streaming code uses it, with the sample address held as a pointer.
 * @behavior Another alias of the sounds array (soundslots). soundTick fills data and size on demand from the file
 * system and records the sound memory address before playing.
 */
typedef struct {
	/** Sound name string; not accessed through this type. */
	char *name;
	/** File name pointer of the sample. */
	u32 file;
	/** ADSR attack, declared with decay, sustain rate and level, release, pitch and volume percentage. */
	u16 attack, decay, sustainRate, sustainLevel, release, pitch, rangeScale;
	/**
	 * Same bits as SoundEntry; 0x12 requires streaming into a demand buffer, 0x10 uses voice 4, 0x2 alternates voices 2
	 * and 3.
	 */
	u16 flags;
	/** Sound memory address the sample was last uploaded to. */
	u32 bufOffset;
	/** EE pointer to the sample file, or null until fetched with fileGetMem. */
	void * data;
	/** Byte size of the sample file. */
	int size;
} SoundSlot;

#endif
