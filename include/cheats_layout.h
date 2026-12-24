#ifndef CHEATS_LAYOUT_H
#define CHEATS_LAYOUT_H

#include "challenge_layout.h"
#include "unlock_layout.h"

/**
 * The global match setup (curgameparms), whose game type and match flags decide which cheats a level allows.
 * @behavior cheatsReset reads it when a level starts and writes nothing to it. Game type 7 is story mode, which allows
 * the story cheats, and flag bits 0x20 (challenge) and 0x2000 disallow every cheat.
 */
typedef GameGameParms CheatsGameParms;

/**
 * Unlock requirement of one cheat: an unlock set holding exactly one save data rule.
 * @behavior One static instance per cheat in cheats.c, referenced by the cheatdefs table and passed to unlockedset.
 * Never modified or freed. A level time threshold is in frames and scaled by 5/6 on the EU build.
 * @invariant numdefs is 1 in every instance.
 */
typedef UnlockSet cheatsUnlockDef;

#endif
