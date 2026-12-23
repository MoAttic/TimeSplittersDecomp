/* TimeSplitters (USA) v2.00, mapmaker/mmfile.c. */
typedef struct {
#ifdef VERSION_US_1_1
	const char *name;
#else
	short text_id;
#endif
	const char *filename;
} BuiltinMap;

typedef struct {
	char name[32];
	int unk20;
	unsigned short block;
	unsigned short unk26;
} MapDirEntry;

typedef struct {
	int unk0;
	int unk4;
	int numentries;
	MapDirEntry entries[100];
} MapDir;

typedef struct {
	int magic;
	int version;
} MapHeader;

typedef struct {
	MapHeader header;
	unsigned char body[8180];
	unsigned char tail[4];
} MapFile;

typedef struct {
	int magic;
	int size;
} MapChunk;

typedef struct {
	unsigned short fields[5];
	unsigned short numitems;
	unsigned short data[12];
} MapFileObject;

typedef struct {
	short type;
	short data;
} MapFileItem;

typedef struct {
	int type;
	void *next;
	int sector;
	void *name;
	void *arg;
	int loaded;
} Preload;

extern int cur_language;
extern int **languages[];
extern unsigned char *mmtempbuffer;
extern int lvlevelnum;

extern char *strncpy(char *dst, const char *src, unsigned int n);
extern void preloadAddFile(const char *name, void *arg);
extern void *memset(void *s, int c, unsigned int n);
extern Preload *preloadGetFile(const char *name);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern void *memAlloc(int size, int eter);

#ifdef VERSION_US_1_1
BuiltinMap builtinmaps[10] __attribute__((section(".data"))) = {
	{"Duplex", "host0:mapmaker/builtinmaps/001.dat"},
	{"Atrium", "host0:mapmaker/builtinmaps/002.dat"},
	{"Knot", "host0:mapmaker/builtinmaps/003.dat"},
	{"Quiver", "host0:mapmaker/builtinmaps/004.dat"},
	{"Pulse", "host0:mapmaker/builtinmaps/005.dat"},
	{"Centrum", "host0:mapmaker/builtinmaps/006.dat"},
	{"Frantic", "host0:mapmaker/builtinmaps/007.dat"},
	{"Commit", "host0:mapmaker/builtinmaps/008.dat"},
	{"Drop In", "host0:mapmaker/builtinmaps/009.dat"},
	{"Foxed", "host0:mapmaker/builtinmaps/010.dat"}
};
#elif defined(VERSION_EU)
BuiltinMap builtinmaps[10] __attribute__((section(".data"))) = {
	{0x400, "host0:mapmaker/builtinmaps/001.dat"},
	{0x401, "host0:mapmaker/builtinmaps/002.dat"},
	{0x402, "host0:mapmaker/builtinmaps/003.dat"},
	{0x403, "host0:mapmaker/builtinmaps/004.dat"},
	{0x404, "host0:mapmaker/builtinmaps/005.dat"},
	{0x405, "host0:mapmaker/builtinmaps/006.dat"},
	{0x406, "host0:mapmaker/builtinmaps/007.dat"},
	{0x407, "host0:mapmaker/builtinmaps/008.dat"},
	{0x408, "host0:mapmaker/builtinmaps/009.dat"},
	{0x409, "host0:mapmaker/builtinmaps/010.dat"}
};
#else
BuiltinMap builtinmaps[11] __attribute__((section(".data"))) = {
	{0x400, "host0:mapmaker/builtinmaps/001.dat"},
	{0x401, "host0:mapmaker/builtinmaps/002.dat"},
	{0x402, "host0:mapmaker/builtinmaps/003.dat"},
	{0x403, "host0:mapmaker/builtinmaps/004.dat"},
	{0x404, "host0:mapmaker/builtinmaps/005.dat"},
	{0x405, "host0:mapmaker/builtinmaps/006.dat"},
	{0x406, "host0:mapmaker/builtinmaps/007.dat"},
	{0x407, "host0:mapmaker/builtinmaps/008.dat"},
	{0x408, "host0:mapmaker/builtinmaps/009.dat"},
	{0x409, "host0:mapmaker/builtinmaps/010.dat"},
	{0, 0}
};
#endif

#ifdef VERSION_US_2_0
static const unsigned int rodata_pad[10] __attribute__((section(".rodata"))) = {
	0x00000000, 0x00000000,
	0x7f7fffff, 0x7f7fffff, 0x7f7fffff, 0x00000000,
	0xff7fffff, 0xff7fffff, 0xff7fffff, 0x00000000
};
#endif

MapDir *mapdir1 __attribute__((section(".sdata"))) = 0;

/**
 * Fills the map directory with the names of the ten built in maps.
 *
 * @note Quirk: names come from the language table, except in the early US build where they are
 *     fixed strings.
 */
void mmfileDirBuiltinMaps(void)
{
	int i;
	mapdir1->numentries = 10;
	for (i = 0; i < 10; i++) {
#ifdef VERSION_US_1_1
		strncpy(mapdir1->entries[i].name, builtinmaps[i].name, 31);
#else
		strncpy(mapdir1->entries[i].name, (const char *)languages[cur_language][builtinmaps[i].text_id], 31);
#endif
		mapdir1->entries[i].name[31] = 0;
	}
}

/**
 * Queues the ten built in map files for loading.
 */
void mmfilePreloadBuiltinMaps(void)
{
	int i;
	for (i = 0; i < 10; i++) {
		preloadAddFile(builtinmaps[i].filename, 0);
	}
}

/**
 * Copies a preloaded built in map into the temporary map buffer and checks its header.
 *
 * @param n Built in map index.
 * @return 1 on success, 0 if the file is missing or the header is not valid.
 */
int mmfileLoadBuiltinMap(int n)
{
	Preload *p;
	memset(mmtempbuffer, 0, 8188);
	p = preloadGetFile(builtinmaps[n].filename);
	if (!p) {
		return 0;
	}
	memcpy(mmtempbuffer, p->arg, p->loaded);
	{
		MapHeader *hdr = (MapHeader *)mmtempbuffer;
		if (hdr->magic != 0x1324626 || hdr->version != 114) {
			hdr->magic = 0;
			return 0;
		}
	}
	return 1;
}

/**
 * Finds the header chunk of a map file image.
 *
 * @param buf Map file image.
 * @return Pointer to the header data, or null.
 */
void *mmfileGetInfo(void *buf)
{
	MapHeader *hdr = buf;
	unsigned char *p = buf;
	if (hdr->magic != 0x1324626 || hdr->version != 114)
		return 0;
	p += sizeof(MapHeader);
	while (p < ((MapFile *)buf)->tail) {
		MapChunk *chunk = (MapChunk *)p;
		p = (unsigned char *)(chunk + 1);
		if (chunk->magic == 0x1324629)
			break;
		if (chunk->magic == 0x1324627)
			return p;
		p += chunk->size;
	}
	return 0;
}

/**
 * Counts the items of one type in a map file image.
 *
 * @param buf Map file image.
 * @param type Item type to count.
 * @return Number of matching items, or 0 for an invalid image.
 */
int mmfileGetItemCount(void *buf, int type)
{
	int objects = 0, count = 0;
	MapHeader *hdr = buf;
	unsigned char *p = buf;
	if (hdr->magic != 0x1324626 || hdr->version != 114)
		return 0;
	p += sizeof(MapHeader);
	while (p < ((MapFile *)buf)->tail) {
		MapChunk *chunk = (MapChunk *)p;
		p = (unsigned char *)(chunk + 1);
		if (chunk->magic == 0x1324629)
			break;
		if (chunk->magic == 0x1324627)
			objects = ((int *)p)[1];
		else if (chunk->magic == 0x1324628) {
			unsigned char *q = p;
			int i, j;
			for (i = 0; i < objects; i++) {
				MapFileObject *obj = (MapFileObject *)q;
				unsigned short num;
				q += sizeof(MapFileObject);
				if (obj->numitems) {
					num = obj->numitems;
					for (j = 0; j < num; j++) {
						if (((MapFileItem *)q)->type == type)
							count++;
						q += sizeof(MapFileItem);
					}
				}
			}
		}
		p += chunk->size;
	}
	return count;
}

/**
 * Gives the size of the map directory in bytes.
 *
 * @return 4016.
 */
int mmfileDirSize(void)
{
	return 4016;
}

/**
 * Gives the size of the largest map file, the directory plus 800 KiB of block data.
 *
 * @return Size in bytes.
 */
int mmfileMaxSize(void)
{
	return mmfileDirSize() + 0xc8000;
}

/**
 * Clears the map directory.
 */
void mmfileDirReset(void)
{
	memset(mapdir1, 0, mmfileDirSize());
	mapdir1->unk4 = 0;
	mapdir1->numentries = 0;
}

/**
 * Allocates the map directory, with room for block data on level 103, and clears it.
 */
void mmfileReset(void)
{
	int size = (lvlevelnum == 103) ? mmfileMaxSize() : mmfileDirSize();
	mapdir1 = memAlloc(size, 1);
	mmfileDirReset();
}

/**
 * Gives the file offset of a data block. Blocks are 8 KiB and follow the directory.
 *
 * @param block Block number.
 * @return Byte offset.
 */
int mmfileOffset(int block)
{
	return mmfileDirSize() + (block << 13);
}

/**
 * Copies a loaded directory image into the map directory.
 *
 * @param buf Directory image.
 */
void mmfileDirLoaded(void *buf)
{
	memcpy(mapdir1, buf, mmfileDirSize());
}

/**
 * Finds the first data block no directory entry uses.
 *
 * @return Block number, or 100 if all are used.
 */
int mmfileGetFreeBlock(void)
{
	unsigned char used[100];
	int i;
	memset(used, 0, 100);
	for (i = 0; i < mapdir1->numentries; i++) {
		used[mapdir1->entries[i].block] = 1;
	}
	for (i = 0; i < 100 && used[i]; i++) {
	}
	return i;
}
/**
 * Appends a directory entry.
 *
 * @param entry Entry to copy in.
 * @return Index of the new entry, or -1 if the directory is full at 100 entries.
 */
int mmfileEntryNew(MapDirEntry *entry)
{
	int idx = -1;
	if (mapdir1->numentries < 100) {
		idx = mapdir1->numentries;
		mapdir1->numentries++;
		mapdir1->entries[idx] = *entry;
	}
	return idx;
}

/**
 * Removes a directory entry and shifts the later ones down. Ignores an index out of range.
 *
 * @param idx Entry index.
 */
void mmfileEntryDelete(int idx)
{
	int n = mapdir1->numentries;
	if ((unsigned int)idx < (unsigned int)n) {
		if (idx < n - 1) {
			memcpy(&mapdir1->entries[idx], &mapdir1->entries[idx + 1], (n - idx - 1) * 40);
		}
		mapdir1->numentries--;
	}
}
