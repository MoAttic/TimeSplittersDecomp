#ifndef MM_TILES_H
#define MM_TILES_H

#include "mm_tiles_layout.h"

void mmResetTiles(void);
void mmClearTiles(void);
void mmLoadTiles(void);

extern int numtiles;

extern TileCell mmTilesTileset1[] __asm__("tileset1");

#endif
