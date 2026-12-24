#include "../../../include/iopreset.h"
#include "../../../include/libc_stdio.h"
#include "../../../include/sifcmd.h"
#include "../../../include/sifrpc.h"
#include "../../../include/tty.h"

/**
 * SIF command packet that resets the IOP.
 *
 * @behavior MUST match the command layout the IOP reads.
 */
struct reset_packet {
	/** Packet size in bytes. */
	unsigned long long size : 8;
	/** Extra DMA size, set to 0. */
	unsigned long long extra : 24;
	/** Destination of extra data, set to 0. */
	unsigned int destination;
	/** SIF command id, 0x80000003. */
	int command;
	/** Not used by this file. */
	int reserved;
	/** Length of args without a terminator. */
	int length;
	/** Reset mode flags. */
	int mode;
	/** Reset argument string. */
	char args[80];
};

/**
 * One SIF DMA request.
 *
 * @behavior Passed to sceSifSetDma.
 */
struct dma_transfer {
	/** EE source address. */
	void *source;
	/** IOP destination address. */
	int destination;
	/** Byte count. */
	int size;
	/** SIF DMA tag flags. */
	int flags;
};

static struct reset_packet rdata __attribute__((section(".bss"))) = {0};

/**
 * Sends a reset command to the IOP.
 *
 * @behavior MUST stop SIF DMA, queue the command packet and clear the SIF state flags so the
 *   link is set up again.
 * @param args reset argument string, shorter than 80 characters
 * @param mode reset mode flags passed to the IOP
 * @return 1 when the packet was queued, 0 when the DMA request failed
 * @hazard The argument copy has no bounds check and writes no terminator.
 */
int sceSifResetIop(const char *args, int mode)
{
	struct dma_transfer transfer;
	int destination;
	int length;
	const char *source;
	char *target;
	struct reset_packet *packet;
	register int byte __asm__("$4");
	int reg;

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
		target = packet->args;
		source = args;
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

/**
 * Tests whether the IOP SIF link is initialised.
 *
 * @behavior MUST read bit 0x10000 of SIF register 4.
 * @return 1 when the bit is set, else 0
 */
int sceSifIsAliveIop(void)
{
	int alive = sceSifGetReg(4) & 0x10000;

	return alive ? 1 : 0;
}

/**
 * Polls for the end of an IOP reboot.
 *
 * @behavior MUST, once bit 0x40000 of SIF register 4 is set, write it back and reopen the TTY.
 * @return 1 when the reboot has finished, else 0
 */
int sceSifSyncIop(void)
{
	if (sceSifGetReg(4) & 0x40000) {
		sceSifSetReg(4, 0x40000);
		sceTtyInit();
		return 1;
	}
	return 0;
}


/* Pair the argument save with the load through its incoming register. */
__asm__(".macro sd first,a\n.purgem sd\n"
	".macro sd second,b\n.purgem sd\nsd \\second,\\b\nsd \\first,\\a\n"
	".macro sd link,c\n.purgem sd\n"
	".macro daddu saved,arg,z\n.purgem daddu\ndaddu \\saved,\\arg,\\z\nsd \\link,\\c\n"
	".macro lb byte,ptr\n.purgem lb\nlb \\byte,0(\\arg)\n.endm\n.endm\n.endm\n.endm\n.endm");

#define REBOOT_PREFIX "rom0:UDNL "

/**
 * Reboots the IOP with a replacement image.
 *
 * @behavior MUST reset the SIF RPC layer and send "rom0:UDNL " followed by the argument to
 *   sceSifResetIop with mode 0.
 * @param args image path and options, at most 69 characters
 * @return the sceSifResetIop result, or 0 when the argument is too long
 */
int sceSifRebootIop(const char *args)
{
	char buffer[80];
	const char *prefix = REBOOT_PREFIX;
	register const char *end __asm__("$4") = args;
	register char *out;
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
