#ifndef LV_LAYOUT_H
#define LV_LAYOUT_H

#include "dmatag.h"
#include "types.h"
#ifdef VERSION_US_1_1
#include "credits_layout.h"
#endif

/**
 * The player record as the level loop uses it: player number, screen window, movement state, prop and view matrix.
 * @behavior The type of currentplayer in lv.c, the PlayerRecord of player_layout.h. lv.c reads it each frame to set up
 * and draw that player's view. Movement state 4 (dead) stops the first person weapon from being drawn, and the 16 words
 * of viewMatrix are copied into the VIF packet after the world is drawn.
 */
typedef struct PlayerRecord LvPlayer;

/**
 * DMA tag written at gfxtag to chain a packet into the frame's display list.
 * @behavior lv.c types gfxtag as a pointer to this; it fills the current tag with id 48, a reference to another address,
 * then advances the pointer. The display list buffer belongs to the display system.
 */
typedef DmaTagPtr LvTag;

#ifdef VERSION_US_1_1
/**
 * The global screen window used to lay out the US 1.1 loading screen text.
 * @behavior The type lv_globals.h gives the global window, which window.c defines and fills. lv.c only reads it.
 */
typedef Window LvWindow;
#endif

/**
 * World position of a looping ambient sound of a level.
 * @behavior The level11Ambient, level21Ambient and level17Ambient objects are constants of this type; lv.c copies one
 * to the stack and passes it to soundStartLoopRange.
 */
typedef struct {
    /** x, y and z in world units. */
    float coords[3];
} LvSoundPosition;

#endif
