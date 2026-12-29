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

	sceSifStopDma();
	destination = sceSifGetReg(0x80000000);
	rdata.mode = mode;
	for (length = 0; args[length]; length++)
		rdata.args[length] = args[length];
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
	if (sceSifSetDma(&transfer, 1)) {
		sceSifSetReg(4, 0x10000);
		sceSifSetReg(4, 0x20000);
		sceSifSetReg(0x80000002, 0);
		sceSifSetReg(0x80000000, 0);
		return 1;
	}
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
	char *end;

	for (end = (char *)args; *end; end++)
		;
	/* The size of the prefix counts the terminating zero. */
	if (sizeof(REBOOT_PREFIX) + end - args > sizeof(buffer)) {
		printf("too long parameter '%s'\n", args);
		return 0;
	}
	sceSifInitRpc(0);
	sceSifExitRpc();
	end = buffer;
	while (*prefix)
		*end++ = *prefix++;
	while (*args)
		*end++ = *args++;
	*end = 0;
	return sceSifResetIop(buffer, 0);
}
