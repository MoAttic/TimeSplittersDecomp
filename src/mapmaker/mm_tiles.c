#include "../../include/mm_tiles_layout.h"
#include "../../include/mm_tiles.h"
/* TimeSplitters (USA) v2.00, mapmaker/mm_tiles.c. */
#include "../../include/game_libc.h"
#include "../../include/mem.h"

#include "../../include/fx.h"

TileCell *tiles[21] __attribute__((section(".data"))) = {0};
int numtiles __attribute__((section(".sdata"))) = 0;
unsigned char *tilemem __attribute__((section(".sbss")));
int tilemem_pos __attribute__((section(".sbss")));

/**
 * Gives the tile builder an empty arena to carve tiles from.
 * @behavior Allocates 9744 bytes from pool 1 into tilemem, zeroes them and sets tilemem_pos to 0.
 *     MUST run before mmLoadTiles.
 */
void mmResetTiles(void)
{
	tilemem = memAlloc(9744, 1);
	memset(tilemem, 0, 9744);
	tilemem_pos = 0;
}

/**
 * Empties the tile table ahead of registering the tile set.
 * @behavior Zeroes the 21 pointers of tiles and sets numtiles to 0. Leaves the arena untouched.
 */
void mmClearTiles(void)
{
	memset(tiles, 0, 84);
	numtiles = 0;
}

/**
 * Reserves arena space for one tile and lays its level rows out after the header.
 * @behavior Advances tilemem_pos by 116 + w * h * d bytes, rounded up to a multiple of 4, and
 *     points rows[0] to rows[d - 1] at the cell data. It does not store w, h or d in the tile.
 * @param w width in cells
 * @param h height in cells
 * @param d number of levels, 1 to 4
 * @return the new tile inside the arena
 * @hazard Nothing checks the arena size, so the tiles carved since mmResetTiles MUST fit in 9744
 *     bytes.
 * @hazard rows holds 4 entries; a larger d writes past it.
 */
TileCell *mmAllocTile(int w, int h, int d)
{
	TileCell *t;
	int i;
	unsigned int size;
	size = (w * h * d + 119) & 0xfffffffc;
	t = (TileCell *)&tilemem[tilemem_pos];
	t->rows[0] = (unsigned char *)(t + 1);
	for (i = 1; i < d; i++) {
		t->rows[i] = t->rows[i - 1] + w * h;
	}
	tilemem_pos = tilemem_pos + size;
	return t;
}

/**
 * Builds the three other quarter turn orientations of a tile so placement can switch between them.
 * @behavior Allocates three tiles from the arena, each turned 90 degrees from the one before:
 *     cells and their four wall bits (low nibble) are rotated, and door positions and directions
 *     follow. Chains them through rot and ends the chain with 0.
 * @param t unrotated source tile with w, h, d, rows and doors set; its rot field is overwritten
 */
void mmMakeTileRotations(TileCell *t)
{
	int rot, level, x, y, i;
	for (rot = 1; rot < 4; rot++) {
		TileCell *r = mmAllocTile(t->w, t->h, t->d);
		r->w = t->h;
		r->h = t->w;
		r->d = t->d;
		for (level = 0; level < t->d; level++) {
			unsigned char *dest = r->rows[level];
			unsigned char *src = t->rows[level];
			for (x = 0; x < t->w; x++) {
				for (y = t->h - 1; y >= 0; y--) {
					unsigned char v = src[y * t->w + x];
					*dest++ = ((v << 1) & 15) | (v & 0xf0) | ((v & 8) >> 3);
				}
			}
		}
		r->numdoors = t->numdoors;
		memcpy(r->doors, t->doors, sizeof(t->doors));
		for (i = 0; i < t->numdoors; i++) {
			r->doors[i].dir = t->doors[i].dir < 4 ? t->doors[i].dir + 1 : 1;
			r->doors[i].x = t->h - t->doors[i].y;
			if (!(t->doors[i].dir & 1))
				r->doors[i].x -= t->doors[i].width;
			r->doors[i].y = t->doors[i].x;
		}
		t->rot = r;
		t = r;
	}
	t->rot = 0;
}


/**
 * Makes the 21 built in tiles of tileset1 ready for placement.
 * @behavior Stores each tileset1 entry in tiles, points its upper level rows after its first
 *     level, builds its rotations and leaves numtiles at 21. MUST run after mmResetTiles.
 */
void mmLoadTiles(void)
{
	numtiles = 0;
	do {
		TileCell *t = &tileset1[numtiles];
		int i;
		tiles[numtiles] = t;
		for (i = 1; i < t->d; i++) {
			t->rows[i] = t->rows[i - 1] + t->w * t->h;
		}
		mmMakeTileRotations(t);
		numtiles++;
	} while (numtiles < 21);
}
__asm__(".pushsection .data,\"aw\",@progbits\n\t.p2align 3\n\t.popsection");
