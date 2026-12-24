#include "../../../include/libgifpk.h"
/**
 * State of one GIF packet being built in caller memory.
 * @behavior Holds pointers only; the packet memory belongs to the caller.
 */
struct packet {
	unsigned int *cursor; /**< next word to write */
	unsigned int *start; /**< first word of the packet */
	unsigned int *tag; /**< GIF tag awaiting its loop count, or null */
};

#ifdef OBJECT_0
/* The library stamps have no terminator. */
static char __ps2_libinfo__[2][16] = { "PsIIlibpkt  1620", "PsIIlibkernl1620" };

/**
 * Binds a packet builder to the memory it will fill.
 * @behavior Sets the start and write position to base and records no open tag. Writes nothing
 * to base.
 * @param packet the builder state
 * @param base packet memory; MUST be 16-byte aligned and large enough for every later write
 */
void sceGifPkInit(struct packet *packet, unsigned int *base)
{
	packet->start = base;
	packet->cursor = base;
	packet->tag = 0;
}

#endif

#ifdef OBJECT_1
/**
 * Discards the built contents so the same memory can be filled again.
 * @behavior Moves the write position back to the start and drops any open tag. The memory is
 * not cleared.
 * @param packet the builder state
 */
void sceGifPkReset(struct packet *packet)
{
	packet->cursor = packet->start;
	packet->tag = 0;
}
#endif

#ifdef OBJECT_2
/**
 * Closes the packet on a quadword boundary and completes its open GIF tag.
 * @behavior Writes zero words until the write position is 16-byte aligned. If a tag is open,
 * adds the number of quadwords after the tag quadword to its first word (the NLOOP field),
 * then closes it. Starts no transfer and does not write back the data cache.
 * @param packet the builder state
 * @return the aligned end of the packet
 */
unsigned int *sceGifPkTerminate(struct packet *packet)
{
	register unsigned int *p __asm__("$5") = packet->cursor;
	unsigned int *tag;

	/* The short EE loop stores only on a taken branch. */
	__asm__ volatile(".set push\n\t.set noreorder\n\t"
		"andi $2,%0,12\n\tbeqzl $2,2f\n\tlw %1,%2\n\t"
		"sw $0,0(%0)\n\t.align 3\n\t"
		"1:\n\taddiu %0,%0,4\n\tandi $2,%0,12\n\t"
		"nop\n\tnop\n\tnop\n\tbnezl $2,1b\n\tsw $0,0(%0)\n\t"
		"lw %1,%2\n\t2: .set pop"
		: "+&r"(p), "=&r"(tag) : "m"(packet->tag) : "$2", "memory");
	if (tag) {
		int length = ((p - tag) >> 2) - 1;

		*tag += length;
	}
	packet->cursor = p;
	packet->tag = 0;
	return p;
}

#endif

#ifdef OBJECT_3
/**
 * Measures how much of the packet has been written.
 * @behavior Counts whole quadwords from the start to the write position; a partial quadword is
 * not counted, so callers SHOULD terminate first.
 * @param packet the builder state
 * @return length in quadwords
 */
unsigned int sceGifPkSize(struct packet *packet)
{
	return ((unsigned int)packet->cursor - (unsigned int)packet->start) >> 4;
}

#endif

#ifdef OBJECT_4
/**
 * Appends one 64-bit value to the packet.
 * @behavior Writes the low word, then the high word, and advances the write position by 8
 * bytes. There is no bounds check.
 * @param packet the builder state
 * @param data value to append, such as a GS register value
 */
void sceGifPkAddGsData(struct packet *packet, long long data)
{
	unsigned int *p = packet->cursor;

	*p++ = (int)data;
	*p = (int)(data >> 32);
	packet->cursor = p + 1;
}

#ifdef VERSION_EU
#endif
#ifdef VERSION_US_1_1
#endif
#endif
