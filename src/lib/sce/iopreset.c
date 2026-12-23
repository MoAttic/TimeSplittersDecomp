#include "../../../include/iopreset.h"
extern int sceSifGetReg(int reg);
extern int sceSifSetReg(int reg, int value);
extern int sceTtyInit(void);

struct reset_packet {
	unsigned long long size : 8;
	unsigned long long extra : 24;
	unsigned int destination;
	int command;
	int reserved;
	int length;
	int mode;
	char args[80];
};

struct dma_transfer {
	void *source;
	int destination;
	int size;
	int flags;
};

static struct reset_packet rdata __attribute__((section(".bss"))) = {0};
extern void sceSifStopDma(void);
extern void sceSifWriteBackDCache(void *start, int size);
extern int sceSifSetDma(struct dma_transfer *transfer, int count);

int sceSifResetIop(const char *args, int mode)
{
	struct dma_transfer transfer;
	register int destination __asm__("$11");
	int length;
	register const char *source __asm__("$5");
	register char *target __asm__("$6");
	register struct reset_packet *packet __asm__("$3");
	register int byte __asm__("$4");
	register int reg __asm__("$4");

	sceSifStopDma();
	__asm__ volatile("lui %0,0x8000\n\t.set push\n\t.set noreorder\n\t"
			 ".macro jal func\n.purgem jal\njal \\func\nnop\n.set pop\n.endm\n"
			 ".macro lui hi,base\n.purgem lui\n.macro daddu dest,ret,z\n.purgem daddu\n"
			 "daddu \\dest,\\ret,\\z\nlui \\ret,\\base\n"
			 ".macro addiu ptr,tmp,lo\n.purgem addiu\naddiu \\ptr,\\ret,\\lo\n"
			 "daddu \\hi,\\ret,$0\n.endm\n.endm\n.endm" : "=r"(reg));
	destination = sceSifGetReg(reg);
	packet = &rdata;
	packet->mode = mode;
	length = 0;
	if (*args) {
		__asm__("" : "+r"(packet));
		target = packet->args;
		__asm__("" : "+r"(target));
		__asm__("daddu %0,%1,$0" : "=r"(source) : "r"(args), "r"(target));
		do {
			register char *out __asm__("$3");

			byte = *(const volatile unsigned char *)source++;
			__asm__("addu %0,%1,%2" : "=r"(out) : "r"(length), "r"(target));
			*out = byte;
			__asm__("" : "+r"(length) : : "memory");
			length++;
		} while (*source);
	}
	rdata.length = length;
	rdata.command = 0x80000003;
	rdata.destination = 0;
	rdata.extra = 0;
	rdata.size = sizeof(rdata);
	transfer.source = &rdata;
	transfer.destination = destination;
	transfer.size = sizeof(rdata);
	transfer.flags = 0x44;
	sceSifWriteBackDCache(&rdata, sizeof(rdata));
	if (!sceSifSetDma(&transfer, 1))
		goto failed;
	sceSifSetReg(4, 0x10000);
	sceSifSetReg(4, 0x20000);
	sceSifSetReg(0x80000002, 0);
	sceSifSetReg(0x80000000, 0);
	return 1;
failed:
	return 0;
}

int sceSifIsAliveIop(void)
{
	int alive = sceSifGetReg(4) & 0x10000;

	return alive ? 1 : 0;
}

int sceSifSyncIop(void)
{
	if (sceSifGetReg(4) & 0x40000) {
		sceSifSetReg(4, 0x40000);
		sceTtyInit();
		return 1;
	}
	return 0;
}

extern int printf(const char *format, ...);
extern void sceSifInitRpc(int mode);
extern void sceSifExitRpc(void);

/* Pair the argument save with the load through its incoming register. */
__asm__(".macro sd first,a\n.purgem sd\n"
	".macro sd second,b\n.purgem sd\nsd \\second,\\b\nsd \\first,\\a\n"
	".macro sd link,c\n.purgem sd\n"
	".macro daddu saved,arg,z\n.purgem daddu\ndaddu \\saved,\\arg,\\z\nsd \\link,\\c\n"
	".macro lb byte,ptr\n.purgem lb\nlb \\byte,0(\\arg)\n.endm\n.endm\n.endm\n.endm\n.endm");

#define REBOOT_PREFIX "rom0:UDNL "

int sceSifRebootIop(const char *args)
{
	char buffer[80];
	const char *prefix = REBOOT_PREFIX;
	register const char *end __asm__("$4") = args;
	register char *out __asm__("$4");
	register int ch __asm__("$2");
	register unsigned int start __asm__("$2");

	ch = *end;
	if (ch) {
		end++;
		__asm__ volatile(".set push\n.set noreorder\n.align 3\n"
				 "1:\n\tlb %0,0(%1)\n\tnop\n\tnop\n\tnop\n\tnop\n\t"
				 "bnezl %0,1b\n\taddiu %1,%1,1\n.set pop"
				 : "=&r"(ch), "+r"(end) : : "memory");
	}
	/* Include the prefix and terminating zero in the argument length. */
	__asm__("addiu %0,%1,-%2\n"
		".macro daddu dst,src,z\n.purgem daddu\n"
		".macro lui reg,hi\n.purgem lui\nlui \\reg,\\hi\ndaddu \\dst,\\src,\\z\n.endm\n.endm"
		: "=r"(start) : "r"(args), "i"(sizeof(REBOOT_PREFIX)));
	if ((unsigned int)end - start > sizeof(buffer)) {
		printf("too long parameter '%s'\n", args);
		return 0;
	}
	sceSifInitRpc(0);
	sceSifExitRpc();
	/* Append the prefix and argument using the EE short loop delay slots. */
	__asm__ volatile(".set push\n.set noreorder\n"
			 "lb $3,0(%1)\n\tdaddu %0,%3,$0\n\tbeqz $3,2f\n\tlbu $5,0(%1)\n\t.align 3\n"
			 "1:\n\tsb $5,0(%0)\n\taddiu %1,%1,1\n\taddiu %0,%0,1\n\t"
			 "lb $2,0(%1)\n\tnop\n\tbnez $2,1b\n\tlbu $5,0(%1)\n"
			 "2:\n\tlb $2,0(%2)\n\tbeqz $2,4f\n\tlbu $3,0(%2)\n\t.align 3\n"
			 "3:\n\tsb $3,0(%0)\n\taddiu %2,%2,1\n\taddiu %0,%0,1\n\t"
			 "lb $2,0(%2)\n\tnop\n\tbnez $2,3b\n\tlbu $3,0(%2)\n"
			 "4:\n.set pop" : "=&r"(out), "+r"(prefix), "+r"(args)
			 : "r"(buffer) : "$2", "$3", "$5", "memory");
	*out = 0;
	return sceSifResetIop(buffer, 0);
}
__asm__(".text\n.align 3");
__asm__(".section .rodata\n.align 4\n.previous");
