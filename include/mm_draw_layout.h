#ifndef MM_DRAW_LAYOUT_H
#define MM_DRAW_LAYOUT_H

#include "mm_types.h"

#include "types.h"

/**
 * View of the front-end state with the page count and on-screen cursor used by the map editor's 2D view.
 * @behavior Cast from front; the drawing code only reads it.
 */
typedef struct {
    /** Not accessed through this type. */
    int hdr[5];
    /** Number of open menu pages; the lasso, held object, popups and pads are drawn only when 0. */
    int numpages;
    /** Not accessed through this type. */
    int extra[2];
    /** Not accessed; the halfword before cursorx. */
    s16 cursorX;
    /** Cursor X in screen pixels. */
    s16 cursorx;
    /** Not accessed; the halfword before cursory. */
    s16 cursorY;
    /** Cursor Y in screen pixels. */
    s16 cursory;
} MmDrawFront;

/**
 * Shape of a map editor tile: cell grids per level and the doors on its edges.
 * @behavior Entries of the tile set, pointed to by placed objects, one per rotation. The drawing code only reads them;
 * an entry's index from tileset1 selects its pad block.
 */
typedef struct {
    /** Width and depth in cells (w, h) and number of levels (nlevels). */
    int w, h, nlevels;
    /**
     * Row-major cell grid for each level; a zero cell is empty, and clear bits 1, 2, 4 and 8 ask for a wall on the top,
     * right, bottom and left edges.
     */
    u8 *rows[4];
    /** Number of valid doors. */
    int count;
    /** Door records with direction, cell, level and width. */
    TileDoor doors[16];
    /** Not accessed through this type. */
    void *rot;
} FbTile;

/**
 * One item placed on a map editor tile, in a singly linked list.
 * @behavior Owned by the editor's object list; the 2D view walks it to mark the items.
 */
typedef struct Item {
    /** type is matched against the tile's pad types to find the position; id indexes itemdefs for the marker colour. */
    u16 type, id;
    /** Next item on the same object, or null. */
    struct Item *next;
} Item;

/**
 * An object placed in the map editor, such as a room tile, with its position, rotation and items.
 * @behavior Objects form linked lists (mapobjects and the held usedobj chain) owned by the editor. The 2D view reads
 * them, and makes stack copies to draw a held object at the cursor.
 */
typedef struct FbObj {
    /** Object class; 1 is a tile. */
    int type;
    /** flags bit 1 marks a highlighted colour scheme; kind is not read by the 2D view. */
    int flags, kind;
    /**
     * x and z are map coordinates with one cell equal to 1 shifted left by 21; relative to the cursor for held objects.
     */
    int x, z;
    /** Lowest level the object occupies; relative for held objects. */
    int level;
    /** Rotation 0 to 3, the index into tiles. */
    int rot;
    /** Type-specific words: the first holds the MmLightInfo bytes and the second the colour of the light marker. */
    int payload[2];
    /** Tile shape for each rotation. */
    FbTile *tiles[4];
    /** Items placed on the object, or null. */
    Item *items;
    /** Next object in the list, or null. */
    struct FbObj *next;
} FbObj;

/**
 * Light setting of a placed tile: its light type and phase.
 * @behavior Overlays the payload words of FbObj; read to label the highlighted tile.
 */
typedef struct {
    /** Light type, matched against the 11 entries of lighttypes. */
    u8 type;
    /** Phase of the light, shown for light types after the first two. */
    u8 phase;
} MmLightInfo;

typedef long long s64;

/**
 * View of the screen window record giving the active rectangle of the map editor.
 * @behavior Cast from the global window; mmInitView copies the rectangle into the view globals.
 */
typedef struct {
    /** Left, right, horizontal centre, width and half width in pixels. */
    int x0, x1, xc, w, hw;
    /** Top, bottom, vertical centre, height and half height in pixels. */
    int y0, y1, yc, h, hh;
} MmWindow;

#endif
