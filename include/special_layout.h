#ifndef SPECIAL_LAYOUT_H
#define SPECIAL_LAYOUT_H

#include "prop_layout.h"

/**
 * A prop used as animated or interactive level scenery, dispatched on its id.
 * @behavior specialPropNew creates it with propNew and gives it a data block: from the 25-entry level array or, for
 * temporary props (flags10 bit 0x800), the 50-entry pool. specialPropDelete releases a pool slot and deletes the prop.
 * The block is kept in the prop's type data pointer and a damage callback in handler slot 3.
 */
typedef Prop SpecialProp;

/**
 * The 148 byte state block of a special prop: the words every prop shares and the ones only some ids use.
 * @behavior specialPropNew takes a block from the level array or the temporary pool, clears it and fills it by id. The
 * prop keeps it in its type data pointer until specialPropDelete releases a pool slot.
 */
typedef struct {
    /** Temporary pool slot, or -1 for a level block. */
    int slot;
    /** Creation argument; phases the streamer wave. */
    int argument;
    /** Swing angle per axis in degrees, 0 to 360. */
    float angle[3];
    /** Swing speed per axis, clamped to plus or minus 90 before use. */
    float velocity[3];
    /** Random scale of a spaceship's flight path. */
    float motionScale;
    /** Cleared by specialPropNew through a float view and not otherwise accessed. */
    int pad24;
    /** Texture scroll of the waterfalls and the torch. */
    float scroll;
    /**
     * Height scale of the spawn effects and the planet spawn. The lift uses it as its cycle time in seconds: below 0 at
     * base, 0 to 4 travelling out, 4 to 7 at target, 7 to 11 returning, then back to -3.
     */
    float scaleOrTime;
    /** Width scale of the blast spawn. */
    float width;
    /** Planet spawn opacity weight at the top. */
    float topAlpha;
    /** Planet spawn opacity weight at the bottom. */
    float bottomAlpha;
    /** Far end position of the lift's travel. */
    float target[3];
    /** Non-zero while the lift cycles; when 0, a player within 1 unit starts it. */
    int moving;
    /** Planet spawn colour at the bottom, red, green and blue from 0 to 1. */
    float lowColor[3];
    /** Planet spawn colour at the top, red, green and blue from 0 to 1. */
    float highColor[3];
    /** Override buffer table that id 294 installs on its object instance, one pair of streams for one part. */
    PropOverride overrides[2];
} SpecialData;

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
