#ifndef ROOMLIGHT_LAYOUT_H
#define ROOMLIGHT_LAYOUT_H

#include "ob_layout.h"
#include "prop_layout.h"

/**
 * The prop that draws a room, whose object instance (ob) the lighting code retints.
 * @behavior Entries of roomprops, indexed by room number from 1; created by bg.c, not owned by the lighting code. The
 * instance is viewed as RoomLightData or RoomLightSet.
 */
typedef Prop RoomProp;

/**
 * 48-byte per part record of an instance's override table.
 * @behavior Allocated for all room parts by roomlightReset; obInstLight stores the colour buffer it filled there.
 */
typedef struct {
    /**
     * Word 3 and word 9 receive the vertex colour pointers of the two geometry chains; they overlay col1 of the two
     * Override halves.
     */
    int word[12];
} LightBuffer;

/**
 * The object instance of a room as the lighting code retints it.
 * @behavior obInstLight flips the colour buffer of the room's instance, building the double buffers on first use with
 * obPrecalcDbufGfxData. overridePtrs holds the LightBuffer table and data the destination colour arrays.
 */
typedef ObInst RoomLightSet;

/**
 * The two words of an instance that start at ObInst.active: the double buffer state.
 * @behavior obInstLight reaches it through the address of active and flips index on each retint.
 */
typedef struct {
    /** ObInst.active, set once the double buffers exist; not accessed through this type. */
    int active;
    /** Current colour buffer, 0 or 1. */
    int index;
} RoomLightBufferState;

/**
 * Live animated light of one room.
 * @behavior Array allocated by roomlightReset with bgNumRooms + 1 entries indexed by room; entry 0 is unused.
 * roomlightTick animates it and roomlightSet changes it.
 */
typedef struct {
	/** 0 constant, 1 sine pulse, 2 square blink, 3 random flicker; other values full. */
	int mode;
	/** Cycles per second. */
	float speed;
	/** Blend amount in mode 0, cycle position in modes 1 and 2, probability of the second colour in mode 3. */
	float phase;
	/** Despite the name, the packed colour the vertex colours are blended towards. */
	unsigned int mask;
	/** Blend factor colour at amount 0, 8 bits per channel. */
	unsigned int col1;
	/** Blend factor colour at amount 1. */
	unsigned int col2;
	/** Result for this frame, the per channel share of the original vertex colour; all ones skips retinting. */
	unsigned int cur;
} RoomLight;

/**
 * Starting light settings of one room of a tile level.
 * @behavior Array allocated by bg.c (as BgInitialLight), one per room with room 1 first; the pointer is 0 on other
 * levels.
 */
typedef struct {
	/** Initial mode. */
	int mode;
	/** Initial speed. */
	float speed;
	/** Initial phase. */
	float phase;
	/** Copied to RoomLight.col1. */
	int col1;
	/** Copied to RoomLight.col2. */
	int col2;
	/** Room colour; the top 24 bits are returned by roomlightGetRoomColourIntensity. */
	int col;
} RoomLightInitial;

/**
 * One 24-byte half of a part's lighting override record.
 * @behavior roomlightRestart zeroes two of these per room part; obInstLight later writes colour pointers through the
 * LightBuffer view.
 */
typedef struct {
	/** Zeroed at restart. */
	int mode;
	/** Zeroed at restart. */
	int speed;
	/** Zeroed at restart. */
	int phase;
	/** Zeroed at restart; holds the retinted vertex colour pointer. */
	int col1;
	/** Zeroed at restart. */
	int col2;
	/** Zeroed at restart. */
	int col3;
} Override;

/**
 * 80-byte model part record as room lighting reads it.
 * @behavior The records precede the model header; read only.
 */
typedef struct {
    /** Words 2 and 3 are the two geometry chains, words 8 and 14 their source vertex colours. */
    int word[20];
} LightPart;

/**
 * The object instance of a room as level start attaches its override table.
 * @behavior roomlightRestart points overridePtrs into the shared overrides block, which roomlightReset allocates, as a
 * run of Override records, two per part.
 */
typedef ObInst RoomLightData;

#endif
