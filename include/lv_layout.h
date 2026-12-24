#ifndef LV_LAYOUT_H
#define LV_LAYOUT_H

#include "dmatag.h"
#include "types.h"
#ifdef VERSION_US_1_1
#include "credits_layout.h"
#endif

/**
 * Player object as the level loop sees it: screen window, state, prop and view matrix.
 * @behavior The type of currentplayer in lv.c, an overlay on the player record owned by the player system. lv.c reads
 * it each frame to set up and draw that player's view.
 */
typedef struct {
    /** Player number; also the controller number. Player 0 drives the GUI flash. */
    int playernum;
    /** Left edge of the player's screen window in pixels. */
    int x1;
    /** Top edge of the window. */
    int y1;
    /** Right edge of the window. */
    int x2;
    /** Bottom edge of the window. */
    int y2;
    /** Player data not used here. */
    char pad14[276];
    /** Player state code; 4 stops the first person weapon from being drawn. */
    int state;
    /** Player data not used here. */
    char pad12c[84];
    /** The player's own prop in the world. */
    struct Prop *prop;
    /** Player data not used here. */
    char pad184[1376];
    /** Pointer to the player's 16-word view matrix, copied into the VIF packet after the world is drawn. */
    u32 *matrix;
} LvPlayer;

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
