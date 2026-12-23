#include "../../../include/cache.h"
#include "include/syscall.h"

/* Both ways of each index must be checked against the physical range. */
#define CHECK_WAY(op, way, index, start, end, address) \
	__asm__ volatile("sync\n\tcache 0x10," way "(%1)\n\tsync\n\tmfc0 %0,$28" \
		: "=r"(address) : "r"(index) : "memory"); \
	address = (address & 0xfffff000) + index; \
	if (start <= address && address <= end) \
		__asm__ volatile("sync\n\tcache " op "," way "(%0)\n\tsync" : : "r"(index) : "memory")

#define SCAN_CACHE(op, start, end) { \
	int index; \
	unsigned int address; \
	for (index = 0; index < 4096; index += 64) { \
		CHECK_WAY(op, "0", index, start, end, address); \
		CHECK_WAY(op, "1", index, start, end, address); \
		__asm__ volatile("sync" ::: "memory"); \
	} \
}

void _sceSDC(unsigned int start, unsigned int end)
{
	SCAN_CACHE("0x14", start, end);
}

void SyncDCache(void *start, void *end)
{
	int enabled = suspendInterrupts();

	_sceSDC((unsigned int)start & ~63U, (unsigned int)end & ~63U);
	restoreInterrupts(enabled);
}

void iSyncDCache(void *start, void *end)
{
	_sceSDC((unsigned int)start & ~63U, (unsigned int)end & ~63U);
}

void _sceIDC(unsigned int start, unsigned int end)
{
	SCAN_CACHE("0x16", start, end);
}

void InvalidDCache(void *start, void *end)
{
	int enabled = suspendInterrupts();

	_sceIDC((unsigned int)start & ~63U, (unsigned int)end & ~63U);
	restoreInterrupts(enabled);
}

void iInvalidDCache(void *start, void *end)
{
	_sceIDC((unsigned int)start & ~63U, (unsigned int)end & ~63U);
}

__asm__(".text\n.align 3");
