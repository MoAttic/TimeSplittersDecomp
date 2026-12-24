#ifndef MM_TILES_LAYOUT_H
#define MM_TILES_LAYOUT_H

/**
 * One doorway on the edge of a map editor tile, in cell coordinates.
 * @behavior Stored inline in TileCell. mmMakeTileRotations derives the rotated doors from the source tile's, turning
 * both position and direction.
 */
typedef struct {
	/**
	 * dir: Facing of the door, cycling 1 to 4 with each quarter turn; an even value shifts the rotated x back by width. x:
	 * Cell column of the door. y: Cell row of the door. level: Level of the tile the door is on. width: Width of the
	 * doorway in cells.
	 */
	unsigned char dir, x, y, level, width;
} DoorSlot;

/**
 * Grid description of one map editor tile: its size, per level wall cells and doorways.
 * @behavior The 21 built in records of tileset1 are registered in the tiles table by mmLoadTiles. Their rotations are
 * carved from the 9744 byte tilemem arena by mmAllocTile, which places the cell bytes directly after the header;
 * nothing frees them individually.
 * @invariant rows[i] for i from 1 to d minus 1 equals rows[i-1] plus w times h.
 * @hazard The arena allocation is not bounds checked.
 */
typedef struct {
	/** w: Width in cells. h: Height in cells. d: Number of levels. */
	int w, h, d;
	/**
	 * Per level arrays of w times h cell bytes; the low four bits are wall sides, rotated with the tile. In built in
	 * records the fourth slot holds the cost read through TileDef.
	 */
	unsigned char *rows[4];
	/** Number of used entries in doors. */
	int numdoors;
	/** Doorway slots of the tile. */
	DoorSlot doors[16];
	/** Next quarter turn rotation; null on the last of the chain. */
	void *rot;
} TileCell;

#endif
