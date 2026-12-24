#ifndef ROOMLIGHT_LAYOUT_H
#define ROOMLIGHT_LAYOUT_H

/**
 * Lighting view of the prop that draws a room.
 * @behavior Entries of roomprops, indexed by room number from 1; created by bg.c, not owned by the lighting code.
 */
typedef struct {
	/** Prop fields not accessed here. */
	int pad[8];
	/** Despite the name, the prop's object instance, viewed as RoomLightData or RoomLightSet. */
	int *lightList;
} RoomProp;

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
 * Object instance view used to retint a room's vertex colours.
 * @behavior obInstLight casts the room's instance to it; the precalculated double buffers are built on first use by
 * obPrecalcDbufGfxData.
 */
typedef struct {
    /** Model whose first word is the part count; the part records precede it. */
    int *model;
    /** Not accessed. */
    int pad04[61];
    /** Override table, one record per part. */
    LightBuffer *buffers;
    /** Null until the double buffers have been built. */
    void *data;
    /** Not accessed. */
    int pad100[3];
    /** Per buffer and geometry chain, a table of destination colour arrays indexed by part. */
    unsigned **colours[2][2];
    /** Not accessed. */
    int pad11c;
    /** Current buffer, 0 or 1; flipped on each retint. */
    int index;
} RoomLightSet;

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
 * Instance view used to attach the override table at level start.
 * @behavior Overlays the room instance; roomlightRestart points list into the shared overrides block, which
 * roomlightReset allocates.
 */
typedef struct {
    /** Model header; its first word is the part count. */
    unsigned int *num;
    /** Not accessed. */
    int pad[61];
    /** This room's slice of the override block, two entries per part. */
    Override *list;
} RoomLightData;

#endif
