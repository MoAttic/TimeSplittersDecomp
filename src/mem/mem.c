#include "../../include/mem.h" /* TimeSplitters (USA) v2.00, mem/mem.c. */
int mem_eternal_at __attribute__((section(".sdata"))) = 0;
int mem_eternal_end __attribute__((section(".sdata"))) = 0;
int mem_eternal_free __attribute__((section(".sdata"))) = 0;
int mem_level_at __attribute__((section(".sdata"))) = 0;
int mem_level_end __attribute__((section(".sdata"))) = 0;
int mem_level_free __attribute__((section(".sdata"))) = 0;
int mem_local_at __attribute__((section(".sdata"))) = 0;
int mem_allow_eter __attribute__((section(".sdata"))) = 1;
unsigned char *memBuffer __attribute__((section(".sdata"))) = 0;
int memBufferSize __attribute__((section(".sdata"))) = 0;
#include "../../include/boss.h"
#include "../../include/libgcc2.h"
extern void *memset(void *s, int c, unsigned int n);

void memRestart(void);

/**
 * Writes the eight byte memory guard pattern across a region.
 *
 * @param from Start of the region.
 * @param to End of the region, exclusive.
 * @note us-1.1 uses zero bytes and the other versions use the text mem_mark.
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
 * Checks whether the guard pattern is still present at a place.
 *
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
 * Sets up the memory pools in one buffer, a fixed eternal area first and the level area after it.
 *
 * @param buf Start of the buffer.
 * @param size Size of the buffer in bytes.
 * @note The eternal area is a fixed size and the remainder is the level area.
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
	mem_local_at = mem_level_end;
	memMark((unsigned char *)mem_eternal_at, (unsigned char *)mem_eternal_end);
	memMark((unsigned char *)mem_level_at, (unsigned char *)mem_level_end);
}

/**
 * Empty hook called when the level pool is reset.
 */
void memRestart(void)
{
}

/**
 * Clears the level pool and resets its free counters and the local allocation cursor.
 */
void memReset(void)
{
	unsigned char *lvl = memBuffer + 0x72b000;
	unsigned char *end = memBuffer + memBufferSize;
	mem_level_at = (int)lvl;
	mem_level_end = (int)end;
	mem_level_free = end - lvl;
	memset(lvl, 0, memBufferSize - 0x72b000);
	mem_local_at = mem_level_end;
	memMark((unsigned char *)mem_level_at, (unsigned char *)mem_level_end);
	memRestart();
}

/**
 * Drops the level pool bookkeeping unless a restart is pending.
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
 * Allocates a block from the level pool, the eternal pool or the local stack.
 *
 * @param size Size in bytes.
 * @param type Pool selector, 0 for local, 1 for level and 2 for eternal.
 * @return Pointer to the block.
 * @note Calls exit(1) when the pool is out of space, so the result is never null.
 */
void *memAlloc(int size, int type)
{
	void *ptr;
	unsigned int *hdr;
	switch (type) {
	case 0: {
		int total = size + 16;
		int avail = mem_level_free;
		int base;
		if (avail < total)
			exit(1);
		base = mem_local_at - total;
		hdr = (unsigned int *)base;
		hdr[0] = 0x41434f4c;
		ptr = hdr + 4;
		hdr[1] = 0x4d454d4c;
		avail -= 16;
		avail -= size;
		__asm__("" : "+r"(avail));
		__asm__("" : : "r"(avail) : "memory");
		mem_local_at = base;
		hdr[2] = size;
		mem_level_free = avail;
		hdr[3] = (unsigned int)hdr;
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
 * Allocates from a pool after rounding its cursor up to a 64 byte boundary.
 *
 * @param size Size in bytes.
 * @param type Pool selector, 1 for level and 2 for eternal.
 * @return Pointer to the aligned block.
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
 * Frees the most recent local allocation after checking its header.
 *
 * @param ptr Pointer returned by memAlloc for the local pool.
 * @note Exits when the header tag is bad or the block is not the newest, since locals are freed in
 *   stack order.
 */
void memFree(void *ptr)
{
	unsigned int *hdr = (unsigned int *)ptr - 4;
	int size;
	if (hdr[0] != 0x41434f4cU || hdr[1] != 0x4d454d4cU) {
		exit(1);
	}
	if ((int)hdr[3] != mem_local_at) {
		exit(1);
	}
	size = hdr[2];
	{
		int adj = size + 16;
		mem_local_at = (int)hdr[3] + adj;
	}
	mem_level_free += size + 16;
	memMark((unsigned char *)hdr, (unsigned char *)ptr + size);
}

/**
 * Releases the whole local allocation stack.
 */
void memLocalFree(void)
{
	int freed = mem_level_end - mem_local_at;
	mem_local_at = mem_level_end;
	mem_level_free += freed;
}

/**
 * Reports the space left in the level pool.
 *
 * @return Free bytes.
 */
int memGetFreeLevel(void)
{
	return mem_level_end - mem_level_at;
}

/**
 * Reports the space left in the eternal pool.
 *
 * @return Free bytes.
 */
int memGetFreeEter(void)
{
	return mem_eternal_end - mem_eternal_at;
}

/**
 * Empty stub of the free space printout.
 */
void memPrintFree(void)
{
}
