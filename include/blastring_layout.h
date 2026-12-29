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
	/** Age in seconds since the ring started. */
	float age;
	/** Rotation about axis, in degrees, kept at 360 or below. */
	float angle;
	/** Degrees added to angle each frame; blastringNew sets it to 0. */
	float speed;
	/** Rotation axis x, y, z of the ring; blastringNew sets the X axis. */
	float axis[3];
} BlastRing;

/**
 * DMA source chain tag under the name blastring.h uses; blastringGfx writes it at gfxtag to chain in the 121 quadword
 * packet of one ring.
 */
typedef DmaTagPtr RingTag;

/** Player record under the name blastring.h uses; blastringGfx centres the rings on its eye position. */
typedef PlayerRecord BlastRingPlayer;

#endif
