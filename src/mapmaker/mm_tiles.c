/* TimeSplitters (USA) v2.00, mapmaker/mm_tiles.c. */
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

extern void *memAlloc(int size, int eter);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern void *memset(void *s, int c, unsigned int n);

Tile *tiles[21] __attribute__((section(".data"))) = {0};
int numtiles __attribute__((section(".sdata"))) = 0;
unsigned char *tilemem __attribute__((section(".sbss")));
int tilemem_pos __attribute__((section(".sbss")));

void mmResetTiles(void)
{
	tilemem = memAlloc(9744, 1);
	memset(tilemem, 0, 9744);
	tilemem_pos = 0;
}

void mmClearTiles(void)
{
	memset(tiles, 0, 84);
	numtiles = 0;
}

Tile *mmAllocTile(int w, int h, int d)
{
	Tile *t;
	int i;
	unsigned int size;
	size = (w * h * d + 119) & 0xfffffffc;
	t = (Tile *)&tilemem[tilemem_pos];
	t->rows[0] = (unsigned char *)(t + 1);
	for (i = 1; i < d; i++) {
		t->rows[i] = t->rows[i - 1] + w * h;
	}
	tilemem_pos = tilemem_pos + size;
	return t;
}

void mmMakeTileRotations(Tile *t)
{
	int rot, level, x, y, i;
	for (rot = 1; rot < 4; rot++) {
		Tile *r = mmAllocTile(t->w, t->h, t->d);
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

extern Tile tileset1[];

void mmLoadTiles(void)
{
	numtiles = 0;
	do {
		Tile *t = &tileset1[numtiles];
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
