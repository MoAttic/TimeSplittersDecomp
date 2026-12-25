#ifndef PROPSETUP_LAYOUT_H
#define PROPSETUP_LAYOUT_H

#include "chr_layout.h"
#include "player_layout.h"

/**
 * A prop as the placement editor handles it: id is the proptable index, yaw the heading and door the character record of
 * a character prop.
 * @behavior Created with propNew and destroyed with propDelete by the editor; a pointer is invalid after propEditChange
 * replaces the prop.
 */
typedef Prop PropsetupProp;

/**
 * The character record of the player's prop, as the editor reads it.
 * @behavior Reached from the current player's prop in propEditMove, which reads the prop attached to each of the two
 * hands and passes aimDir to bgLineTest. Owned by the character system.
 */
typedef CnChr PropData;

/** A proptable entry; the editor may only place types 1 and 8. */
typedef PropDef PropType;

/**
 * The current player record as the prop editor uses it: eye position, prop, room and the aim result.
 * @behavior currentplayer. propEditMove traces from eye and writes the result of bgLineTest into aim: the return value
 * in aim.lookedAt, the point hit in aim.aimPoint and the second output in aim.aimHit, whose horizontal direction gives
 * the heading of a new prop. propEditCreate reads the two vectors back.
 */
typedef PlayerRecord PropsetupPlayer;

#endif
