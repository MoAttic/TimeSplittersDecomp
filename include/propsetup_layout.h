#ifndef PROPSETUP_LAYOUT_H
#define PROPSETUP_LAYOUT_H

#include "chr_layout.h"

/**
 * A prop as the placement editor handles it: id is the proptable index, yaw the heading and door the character record of
 * a character prop.
 * @behavior Created with propNew and destroyed with propDelete by the editor; a pointer is invalid after propEditChange
 * replaces the prop.
 */
typedef Prop PropsetupProp;

/**
 * View of a character record with its two hands and the direction used for the editor's aim ray.
 * @behavior Reached from the current player's prop in propEditMove; owned by the character system.
 */
typedef struct PropData {
    char pad0[268];
    /** Left and right hand; the editor reads the prop attached to each. */
    ChrHand hands[2];
    char pad2[2492];
    /** Direction vector passed to bgLineTest from the player's position. */
    float lineTestData[3];
} PropData;

/** A proptable entry; the editor may only place types 1 and 8. */
typedef PropDef PropType;

/**
 * View of the current player as the prop editor sees it: position, prop, room and the result of the last aim test.
 * @behavior Overlays currentplayer. propEditMove writes the hit result fields and propEditCreate reads them to place a
 * new prop.
 * @note aimpos and aimdir are the two output vectors of bgLineTest.
 */
typedef struct PropsetupPlayer {
	/** Player fields ahead of the position. */
	char pad0[152];
	/** Start of the aim ray (eye position). */
	float org[3];
	/** Player fields ahead of the prop pointer. */
	char pad1[220];
	/** The player's prop; declared volatile so it is reloaded on each use. */
	PropsetupProp *volatile prop_;
	/** Player fields ahead of the room. */
	char pad2[408];
	/** Despite the name, the player's room number passed to bgLineTest; 0 is replaced by 1. */
	int hitmode;
	/** Player words ahead of the hit result. */
	char pad3[28];
	/** Return value of the last aim line test. */
	int hit;
	/** Point hit by the aim ray, where props are placed. */
	float aimpos[3];
	/**
	 * Second output of the line test; its horizontal direction gives the prop heading, and a vertical vector gives heading
	 * 0 for new props.
	 */
	float aimdir[3];
} PropsetupPlayer;

#endif
