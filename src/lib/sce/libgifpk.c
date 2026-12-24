#include "../../../include/libgifpk.h"
struct packet {
	unsigned int *cursor;
	unsigned int *start;
	unsigned int *tag;
};

#ifdef OBJECT_0
/* The library stamps have no terminator. */
static char __ps2_libinfo__[2][16] = { "PsIIlibpkt  1620", "PsIIlibkernl1620" };

void sceGifPkInit(struct packet *packet, unsigned int *base)
{
	packet->start = base;
	packet->cursor = base;
	packet->tag = 0;
}

#endif

#ifdef OBJECT_1
void sceGifPkReset(struct packet *packet)
{
	packet->cursor = packet->start;
	packet->tag = 0;
}
#endif

#ifdef OBJECT_2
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
unsigned int sceGifPkSize(struct packet *packet)
{
	return ((unsigned int)packet->cursor - (unsigned int)packet->start) >> 4;
}

#endif

#ifdef OBJECT_4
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
