#ifndef STARFIELD_LAYOUT_H
#define STARFIELD_LAYOUT_H

#include "dmatag.h"

/**
 * Texture preload entry layout exposing a texture number at offset 20.
 * @behavior Declared for the star field but not used anywhere in src/; starfieldRestart reads the texture numbers
 * through Preload::loaded instead.
 */
typedef struct {
	/**
	 * pad: Leading words of a preload entry; not accessed through this type. tex: Word at the offset of the texture
	 * number; not read or written through this type.
	 */
	int pad[5], tex;
} StarTexture;

/**
 * One of the fifty space fire particles of level 17, as six floats with the last word also read as a colour.
 * @behavior The static array spacefires is seeded by starfieldRestart and advanced and drawn by starfieldGfx while room
 * 47 is visible.
 */
typedef union {
	/** [0] to [2] start position, [3] age from 0 to 1, [4] age added per frame unit, [5] the colour word. */
	float v[6];
	/** Alternative view that reads the sixth word as a packed colour. */
	/**
	 * Colour view of a space fire record.
	 * @behavior Used to store the random colour at restart and to read it back when drawing a particle of age 0.05 or
	 * more.
	 */
	struct {
		/** The five float words; accessed through v. */
		float pad[5];
		/** Packed colour with red in the low byte; alpha is replaced at draw time. */
		unsigned int col;
	} data;
} Fire;

/**
 * Player record seen for the field of view and camera matrices used to draw particles.
 * @behavior The type of currentplayer in starfield.c; specialParticlesGfx reads it. The player system owns the record
 * and matrices.
 */
typedef struct {
	/** Player data not used here. */
	int pad[65];
	/** Field of view; particle size is scaled by 60 divided by it. */
	float fov;
	/** Player data not used here. */
	int rest[374];
	/** projection: Projection matrix. view: World to camera matrix. */
	float *projection, *view;
} StarPlayer;

/**
 * A moving star particle of the level 17 sky, reused by each of the three star volumes with its own mapping to
 * position.
 * @behavior The static array stars holds 200; starfieldRestart seeds them and starfieldGfx advances dy by dz times the
 * frame time, calling setStar when it wraps.
 */
typedef struct {
	/** Fixed random spread value from 0.1 to 1 for the horizontal position. */
	float x;
	/** Fixed random spread value from 0.1 to 1 for the vertical position. */
	float y;
	/** Random sign (1 or -1) applied to the horizontal position. */
	float z;
	/** Random sign (1 or -1) applied to the vertical position. */
	float dx;
	/** Age of the star from 0 to 1, which sets its travel and fade. */
	float dy;
	/** Age added per frame unit; smaller for stars with large x and y. */
	float dz;
	/** Random grey-blue tint, three channels of 100 to 127; alpha is added at draw time. */
	unsigned int col;
} Star;

/**
 * The global screen window as particle projection reads it.
 * @behavior The type starfield.h gives window, which window.c defines and fills; specialParticlesGfx uses the centre
 * and half sizes to reach screen pixels.
 */
typedef struct {
	/**
	 * x0: Left edge; not read here. x1: Right edge; not read here. xc: Horizontal centre in pixels. w: Width; not read
	 * here. hw: Half width in pixels. y0: Top edge; not read here. y1: Bottom edge; not read here. yc: Vertical centre in
	 * pixels. h: Height; not read here. hh: Half height in pixels.
	 */
	int x0, x1, xc, w, hw, y0, y1, yc, h, hh;
} StarWindow;

/**
 * Centre point of one of the three star volumes.
 * @behavior The constants starOrigin11, starOrigin47 and starOrigin16 are copied to a local in starfieldGfx when their
 * room is visible; the C position arithmetic repeats the values as literals and does not read the local.
 */
typedef struct {
    /** World x, y and z of the centre. */
    float xyz[3];
} StarOrigin;

#endif
