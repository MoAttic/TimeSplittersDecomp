#include "../../include/mem_layout.h"
#include "../../include/mem.h" /* TimeSplitters (USA) v2.00, mem/mem.c. */
int mem_eternal_at __attribute__((section(".sdata"))) = 0;
int mem_eternal_end __attribute__((section(".sdata"))) = 0;
int mem_eternal_free __attribute__((section(".sdata"))) = 0;
int mem_level_at __attribute__((section(".sdata"))) = 0;
int mem_level_end __attribute__((section(".sdata"))) = 0;
int mem_level_free __attribute__((section(".sdata"))) = 0;
char *mem_local_at __attribute__((section(".sdata"))) = 0;
int mem_allow_eter __attribute__((section(".sdata"))) = 1;
unsigned char *memBuffer __attribute__((section(".sdata"))) = 0;
int memBufferSize __attribute__((section(".sdata"))) = 0;
#include "../../include/boss.h"
#include "../../include/libgcc2.h"
#include "../../include/fx.h"

void memRestart(void);

/**
 * Fills a region with the eight byte memory guard pattern.
 * @behavior Writes 8 bytes at a time from from until to is reached. us-1.1 writes zeros, other
 *   versions write the text mem_mark.
 * @param from Start of the region.
 * @param to End of the region, exclusive.
 * @hazard A length that is not a multiple of 8 writes up to 7 bytes past to.
 */
void memMark(unsigned char *from, unsigned char *to)
{
	while (from < to) {
#ifdef VERSION_US_1_1
		from[0] = 0;
		from[1] = 0;
		from[2] = 0;
		from[3] = 0;
		from[4] = 0;
		from[5] = 0;
		from[6] = 0;
		from[7] = 0;
#else
		from[0] = 'm';
		from[1] = 'e';
		from[2] = 'm';
		from[3] = '_';
		from[4] = 'm';
		from[5] = 'a';
		from[6] = 'r';
		from[7] = 'k';
#endif
		from += 8;
	}
}

/**
 * Checks whether the guard pattern is intact at an address.
 * @behavior Reads 8 bytes and compares them with the memMark pattern. Has no side effects.
 * @param from Address of the pattern to test.
 * @return 1 when the pattern is intact, else 0.
 */
int memCheck(unsigned char *from)
{
#ifdef VERSION_US_1_1
	if (from[0] != 0 || from[1] != 0 || from[2] != 0 || from[3] != 0
		|| from[4] != 0 || from[5] != 0 || from[6] != 0 || from[7] != 0) {
		return 0;
	}
	return 1;
#else
	if (from[0] != 'm' || from[1] != 'e' || from[2] != 'm' || from[3] != '_'
		|| from[4] != 'm' || from[5] != 'a' || from[6] != 'r' || from[7] != 'k') {
		return 0;
	}
	return 1;
#endif
}

/**
 * Splits one buffer into the eternal pool and the level pool.
 * @behavior Stores the buffer and size, gives the first 0x72B000 bytes to the eternal pool and the
 *   rest to the level pool, sets the local stack top to the buffer end and marks both pools with
 *   memMark.
 * @param buf Start of the buffer.
 * @param size Buffer size in bytes. MUST exceed 0x72B000.
 */
void memMake(unsigned char *buf, int size)
{
	memBuffer = buf;
	memBufferSize = size;
	mem_eternal_at = (int)buf;
	mem_eternal_end = (int)(buf + 0x72b000);
	mem_eternal_free = mem_eternal_end - mem_eternal_at;
	mem_level_at = mem_eternal_end;
	mem_level_end = (int)(buf + size);
	mem_level_free = mem_level_end - mem_level_at;
	mem_local_at = (char *)mem_level_end;
	memMark((unsigned char *)mem_eternal_at, (unsigned char *)mem_eternal_end);
	memMark((unsigned char *)mem_level_at, (unsigned char *)mem_level_end);
}

/**
 * Restarts the memory module.
 * @behavior Does nothing.
 */
void memRestart(void)
{
}

/**
 * Empties the level pool for a new level.
 * @behavior Resets the level cursor, end and free count and the local stack top, zeroes the pool,
 *   marks it with memMark and calls memRestart. The eternal pool is kept.
 */
void memReset(void)
{
	unsigned char *lvl = memBuffer + 0x72b000;
	unsigned char *end = memBuffer + memBufferSize;
	mem_level_at = (int)lvl;
	mem_level_end = (int)end;
	mem_level_free = end - lvl;
	memset(lvl, 0, memBufferSize - 0x72b000);
	mem_local_at = (char *)mem_level_end;
	memMark((unsigned char *)mem_level_at, (unsigned char *)mem_level_end);
	memRestart();
}

/**
 * Drops the level pool at level end.
 * @behavior Unless restart is set, zeroes the level pool cursor, end, free count and local stack
 *   top.
 */
void memEnd(void)
{
	if (!restart) {
		mem_level_at = 0;
		mem_level_end = 0;
		mem_level_free = 0;
		mem_local_at = 0;
	}
}

/**
 * Allocates a block from the local stack, the level pool or the eternal pool.
 * @behavior Level and eternal blocks advance the pool cursor. A local block is taken from the top
 *   of the level region behind a 16 byte header. Updates the free count and calls exit(1) when
 *   space runs out.
 * @param size Size in bytes. No alignment rounding is applied.
 * @param type Pool, 0 local, 1 level or 2 eternal.
 * @return The block, or null when type is not 0, 1 or 2.
 * @note Local blocks MUST be released in reverse order with memFree, or all at once with
 *   memLocalFree.
 */
void *memAlloc(int size, int type)
{
	void *ptr;
	MemLocalHeader *hdr;
	switch (type) {
	case 0: {
		int total = size + sizeof(MemLocalHeader);
		if (mem_level_free < total)
			exit(1);
		hdr = (MemLocalHeader *)(mem_local_at - total);
		hdr->tag0 = 0x41434f4c;
		hdr->tag1 = 0x4d454d4c;
		ptr = hdr + 1;
		mem_local_at = (char *)hdr;
		hdr->size = size;
		mem_level_free -= sizeof(MemLocalHeader);
		mem_level_free -= size;
		hdr->self = (char *)hdr;
		break;
	}
	case 1:
		if (mem_level_free < size)
			exit(1);
		ptr = (void *)mem_level_at;
		mem_level_free -= size;
		mem_level_at += size;
		break;
	case 2:
		if (mem_eternal_free < size)
			exit(1);
		ptr = (void *)mem_eternal_at;
		mem_eternal_free -= size;
		mem_eternal_at += size;
		break;
	default:
		ptr = 0;
	}
	return ptr;
}

/**
 * Allocates a pool block that starts on a 64 byte boundary.
 * @behavior Pads the level or eternal cursor to a multiple of 64, charging the padding to the free
 *   count, then calls memAlloc. Type 0 is not aligned.
 * @param size Size in bytes.
 * @param type Pool, 1 level or 2 eternal.
 * @return The memAlloc result.
 */
void *memAllocAlign64(int size, int type)
{
	int d;
	switch (type) {
	case 1:
		d = ((mem_level_at + 63) & 0xffffffc0) - mem_level_at;
		mem_level_at += d;
		mem_level_free -= d;
		break;
	case 2:
		d = ((mem_eternal_at + 63) & 0xffffffc0) - mem_eternal_at;
		mem_eternal_at += d;
		mem_eternal_free -= d;
		break;
	}
	return memAlloc(size, type);
}

/**
 * Frees the newest local block.
 * @behavior Checks the header tag and that the block is on top of the local stack, then pops it,
 *   returns its bytes to the level free count and marks it with memMark. Calls exit(1) when either
 *   check fails.
 * @param ptr Pointer returned by memAlloc for the local pool.
 * @hazard A null or foreign pointer is read 16 bytes below before the tag check.
 */
void memFree(void *ptr)
{
	MemLocalHeader *hdr = (MemLocalHeader *)ptr - 1;
	int size;
	if (hdr->tag0 != 0x41434f4c || hdr->tag1 != 0x4d454d4c) {
		exit(1);
	}
	if (hdr->self != mem_local_at) {
		exit(1);
	}
	size = hdr->size;
	mem_local_at = hdr->self + (size + sizeof(MemLocalHeader));
	mem_level_free += size + sizeof(MemLocalHeader);
	memMark((unsigned char *)hdr, (unsigned char *)ptr + size);
}

/**
 * Releases the whole local stack.
 * @behavior Moves the local stack top back to the level end and returns the bytes to the level free
 *   count.
 */
void memLocalFree(void)
{
	int freed = mem_level_end - (int)mem_local_at;
	mem_local_at = (char *)mem_level_end;
	mem_level_free += freed;
}

/**
 * Gets the space between the level cursor and the level end.
 * @behavior Reads the level pool bounds. Has no side effects.
 * @return Bytes.
 * @note Live local blocks are counted as free.
 */
int memGetFreeLevel(void)
{
	return mem_level_end - mem_level_at;
}

/**
 * Gets the space left in the eternal pool.
 * @behavior Reads the eternal pool bounds. Has no side effects.
 * @return Free bytes.
 */
int memGetFreeEter(void)
{
	return mem_eternal_end - mem_eternal_at;
}

/**
 * Prints the pool usage for the debug menu.
 * @behavior Does nothing.
 */
void memPrintFree(void)
{
}
