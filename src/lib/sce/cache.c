#include "../../../include/cache.h"
#include "include/syscall.h"

/* Operations of the cache instruction on one way of a line index. */
#define LOAD_TAG 0x10
#define WRITE_BACK_INVALIDATE 0x14
#define INVALIDATE 0x16

/* Both ways of each index must be checked against the physical range. */
#define CHECK_WAY(operation, way, index, start, end, address) \
	EE_SYNC(); \
	EE_CACHE(LOAD_TAG, way, index); \
	EE_SYNC(); \
	EE_READ_CACHE_TAG(address); \
	address = (address & 0xfffff000) + index; \
	if (start <= address && address <= end) { \
		EE_SYNC(); \
		EE_CACHE(operation, way, index); \
		EE_SYNC(); \
	}

#define SCAN_CACHE(operation, start, end) { \
	int index; \
	unsigned int address; \
	for (index = 0; index < 4096; index += 64) { \
		CHECK_WAY(operation, 0, index, start, end, address) \
		CHECK_WAY(operation, 1, index, start, end, address) \
		EE_SYNC(); \
	} \
}

/**
 * Writes back and invalidates the data cache lines that hold a physical address range.
 *
 * @behavior MUST check both ways of all 64 indexes and act only on lines whose tag lies from
 *   start to end.
 * @param start first address of the range, aligned down to 64 bytes by the caller
 * @param end last address of the range (inclusive), aligned down to 64 bytes by the caller
 * @note SHOULD run with interrupts disabled.
 */
void _sceSDC(unsigned int start, unsigned int end)
{
	SCAN_CACHE(WRITE_BACK_INVALIDATE, start, end);
}

/**
 * Flushes a memory range from the data cache with interrupts held off.
 *
 * @behavior MUST disable interrupts, write back and invalidate the matching lines, then restore
 *   the previous interrupt state.
 * @param start first address of the range, any alignment
 * @param end last address of the range (inclusive), any alignment
 */
void SyncDCache(void *start, void *end)
{
	int enabled = suspendInterrupts();

	_sceSDC((unsigned int)start & ~63U, (unsigned int)end & ~63U);
	restoreInterrupts(enabled);
}

/**
 * Flushes a memory range from the data cache from interrupt context.
 *
 * @behavior MUST write back and invalidate the matching lines without changing the interrupt
 *   state.
 * @param start first address of the range, any alignment
 * @param end last address of the range (inclusive), any alignment
 */
void iSyncDCache(void *start, void *end)
{
	_sceSDC((unsigned int)start & ~63U, (unsigned int)end & ~63U);
}

/**
 * Invalidates the data cache lines that hold a physical address range.
 *
 * @behavior MUST check both ways of all 64 indexes and discard only lines whose tag lies from
 *   start to end.
 * @param start first address of the range, aligned down to 64 bytes by the caller
 * @param end last address of the range (inclusive), aligned down to 64 bytes by the caller
 * @hazard Dirty data in a discarded line is lost.
 * @note SHOULD run with interrupts disabled.
 */
void _sceIDC(unsigned int start, unsigned int end)
{
	SCAN_CACHE(INVALIDATE, start, end);
}

/**
 * Discards a memory range from the data cache with interrupts held off.
 *
 * @behavior MUST disable interrupts, invalidate the matching lines, then restore the previous
 *   interrupt state.
 * @param start first address of the range, any alignment
 * @param end last address of the range (inclusive), any alignment
 * @hazard Dirty data in a line that overlaps the range is lost.
 */
void InvalidDCache(void *start, void *end)
{
	int enabled = suspendInterrupts();

	_sceIDC((unsigned int)start & ~63U, (unsigned int)end & ~63U);
	restoreInterrupts(enabled);
}

/**
 * Discards a memory range from the data cache from interrupt context.
 *
 * @behavior MUST invalidate the matching lines without changing the interrupt state.
 * @param start first address of the range, any alignment
 * @param end last address of the range (inclusive), any alignment
 * @hazard Dirty data in a line that overlaps the range is lost.
 */
void iInvalidDCache(void *start, void *end)
{
	_sceIDC((unsigned int)start & ~63U, (unsigned int)end & ~63U);
}
