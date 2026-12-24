#ifndef SPECIAL_LAYOUT_H
#define SPECIAL_LAYOUT_H

/**
 * Model header view used by the animated scenery props: part count and texture slot.
 * @behavior Reached through SpecialOb model. The part records lie numparts * 80 bytes before the header.
 */
typedef struct {
    /** Number of parts and of matrices the prop animates. */
    int numparts;
    /** Header words not accessed through this type. */
    unsigned char pad4[8];
    /** Points to the texture number used by the model; waterPropTick overwrites it to animate water. */
    int *texture;
} SpecialObModel;

/**
 * View of a scenery prop's object instance: model and matrix array.
 * @behavior Reached through SpecialProp ob. The prop tick functions rewrite the matrices each frame.
 */
typedef struct {
    /** Model header. */
    SpecialObModel *model;
    /** Array of 4 by 4 matrices, 16 floats per part. */
    float *mtx;
    /** Instance fields not accessed through this type. */
    unsigned char pad8[284];
    /** Instance flag halfword. specialPropNew sets it to 2 for ids 289 and 290 through a raw offset. */
    unsigned short flags;
} SpecialOb;

/**
 * View of a prop used as animated or interactive level scenery, dispatched on its id.
 * @behavior specialPropNew creates it with propNew and gives it a data block: from the 25-entry level array or, for
 * temporary props, the 50-entry pool. specialPropDelete releases a pool slot and deletes the prop.
 * @note A damage callback is stored at offset 0x190 through a raw offset.
 */
typedef struct {
    /** First prop word, not accessed. */
    unsigned char pad0[4];
    /** Prop id selecting the behaviour (246 to 319). */
    int id;
    /** Prop type word, not accessed through this type. */
    unsigned char pad8[4];
    /** Room number, overridden for some ids. */
    int room;
    /** Prop flags; bit 0x800 marks a temporary prop, and creation sets further bits per id. */
    unsigned int flags;
    /** Prop fields before the instance pointer. */
    unsigned char pad14[12];
    /** Object instance. */
    SpecialOb *ob;
    /** Rest position x. */
    float baseX;
    /** Rest position y. */
    float baseY;
    /** Rest position z. */
    float baseZ;
    /** Current position x. */
    float x;
    /** Current position y. */
    float y;
    /** Current position z. */
    float z;
    /** Prop fields between position and rotation. */
    unsigned char pad3c[12];
    /** Pitch in degrees, spun by some ticks. */
    float rx;
    /** Yaw in degrees. */
    float ry;
    /** Prop fields before rz. */
    unsigned char pad50[8];
    /** Roll value. */
    float rz;
    /** Prop fields before mode. */
    unsigned char pad5c[48];
    /** Draw or update mode set per id (1 or 2). */
    int mode;
    /** Prop fields up to the data pointer. */
    unsigned char pad90[208];
    /**
     * Per-prop state block of 37 words; word 0 is the pool slot or -1, word 1 the creation argument, the rest depends
     * on the id.
     */
    int *data;
} SpecialProp;

/**
 * One vertex range record of a water part, used to size the wave weight array.
 * @behavior An array of these belongs to the model; vtxlistWaterxyzPre walks it until the next record's marker is
 * negative.
 */
typedef struct {
    /** Record words not accessed. */
    unsigned char pad[12];
    /**
     * start: First vertex of the range. count: Number of vertices in the range. marker: Negative in the record that
     * follows the last valid one.
     */
    int start, count, marker;
} WaterGroup;

/**
 * 80-byte model part of a water surface as read by the wave weight precomputation.
 * @behavior Lies before the model header; vtxlistWaterxyzPre reads part 0 only.
 */
typedef struct {
    /** Part data not accessed. */
    unsigned char pad[8];
    /** Range lists for the two vertex sets; either may be null. */
    WaterGroup *groups[2];
    /** Part data not accessed. */
    unsigned char pad10[8];
    /** Positions of vertex set 0, weighted into waterMemory entry 0. */
    float (*vertices)[3];
    /** Part data not accessed. */
    unsigned char pad1c[20];
    /** Positions of vertex set 1, weighted into waterMemory entry 1. */
    float (*alternate)[3];
    /** Rest of the record. */
    unsigned char pad34[28];
} WaterPart;

/**
 * View of a preloaded texture entry giving its texture number for the water animation frames.
 * @behavior waterPropNew looks up the 16 water textures and copies each number into watertexinfo.
 */
typedef struct {
    /** Entry fields before the texture number. */
    unsigned char pad0[20];
    /** Texture number. */
    int texture;
} WaterPreloadTexture;

/**
 * 80-byte scenery model part giving the source vertex streams that are deformed each frame.
 * @behavior Lies before the model header. The tick functions read the streams and write deformed copies into override
 * chunks, leaving the model data unchanged.
 */
typedef struct {
    /** Part data not accessed. */
    unsigned char pad0[6];
    /** Signed count used only as the bound of an empty loop in laserPropTick. */
    signed char count;
    /** Part data not accessed. */
    unsigned char pad7[41];
    /** Vertex positions, 3 floats each. */
    const float (*positions)[3];
    /** Second stream, 4 floats each, whose first two values are scrolled as texture coordinates. */
    const float (*vertices)[4];
    /** Packed vertex colours. */
    const unsigned int *colors;
    /** Rest of the record. */
    unsigned char pad3c[20];
} SpecialModelPart;

/**
 * Pendulum state of a swinging prop inside its data block.
 * @behavior swingProp integrates one axis per call; the damage and wind code add to velocity.
 */
typedef struct {
    /** Pool slot and creation argument words. */
    int pad0[2];
    /** Rotation per axis in degrees, 0 to 360. */
    float angle[3];
    /** Angular speed per axis, clamped to plus or minus 90 before use. */
    float velocity[3];
} SwingData;

/**
 * View of a model part giving the second vertex stream of the first spaceship.
 * @behavior spaceship1PropTick reads it to build a shifted copy in an override chunk.
 */
typedef struct {
    /** Part data not accessed. */
    unsigned char pad0[52];
    /** 4-float stream of the part (SpecialModelPart vertices). */
    const float (*vertices)[4];
    /** Rest of the 80-byte record. */
    unsigned char pad38[24];
} Spaceship1Part;

/**
 * Character record viewed for its state and prop, used for proximity tests by scenery.
 * @behavior special.c declares chrinfo as an array of these. hologramPropTick and liftPropTick scan lvnumplayers plus
 * numactivechars records.
 */
typedef struct {
    /** Record fields before the state. */
    unsigned char pad0[2716];
    /** Character state; records with 8192 or 0 are ignored. */
    int state;
    /** Record fields before the prop pointer. */
    unsigned char pad2720[300];
    /** Prop of the character, read for its position. */
    SpecialProp *prop;
    /** Rest of the 4624-byte record. */
    unsigned char pad3024[1600];
} HologramChr;

/**
 * State of the lift prop inside its data block.
 * @behavior specialPropNew initialises it for id 278; liftPropTick moves the prop between its base position and target
 * on a 14 second cycle.
 */
typedef struct {
    /** Data words before the timer. */
    unsigned char pad0[44];
    /**
     * Cycle time in seconds: below 0 at base, 0 to 4 travelling out, 4 to 7 at target, 7 to 11 returning, then back to
     * -3.
     */
    float time;
    /** Data words before the target. */
    unsigned char pad30[12];
    /** Far end position of the travel. */
    float target[3];
    /** Non-zero while cycling; when 0, a character within 1 unit starts the lift. */
    int moving;
} LiftData;

/**
 * Colour gradient and vertical scale of the planet spawn effect inside its data block.
 * @behavior planetspawnPropTick builds vertex colours that blend by height and scales the matrix.
 */
typedef struct {
    /** Data words before the scale. */
    unsigned char pad0[44];
    /** Vertical scale of the model. */
    float scale;
    /** Data word not read through this type. */
    unsigned char pad30[4];
    /** Opacity weight at the top. */
    float topA;
    /** Opacity weight at the bottom. */
    float topB;
    /** Data words before the colours. */
    unsigned char pad3c[16];
    /** Red at the bottom, 0 to 1. */
    float redLow;
    /** Green at the bottom, 0 to 1. */
    float greenLow;
    /** Blue at the bottom, 0 to 1. */
    float blueLow;
    /** Red at the top, 0 to 1. */
    float redHigh;
    /** Green at the top, 0 to 1. */
    float greenHigh;
    /** Blue at the top, 0 to 1. */
    float blueHigh;
} PlanetSpawnData;

typedef void SpecialDamageFunc(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction);

/**
 * One wave parameter for each of the three water props.
 * @behavior Constant tables copied to locals by vtxlistWaterxyzPre.
 */
typedef struct {
    /** Values indexed by prop id minus 315. */
    float values[3];
} WaterParameters;

/**
 * One frame of the animated water texture.
 * @behavior The watertexinfo array of 16 is filled by waterPropNew; waterPropTick picks a frame every 5 game frames.
 */
typedef struct {
    /** Texture number. */
    int texture;
    /** Set to 0 and not read by the water code. */
    int flags;
    /** Set to 0 and not read by the water code. */
    int width;
    /** Set to 0 and not read by the water code. */
    int height;
} WaterTextureInfo;

/**
 * A three float vector used for swing axes and rotation angles of impact handling.
 * @behavior Copied from constant tables or zeroed locally by the damage and wind code.
 */
typedef struct {
    /** x: X component. y: Y component. z: Z component. */
    float x, y, z;
} SwingVector;

#endif
