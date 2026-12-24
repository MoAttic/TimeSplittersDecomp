#ifndef CARTRIDGE_LAYOUT_H
#define CARTRIDGE_LAYOUT_H

#include "gun_layout.h"

/**
 * One ejected shell casing in flight, with the state needed to tumble it, bounce it on a floor and expire it.
 * @behavior Lives in a slot of CartridgeGroup.items. addCartridge fills the slot and creates its prop; the slot is
 * released once age reaches 100 frames, when the ring is full or when the level ends.
 * @invariant prop is non-null for each slot inside the live range of the ring.
 */
typedef struct {
    /**
     * Base orientation of the casing, built at spawn from the source rotation and the view matrix with translation
     * zeroed.
     */
    float matrix[16];
    /** Owned world prop of the casing, deleted with propDelete. Null in a free slot. */
    Prop *prop;
    /**
     * Tumble rate in degrees per frame. Components 0 and 2 drive rx and rz of the prop and are reset from velocity
     * times 1000 on each bounce; component 1 is set to 0 and not used in motion.
     */
    float spin[3];
    /** Frames since spawn, advanced by updateframesi. */
    int age;
    /** Height at which the casing bounces, taken from the shooter's Y position at spawn. */
    float floor;
    /**
     * flags: Prop flags applied at activation. Bit 0 is set, and bits 24 to 27 select the viewports of the four players
     * that draw the casing. pad: Not read or written; rounds the record size.
     */
    int flags, pad;
} Cartridge;

/**
 * Fixed ring buffer of ten shell casings shared by all shooters.
 * @behavior The only instance is cartridge_groups, cleared by cartridgesRestart. addCartridge appends at (next + num)
 * modulo 10 and drops the oldest entry when full; cartridgesTick expires entries from the front.
 * @invariant num is between 0 and 10 and next is between 0 and 9.
 * @hazard cartridgesRestart clears the ring without deleting props; cartridgesEnd MUST run first if the props are still
 * live.
 */
typedef struct {
    /** Casing slots. */
    Cartridge items[10];
    /** Index of the oldest live casing. */
    int next;
    /** Number of live casings. */
    int num;
    /** Not read or written; cleared with the rest of the ring. */
    int pad[2];
} CartridgeGroup;

/**
 * A matrix word readable as a float or as a pointer.
 * @behavior Used by cartridgesTick to zero the translation words of the casing's draw matrix, only through the float
 * member.
 */
typedef union {
    /** The word as a float. Set to 0 for matrix elements 12 to 14. */
    float f;
    /** The word as a pointer. Not used by any code. */
    void *p;
} MatrixValue;

/**
 * Integer overlay used to zero a casing's velocity and spin words when it comes to rest.
 * @behavior cartridgesTick casts the float arrays vel and spin to this type and stores Stopped, which writes the bit
 * pattern of 0.0f.
 */
typedef enum {
    /** Value 0, stored into each velocity and spin component when the bounce speed drops below 0.01. */
    Stopped = 0,
    /** Value 1. Not used by any code. */
    Moving = 1
} Motion;

/** The hand of the shooter, giving the casing points of a remote shot. */
typedef GunHandState CaseHand;
/** The first person view record of the firing gun. */
typedef GunViewState CaseModelState;
/** The gun table entry giving the ejection velocity. */
typedef GunInfo CaseGun;
/** The shooting character. */
typedef GunChr CaseChr;
/** The player record behind the currentplayer global. */
typedef GunPlayer CartridgePlayer;

#endif
