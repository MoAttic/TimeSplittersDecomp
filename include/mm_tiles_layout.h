#ifndef MM_TILES_LAYOUT_H
#define MM_TILES_LAYOUT_H

typedef struct {
	unsigned char dir, x, y, level, width;
} DoorSlot;

typedef struct {
	int w, h, d;
	unsigned char *rows[4];
	int numdoors;
	DoorSlot doors[16];
	void *rot;
} TileCell;

#endif
