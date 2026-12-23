#ifndef MM_TILES_LAYOUT_H
#define MM_TILES_LAYOUT_H

typedef struct {
	unsigned char dir, x, y, level, width;
} TileDoor;

typedef struct {
	int w, h, d;
	unsigned char *rows[4];
	int numdoors;
	TileDoor doors[16];
	void *rot;
} Tile;

#endif
