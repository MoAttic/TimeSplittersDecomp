#ifndef MM_MAIN_LAYOUT_H
#define MM_MAIN_LAYOUT_H

#include "mm_types.h"

#include "types.h"
#include "front_layout.h"

/**
 * Shape of one map editor tile in one rotation: cell grids and doors.
 * @behavior Built-in tiles form the static tileset1 table; mmLoadTiles adds three rotated copies of each. Placed
 * objects point to them and do not own them.
 */
typedef struct {
    /** Width in cells. */
    int w;
    /** Depth in cells. */
    int h;
    /** Number of floor levels, up to 4. */
    int numlevels;
    /** Row-major cell grid per level; 0 is empty, the low bits describe the edges. */
    u8 *cells[4];
    /** Number of doors. */
    int count;
    /** Door records. */
    TileDoor doors[16];
    /** Definition for the next quarter turn (FbTile.rot); not read by mm_main.c. */
    void *rot;
} MmTileDef;

/**
 * One object of an edited map as mm_main.c views it, in practice a placed tile; same record as MMObj.
 * @behavior Allocated from the object pool and linked into mapobjects when placed, or into usedobj while carried on the
 * cursor.
 * @invariant A kind 1 object has a definition for every rotation in defs.
 */
typedef struct MmObj {
    /** 1 for a tile. */
    int kind;
    /** Bit 0 set when lasso selected. */
    u32 flags;
    /** Map cost without items; the total over 5000 blocks pasting. */
    int cost;
    /** Map x in fixed point, 2 to the 21st per cell; relative to the cursor while carried. */
    int x;
    /** Map z, same units. */
    int z;
    /** Floor level; relative to the edit level while carried. */
    int level;
    /** Quarter turns 0 to 3. */
    int dir;
    /** type: Light type of the tile. phase: Light phase 0 to 11. */
    u8 type, phase;
    /** Packed light colour; default 0x7f7f7f80. */
    int light;
    /** Tile definition for each rotation. */
    MmTileDef *defs[4];
    /** Owned list of items on the tile. */
    void *items;
    /** Next object of the list. */
    struct MmObj *next;
} MmObj;

/** A placed tile as tile lighting sets, saves and loads its type, phase and light. */
typedef MmObj MmTileLight;

/**
 * The front end state the map editor's front pointer selects, the same record as FrontDef.
 * @behavior mm_main.c reads and clamps the pointer position, sets the input flags, installs the pointer draw function and
 * checks for an open page.
 */
typedef struct {
    /** Player number. */
    int index;
    /** The player's page slots. */
    Page *pages;
    /** The player's box pool. */
    Box *boxes;
    /** flags: Input flags; 3 enables the pointer. repeat_timer: Held direction count. */
    int flags, repeat_timer;
    /**
     * The FrontDef page count, zero while the map view has control; declared as a pointer because an int here changes
     * the instruction order of mapmakerTick.
     */
    void *openPages;
    /** Page definition waiting to be installed, or null. */
    PageDef *nextpage;
    /** Page slot for nextpage. */
    int nextpage_idx;
    /** mouse_x: Pointer x in 16.16 screen pixels. mouse_y: Pointer y, same units. */
    int mouse_x, mouse_y;
    /** Pointer draw function; mapmakerReset installs mmDrawCursor. */
    void (*onDraw)(void);
} MmMainFront;

/**
 * The front end state with each 16.16 pointer coordinate split into halves, to read the position in whole pixels.
 * @behavior Overlays the same record as MmMainFront. The lasso and cursor code reads cursorx and cursory.
 */
typedef struct {
    /** Player number. */
    int index;
    /** The player's page slots. */
    Page *pages;
    /** The player's box pool. */
    Box *boxes;
    /** flags: Input flags. repeat_timer: Held direction count. openPages: The page count. */
    int flags, repeat_timer, openPages;
    /** Page definition waiting to be installed, or null. */
    PageDef *nextpage;
    /** Page slot for nextpage. */
    int nextpage_idx;
    /** mouse_x_fraction: Low half of the pointer x. cursorx: Pointer x in pixels. */
    u16 mouse_x_fraction;
    short cursorx;
    /** mouse_y_fraction: Low half of the pointer y. cursory: Pointer y in pixels. */
    u16 mouse_y_fraction;
    short cursory;
} MmLassoFront;

typedef char *HelpText;

/**
 * Rectangle limiting the editor pointer.
 * @behavior mapmakerTick builds it on the stack, from the window or from the pagemargins global while a dialog is open,
 * and passes it to mmClampMouse.
 */
typedef struct {
    /** Minimum y, maximum y, minimum x, maximum x in 16.16 pixels. */
    int edge[4];
} MmMargins;

/**
 * One item placed on a tile; same record as MMItem.
 * @behavior Node of the list owned by MmObj.items, taken from the item pool.
 */
typedef struct MmItemN {
    /** Item pad position within the tile that the item occupies. */
    u16 typeId;
    /** Item definition number; 14 and 15 are counted when checking game modes. */
    u16 type;
    /** Next item on the tile. */
    struct MmItemN *next;
} MmItemN;

/**
 * Header of one chunk of a saved map.
 * @behavior A map image is a start chunk (tag 0x1324626, size 114) followed by header (0x1324627), tile (0x1324628) and
 * end (0x1324629) chunks.
 * @hazard mmSaveMapFile writes without a buffer limit, and mmBackupMap tests the 8 KB size only after writing.
 * mmLoadMapFile follows sizes until the end tag without bounds checks.
 */
typedef struct {
    /** tag: Chunk type. size: Payload bytes following the header. */
    int tag, size;
} MapChunk;

/**
 * Payload of the header chunk of a saved map.
 * @behavior Written by mmSaveMapFile and read back by mmLoadMapFile inside the map buffer; lv code reads part of it
 * through MmFileInfo.
 */
typedef struct {
    /**
     * modes: Mask of game modes the map supports; not read by mm_main.c. count: Number of tile records.
     */
    int modes, count;
    /** tileset: Tile set number. tune: Music track number. */
    u16 tileset, tune;
    /** name: Map name; the loader forces termination. desc: Map description; the loader forces termination. */
    char name[32], desc[128];
} MapHeader;

/**
 * 36-byte saved record of one tile, followed by its item records.
 * @behavior Stored in the tile chunk; the loader recreates the object with mmNewTile.
 */
typedef struct {
    /**
     * type: Index of the tile in tileset1. packed: Bytes x, level, z and rotation of the rotated origin corner; not
     * read by mm_main.c.
     */
    int type, packed;
    /**
     * seals: Mask of doors with no matching neighbour; not read by mm_main.c. count: Number of MapItem records that
     * follow.
     */
    u16 seals, count;
    /** Light colour, stored doubled with alpha 255. */
    u32 light;
    /** r: Light type. g: Light phase. */
    u8 r, g;
    /** x: Cell x. level: Floor level. z: Cell z. dir: Quarter turns. */
    int x, level, z, dir;
} MapTile;

/**
 * Saved record of one item on a tile.
 * @behavior Follows its MapTile; the loader passes it to mmNewItem.
 */
typedef struct {
    /** Item definition number (MmItemN.type). */
    short id;
    /** Item pad position on the tile (MmItemN.typeId). */
    u16 type;
} MapItem;

#endif
