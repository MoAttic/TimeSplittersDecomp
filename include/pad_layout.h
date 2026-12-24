#ifndef PAD_LAYOUT_H
#define PAD_LAYOUT_H

/**
 * View of the match parameters giving the game mode.
 * @behavior Overlays curgameparms; read only.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[72];
    /** Game mode number. */
    int gametype;
} PadGameParms;

/**
 * View of the current player's position and view direction.
 * @behavior generatepad reads it to create a pad where the player stands.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[832];
    /** World position. */
    float pos[3];
    /** View direction; gives the pad heading unless it points straight up or down. */
    float dir[3];
} PadPlayer;

/**
 * Preloaded file entry giving a pad file's data.
 * @behavior Returned by preloadGetFile; the preload system owns the entry and data.
 */
typedef struct {
    /** Not accessed here. */
    int pad[4];
    /** File contents: word 1 pad count, word 2 link count, then the records. */
    void *data;
    /** File size in bytes. */
    int size;
} PadPreload;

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
