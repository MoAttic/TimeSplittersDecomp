#include "../../include/mmfile_layout.h"
#include "../../include/mmfile.h"
/* TimeSplitters (USA) v2.00, mapmaker/mmfile.c. */
#include "../../include/boss.h"
#include "../../include/game_libc.h"
#include "../../include/lv.h"
#include "../../include/mem.h"

#include "../../include/preload.h"
#include "../../include/fx.h"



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

FileDirTable *mapdir1 __attribute__((section(".sdata"))) = 0;

/**
 * Presents the ten built in maps as if they were a saved map directory.
 * @behavior Sets the entry count of mapdir1 to 10 and copies each map name, cut to 31 characters
 *     and terminated, into the matching entry. Size and block fields keep their old values.
 * @note Names come from the current language table, except in the US 1.1 build where they are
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
 * Gets the built in map files into memory ahead of time.
 * @behavior Queues the first ten files of builtinmaps with the preloader.
 */
void mmfilePreloadBuiltinMaps(void)
{
	int i;
	for (i = 0; i < 10; i++) {
		preloadAddFile(builtinmaps[i].filename, 0);
	}
}

/**
 * Fetches a built in map as the working map image.
 * @behavior Zeroes 8188 bytes of mmtempbuffer, copies the whole preloaded file over it and checks
 *     the magic 0x1324626 and version 114. On a bad header it clears the magic word in the buffer.
 * @param n built in map index, 0 to 9
 * @return 1 on success, 0 if the file was not preloaded or its header is not valid
 * @hazard The loaded length is not checked against the buffer size.
 */
int mmfileLoadBuiltinMap(int n)
{
	FilePreloadReq *p;
	memset(mmtempbuffer, 0, 8188);
	p = preloadGetFile(builtinmaps[n].filename);
	if (!p) {
		return 0;
	}
	memcpy(mmtempbuffer, p->arg, p->loaded);
	{
		FileMagicHeader *hdr = (FileMagicHeader *)mmtempbuffer;
		if (hdr->magic != 0x1324626 || hdr->version != 114) {
			hdr->magic = 0;
			return 0;
		}
	}
	return 1;
}

/**
 * Locates the map information chunk inside a map file image so callers can read the map settings.
 * @behavior Walks the chunks after the file header until the info chunk (0x1324627), the end chunk
 *     (0x1324629) or byte 8188 of the image. Writes nothing.
 * @param buf map file image of at least 8188 bytes
 * @return pointer to the data of the info chunk, or 0 if the header is not valid or the chunk is
 *     missing
 */
void *mmfileGetInfo(void *buf)
{
	FileMagicHeader *hdr = buf;
	unsigned char *p = buf;
	if (hdr->magic != 0x1324626 || hdr->version != 114)
		return 0;
	p += sizeof(FileMagicHeader);
	while (p < ((MapFile *)buf)->tail) {
		FileMagicChunk *chunk = (FileMagicChunk *)p;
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
 * Counts how many items of one type a stored map holds without loading it.
 * @behavior Walks the chunks of the image, takes the tile count from the info chunk and scans the
 *     items after each tile record. Writes nothing.
 * @param buf map file image of at least 8188 bytes
 * @param type item type to count
 * @return number of matching items, 0 if the header is not valid
 * @note The info chunk MUST precede the tile chunk, otherwise no tile is scanned.
 */
int mmfileGetItemCount(void *buf, int type)
{
	int objects = 0, count = 0;
	FileMagicHeader *hdr = buf;
	unsigned char *p = buf;
	if (hdr->magic != 0x1324626 || hdr->version != 114)
		return 0;
	p += sizeof(FileMagicHeader);
	while (p < ((MapFile *)buf)->tail) {
		FileMagicChunk *chunk = (FileMagicChunk *)p;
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
 * Gives the number of bytes the map directory occupies, both in memory and at the start of a map
 * file.
 * @behavior Returns a constant with no side effects.
 * @return 4016
 */
int mmfileDirSize(void)
{
	return 4016;
}

/**
 * Gives the largest size a map file can reach.
 * @behavior Adds 100 blocks of 8 KiB to the directory size; no side effects.
 * @return 823216 bytes
 */
int mmfileMaxSize(void)
{
	return mmfileDirSize() + 0xc8000;
}

/**
 * Empties the map directory.
 * @behavior Zeroes mmfileDirSize() bytes of mapdir1, including its used and entry counts.
 */
void mmfileDirReset(void)
{
	memset(mapdir1, 0, mmfileDirSize());
	mapdir1->used = 0;
	mapdir1->numentries = 0;
}

/**
 * Sets up a fresh map directory for the current level.
 * @behavior Allocates mapdir1 from pool 1 and clears the directory part. On level 103 the
 *     allocation also has room for every data block.
 */
void mmfileReset(void)
{
	int size = (lvlevelnum == 103) ? mmfileMaxSize() : mmfileDirSize();
	mapdir1 = memAlloc(size, 1);
	mmfileDirReset();
}

/**
 * Turns a data block number into its position in the map file.
 * @behavior Adds 8 KiB per block to the directory size; no side effects.
 * @param block block number, 0 based
 * @return byte offset from the start of the file
 */
int mmfileOffset(int block)
{
	return mmfileDirSize() + (block << 13);
}

/**
 * Adopts a directory image that has just been read from storage.
 * @behavior Copies mmfileDirSize() bytes over mapdir1 without validating them.
 * @param buf directory image of at least mmfileDirSize() bytes
 */
void mmfileDirLoaded(void *buf)
{
	memcpy(mapdir1, buf, mmfileDirSize());
}

/**
 * Picks where the next saved map can be written.
 * @behavior Marks the block of every directory entry and searches from block 0. Writes nothing to
 *     mapdir1.
 * @return the lowest unused block number, or 100 if all blocks are taken
 * @hazard An entry with a block of 100 or more writes past the local table.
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
 * Records a new map in the directory.
 * @behavior Copies the entry to the end of mapdir1 and raises its entry count.
 * @param entry record to copy, MUST NOT be null
 * @return index of the new entry, or -1 if the directory already holds 100
 */
int mmfileEntryNew(FileDirSlot *entry)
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
 * Removes a map from the directory and closes the gap.
 * @behavior Shifts the later entries down one place and lowers the entry count. Does nothing for
 *     an index out of range.
 * @param idx entry index; negative or out of range values are ignored
 * @hazard The shift uses memcpy on overlapping ranges and relies on it copying forwards.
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
