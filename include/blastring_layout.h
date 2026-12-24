#ifndef BLASTRING_LAYOUT_H
#define BLASTRING_LAYOUT_H

/**
 * One expanding blast ring: its radii, age, rotation and the axis it is turned about.
 * @behavior Entries of the static br array. blastringNew initialises one and blastringGfx ages, rotates and draws the
 * first numrings entries; the effect ends once an age passes 1 second.
 * @bug blastringNew always initialises br[0] but still increments numrings, so further calls expose unfilled slots and
 * more than 5 calls in one ring lifetime index past br. No caller of blastringNew was found.
 */
typedef struct {
	/**
	 * inner: Inner radius; recomputed each frame as three times the age. outer: Outer radius; inner plus 1. growth: Set to
	 * 1 by blastringNew and not read.
	 */
	float inner, outer, growth;
	/** Seconds since the ring started. */
	/**
	 * The ring age, stored as an integer zero at creation and used as a float afterwards.
	 * @behavior blastringNew writes bits; blastringGfx accumulates and reads value.
	 */
	union {
        /** Age in seconds. */
        float value;
        /** Same word as an integer, used to clear it. */
        int bits;
    } age;
	/** Rotation about axis, in degrees, kept at 360 or below. */
	float angle;
	/** Degrees added to angle each frame; blastringNew sets it to 0. */
	/**
	 * The ring rotation rate, cleared through an integer view and applied as a float.
	 * @behavior blastringNew writes bits to zero; blastringGfx reads value.
	 */
	union {
        /** Degrees per frame. */
        float value;
        /** Same word as an integer, used to clear it. */
        int bits;
    } speed;
	/** Rotation axis of the ring. */
	/**
	 * The rotation axis of a ring, with a second view used to initialise it.
	 * @behavior matrixroll reads v; blastringNew writes init, giving the X axis.
	 */
	union {
        /** Axis vector x, y, z. */
        float v[3];
        /** Component view for initialisation. */
        /**
         * Component-wise view of the ring axis that stores y and z as integer zeros.
         * @behavior Written only by blastringNew.
         */
        struct {
            /** X component, set to 1. */
            float x;
            /** y: Set to integer 0, which reads as 0.0 through v. z: Set to integer 0, like y. */
            int y, z;
        } init;
    } axis;
} BlastRing;

/**
 * DMA tag written to the display list to chain in the packet of one blast ring.
 * @behavior blastringGfx fills the tag at gfxtag and advances it; the packet it points to comes from memdbAlloc for the
 * current frame.
 */
typedef struct {
	/** Quadword count of the packet (121). */
	unsigned short qwc;
	/** pad: Byte of the tag that is not written. id: Tag id byte, set to 48 (a reference tag). */
	unsigned char pad, id;
	/** Address of the packet. */
	unsigned int *next;
	/** Upper two words of the tag, not written here. */
	unsigned int rest[2];
} RingTag;

/**
 * View of a player record giving the position the blast ring is centred on.
 * @behavior The players pointer is read through this type by blastringGfx only.
 */
typedef struct {
    /** Player fields before the position. */
    char pad[152];
    /** World position of the player. */
    float pos[3];
} BlastRingPlayer;

#endif
