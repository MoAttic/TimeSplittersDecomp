#ifndef BLASTRING_LAYOUT_H
#define BLASTRING_LAYOUT_H

#include "dmatag.h"
#include "player_layout.h"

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
 * DMA source chain tag under the name blastring.h uses; blastringGfx writes it at gfxtag to chain in the 121 quadword
 * packet of one ring.
 */
typedef DmaTagPtr RingTag;

/** Player record under the name blastring.h uses; blastringGfx centres the rings on its eye position. */
typedef PlayerRecord BlastRingPlayer;

#endif
