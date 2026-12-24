#ifndef PAD_LAYOUT_H
#define PAD_LAYOUT_H

#include "challenge_layout.h"
#include "preload_layout.h"

/**
 * The match parameters (curgameparms), of which the pad code reads the game type.
 * @behavior Read only.
 */
typedef GameGameParms PadGameParms;

/**
 * The current player record, from which a pad is made where the player stands.
 * @behavior Opaque outside pad.c, which reads it as a PlayerRecord.
 */
typedef struct PadPlayer PadPlayer;

/**
 * The preload entry of a pad file.
 * @behavior Returned by preloadGetFile; the preload system owns the entry and data. arg holds the file contents (word 1
 * pad count, word 2 link count, then the records) and loaded the size in bytes.
 */
typedef Preload PadPreload;

/**
 * Placement of one tile whose pads are added to the level.
 * @behavior Passed by the tile level loader in bg.c to padAddTilePads; read only.
 */
typedef struct {
    /** Tile number. */
    int id;
    /**
     * x: Tile x; not read by padAddTilePads. y: Tile y; not read by padAddTilePads. z: Tile z; not read by
     * padAddTilePads.
     */
    float x, y, z;
    /** Quarter turns 0 to 3, subtracted from pad headings. */
    int rot;
    /** Mask of sealed doors. */
    unsigned short seal;
} PadTile;

/**
 * Pad module view of the drawing window.
 * @behavior Overlays the global window; only the top left corner is read, to place debug text.
 */
typedef struct {
    /**
     * x0: Left edge. x1: Right edge; not read. xc: Horizontal centre; not read. w: Width; not read. hw: Half width; not
     * read. y0: Top edge.
     */
    int x0, x1, xc, w, hw, y0;
} PiWindow;

#endif
