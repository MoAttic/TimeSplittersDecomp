#include "../../../include/libdma.h"
#include "../../../include/ps2regs.h"
#include "include/syscall.h"

#include "../../../include/libdma_layout.h"



#include "../../../include/libc_stdio.h"

/**
 * Register block addresses of the ten DMA channels.
 *
 * @behavior Values MUST stay in channel number order to match dch.
 */
enum dma_channel_address {
	/** VIF0 channel. */
	DMA_VIF0 = 0x10008000,
	/** VIF1 channel. */
	DMA_VIF1 = 0x10009000,
	/** GIF channel. */
	DMA_GIF = 0x1000a000,
	/** From the IPU channel. */
	DMA_FROM_IPU = 0x1000b000,
	/** To the IPU channel. */
	DMA_TO_IPU = 0x1000b400,
	/** SIF0 channel. */
	DMA_SIF0 = 0x1000c000,
	/** SIF1 channel. */
	DMA_SIF1 = 0x1000c400,
	/** SIF2 channel. */
	DMA_SIF2 = 0x1000c800,
	/** From the scratchpad channel. */
	DMA_FROM_SPR = 0x1000d000,
	/** To the scratchpad channel. */
	DMA_TO_SPR = 0x1000d400
};

struct channel *dch[10] = {
	(struct channel *)DMA_VIF0, (struct channel *)DMA_VIF1,
	(struct channel *)DMA_GIF, (struct channel *)DMA_FROM_IPU,
	(struct channel *)DMA_TO_IPU, (struct channel *)DMA_SIF0,
	(struct channel *)DMA_SIF1, (struct channel *)DMA_SIF2,
	(struct channel *)DMA_FROM_SPR, (struct channel *)DMA_TO_SPR
};
int sceDmaDebugMode __attribute__((section(".data"))) = 0;
/* The library stamp has no terminator. */
static char __ps2_libinfo__[16] __attribute__((section(".data"), aligned(8))) = "PsIIlibdma  1620";
int isclr[10] = { 1, 1, 1, 1, 1, 0, 0, 0, 1, 1 };
unsigned char ststbl[10] __attribute__((aligned(8))) = { 0, 0, 0, 3, 0, 1, 0, 0, 2, 0 };
unsigned char stdtbl[10] __attribute__((aligned(8))) = { 0, 1, 2, 0, 0, 0, 3, 0, 0, 0 };
unsigned char mfdtbl[10] __attribute__((aligned(8))) = { 0, 2, 3, 0, 0, 0, 0, 0, 0, 0 };
struct environment sceDmaCurrentEnv __attribute__((section(".data"), aligned(8))) = {0};

/**
 * Zeroes a byte range.
 *
 * @behavior MUST store exactly count zero bytes.
 * @param p first byte
 * @param count byte count, 0 or more
 */
void memclr(unsigned char *p, int count)
{
	while (count--)
		*p++ = 0;
}

/**
 * Looks up the register block of a DMA channel.
 *
 * @behavior MUST reject numbers above 9.
 * @param index channel number, 0 to 9
 * @return the channel registers, or NULL
 */
struct channel *sceDmaGetChan(int index)
{
	if ((unsigned int)index < 10)
		return dch[index];
	return 0;
}


/**
 * Resets the DMA controller and its default environment.
 *
 * @behavior MUST clear the registers of each channel flagged in isclr, reset the status
 *   register and load a zeroed environment.
 * @param enable 1 enables the controller afterwards; other values do not set the enable bit
 * @return the previous enable bit of D_CTRL
 */
int sceDmaReset(int enable)
{
	struct environment env;
	volatile unsigned int *control = (volatile unsigned int *)EE_D_CTRL;
	volatile unsigned int *status;
	unsigned int previous = *control & 1;
	int i;
	int one;

	for (i = 0; i < 10; i++) {
		if (isclr[i]) {
			volatile unsigned int *regs = (volatile unsigned int *)dch[i];
			regs[32] = 0;
			regs[0] = 0;
			regs[12] = 0;
			regs[4] = 0;
			regs[20] = 0;
			regs[16] = 0;
		}
	}
	status = (volatile unsigned int *)EE_D_STAT;
	*status = 0xff1f;
	*status &= 0xff1f0000;
	memclr((unsigned char *)&env, sizeof(env));
	sceDmaPutEnv(&env);
	one = 1;
	if (enable == one) {
		register volatile unsigned int *dma __asm__("$3") = control;
		__asm__("" : "+r"(dma));
		*dma |= 1;
	}
	return previous;
}

/**
 * Sets the DMA library debug mode.
 *
 * @behavior MUST only replace the stored mode.
 * @param mode new mode
 * @return the previous mode
 */
int sceDmaDebug(int mode)
{
	int old = sceDmaDebugMode;

	sceDmaDebugMode = mode;
	return old;
}


/* On EE the ring base load precedes the skip store. Keep the snapshot
   address in the DMA address register until the unaligned copy starts. */
__asm__(".macro dma_offset\n.macro ori dst,base,offset\n.purgem ori\n"
	"ori \\dst,\\base,\\offset\n.ifc \\dst\\offset,$20xe030\n"
	".macro li reg,addr\n.purgem li\n"
	".macro sw value,port\n.purgem sw\nlw $6,12($9)\nsw \\value,\\port\nli \\reg,\\addr\n.endm\n.endm\n"
	".macro lui high,symbol\n.purgem lui\n"
	".macro lw ring,field\n.purgem lw\n"
	".macro ori ptr,start,low\n.purgem ori\n"
	".macro sw data,where\n.purgem sw\nsw \\data,\\where\nori \\ptr,\\start,\\low\n"
	".macro sw size,mask\n.purgem sw\nsw \\size,\\mask\nlui $3,\\symbol\n"
	".macro addiu out,tmp,lo\n.purgem addiu\naddiu \\out,$3,\\lo\n.endm\n"
	".endm\n.endm\n.endm\n.endm\n.endm\n"
	".else\ndma_offset\n.endif\n.endm\n.endm\ndma_offset");

#define COPY_PAIR(op) \
	".macro " #op " first,pos\n.purgem " #op "\n" #op " \\first,\\pos\n" \
	".macro " #op " second,next\n.purgem " #op "\n" #op " $4,\\next\n.endm\n.endm\n"
__asm__(COPY_PAIR(ldl) COPY_PAIR(ldr) COPY_PAIR(sdl) COPY_PAIR(sdr));
#undef COPY_PAIR

/**
 * Programs the common DMA controller settings.
 *
 * @behavior MUST validate every index before writing any register, then keep a copy of the
 *   environment.
 * @param env settings to apply
 * @return 0 on success, -1, -2, -3 or -4 for a bad stall source, stall drain, FIFO channel or
 *   release cycle
 */
int sceDmaPutEnv(struct environment *env)
{
	unsigned int control = *(volatile unsigned int *)EE_D_CTRL;
	unsigned int priority = *(volatile unsigned int *)EE_D_PCR;
	unsigned int skip = *(volatile unsigned int *)EE_D_SQWC;
	register unsigned int base __asm__("$6") = *(volatile unsigned int *)EE_D_RBOR;
	unsigned int size = *(volatile unsigned int *)EE_D_RBSR;

	if (env->stall_source >= 10)
		return -1;
	if (env->stall_dest >= 10)
		return -2;
	if (env->fifo >= 10)
		return -3;
	if (env->release >= 7)
		return -4;
	control = (control & ~0x30) | (ststbl[env->stall_source] << 4);
	control = (control & ~0xc0) | (stdtbl[env->stall_dest] << 6);
	control = (control & ~0x0c) | (mfdtbl[env->fifo] << 2);
	if (env->release) {
		control |= 2;
		control = (control & ~0x300) | ((env->release - 1) << 8);
	} else {
		control &= ~2;
	}
	priority = ((unsigned int)env->priority << 16) | env->enabled;
	skip = ((unsigned int)env->transfer << 16) | env->skip;
	size = env->ring_size;
	*(volatile unsigned int *)EE_D_CTRL = control;
	*(volatile unsigned int *)EE_D_PCR = priority;
	*(volatile unsigned int *)EE_D_SQWC = skip;
	base = env->ring_base;
	*(volatile unsigned int *)EE_D_RBOR = base;
	*(volatile unsigned int *)EE_D_RBSR = size;
	sceDmaCurrentEnv = *env;
	__asm__ volatile("" ::: "memory");
	return 0;
}

/**
 * Reads back the last applied DMA environment.
 *
 * @behavior MUST copy the stored environment.
 * @param env receives the copy
 * @return env
 */
struct environment *sceDmaGetEnv(struct environment *env)
{
	*env = sceDmaCurrentEnv;
	return env;
}

/**
 * Reads and optionally sets the DMA stall address.
 *
 * @behavior MUST leave D_STADR unchanged when address is (void *)-1.
 * @param address new stall address, or (void *)-1
 * @return the previous stall address
 */
void *sceDmaPutStallAddr(void *address)
{
	void *volatile *reg = (void *volatile *)0x1000e060;
	void *old = *reg;

	if (address != (void *)-1)
		*reg = address;
	return old;
}

const char dmaTimeout[] __attribute__((aligned(8))) = "libdma: sync timeout\n";

/**
 * Stops a DMA channel whose wait has run out.
 *
 * @behavior MUST, when retry is negative, print the timeout message and clear the start bit of
 *   a running channel.
 * @param chan channel being waited on
 * @param retry remaining poll count
 */
static inline void checkTimeout(struct channel *chan, int retry)
{
	if (retry < 0) {
		int control;

		printf(dmaTimeout);
		control = chan->control;
		if (((unsigned int)control >> 8) & 1) {
			register int stopped __asm__("$3");

			do {
				stopped = control & ~0x100;
				/* Pad the R5900 loop before the branch and keep the copy in its delay slot. */
				__asm__ volatile("" : : "r"(stopped), "r"((stopped >> 8) & 1));
				__asm__ volatile("nop");
				__asm__ volatile("nop");
				__asm__ volatile("nop");
				control = stopped;
			} while (((unsigned int)control >> 8) & 1);
			chan->control = stopped;
		}
	}
}

/**
 * Spins until a DMA channel is idle.
 *
 * @behavior MUST force the channel to stop after 0x1000000 polls.
 * @param chan channel registers
 */
static inline void waitChannel(struct channel *chan)
{
	int retry = 0x1000000;

	while (chan->control & 0x100)
		checkTimeout(chan, --retry);
}

/**
 * Starts a source chain transfer from memory.
 *
 * @behavior MUST wait for the channel, load the tag address, clear the word count and start in
 *   chain mode.
 * @param chan channel registers
 * @param address address of the first DMA tag
 * @note The tag register is left alone when it reads as all ones.
 */
void sceDmaSend(struct channel *chan, void *address)
{
	int control;

	waitChannel(chan);
	if ((unsigned int)chan->tag != 0xffffffffU)
		chan->tag = address;
	control = chan->control;
	chan->count = 0;
	control = (control & ~12) | 4;
	chan->control = control | 0x101;
}

/**
 * Starts a normal transfer from memory.
 *
 * @behavior MUST wait for the channel, load address and count and start in normal mode.
 * @param chan channel registers
 * @param address source address
 * @param count transfer size in quadwords
 * @note The memory address register is left alone when it reads as all ones.
 */
void sceDmaSendN(struct channel *chan, void *address, int count)
{
	int control;

	waitChannel(chan);
	if ((unsigned int)chan->address != 0xffffffffU)
		chan->address = address;
	control = chan->control;
	chan->count = count;
	control &= ~12;
	chan->control = control | 0x101;
}

/**
 * Starts an interleaved transfer from memory.
 *
 * @behavior MUST wait for the channel, load address and count and start in interleave mode.
 * @param chan channel registers
 * @param address source address
 * @param count transfer size in quadwords
 * @note The memory address register is left alone when it reads as all ones.
 */
void sceDmaSendI(struct channel *chan, void *address, int count)
{
	int control;

	waitChannel(chan);
	if ((unsigned int)chan->address != 0xffffffffU)
		chan->address = address;
	control = chan->control;
	chan->count = count;
	control = (control & ~12) | 8;
	chan->control = control | 0x101;
}

/**
 * Starts a destination chain transfer into memory.
 *
 * @behavior MUST wait for the channel, clear the word count and start in chain mode.
 * @param chan channel registers
 */
void sceDmaRecv(struct channel *chan)
{
	register int control __asm__("$2");

	waitChannel(chan);
	control = chan->control;
	chan->count = 0;
	control = (control & ~12) | 4;
	chan->control = (control & ~1) | 0x100;
}

/**
 * Starts a normal transfer into memory.
 *
 * @behavior MUST wait for the channel, load address and count and start in normal mode.
 * @param chan channel registers
 * @param address destination address
 * @param count transfer size in quadwords
 * @note The memory address register is left alone when it reads as all ones.
 */
void sceDmaRecvN(struct channel *chan, void *address, int count)
{
	int control;

	waitChannel(chan);
	if ((unsigned int)chan->address != 0xffffffffU)
		chan->address = address;
	control = chan->control;
	chan->count = count;
	control &= ~12;
	chan->control = (control & ~1) | 0x100;
}

/**
 * Starts an interleaved transfer into memory.
 *
 * @behavior MUST wait for the channel, load address and count and start in interleave mode.
 * @param chan channel registers
 * @param address destination address
 * @param count transfer size in quadwords
 * @note The memory address register is left alone when it reads as all ones.
 */
void sceDmaRecvI(struct channel *chan, void *address, int count)
{
	register int control __asm__("$2");

	waitChannel(chan);
	if ((unsigned int)chan->address != 0xffffffffU)
		chan->address = address;
	control = chan->control;
	chan->count = count;
	control = (control & ~12) | 8;
	chan->control = (control & ~1) | 0x100;
}

/**
 * Placeholder for a transfer mode that is not installed.
 *
 * @behavior MUST only print a notice.
 */
void sceDmaSendM(void)
{
	printf("DSendM: not installed yet. sorry\n");
}

/**
 * Waits for or polls the end of a transfer.
 *
 * @behavior MUST return at once when mode is 1; otherwise wait and force a stop on timeout.
 * @param chan channel registers
 * @param mode 1 polls, any other value waits
 * @param retry maximum poll count, 0 selects 0x1000000
 * @return in poll mode the start bit (1 busy), else 0
 */
int sceDmaSync(struct channel *chan, int mode, int retry)
{
	if (mode == 1)
		return ((unsigned int)chan->control >> 8) & 1;
	if (!retry)
		retry = 0x1000000;
	while (chan->control & 0x100)
		checkTimeout(chan, --retry);
	return 0;
}

/**
 * Waits for or polls a transfer reaching a memory address.
 *
 * @behavior MUST compare the channel memory address with end.
 * @param chan channel registers
 * @param end address the transfer has to reach
 * @param mode 1 polls, any other value waits
 * @param retry maximum poll count, 0 selects 0x1000000
 * @return in poll mode 1 while the address is below end, else 0
 */
int sceDmaWatch(struct channel *chan, void *end, int mode, int retry)
{
	if (mode == 1)
		return (unsigned int)chan->address < (unsigned int)end;
	if (!retry)
		retry = 0x1000000;
	while ((unsigned int)chan->address < (unsigned int)end)
		checkTimeout(chan, --retry);
	return 0;
}

/**
 * Placeholder for a multi channel wait that is not installed.
 *
 * @behavior MUST only print a notice.
 * @return always 0
 */
int sceDmaSyncN(void)
{
	printf("DSyncN: not installed yet. sorry\n");
	return 0;
}

/**
 * Placeholder for a timing query that is not installed.
 *
 * @behavior MUST only print a notice.
 */
void sceDmaLastSyncTime(void)
{
	printf("DLastSyncTime: not installed yet. sorry\n");
}

/**
 * Stops a running transfer.
 *
 * @behavior MUST clear the start bit of the channel control register.
 * @param chan channel registers
 * @return the previous start bit
 */
int sceDmaPause(struct channel *chan)
{
	int control = chan->control;

	chan->control = control & ~0x100;
	return ((unsigned int)(unsigned int)control >> 8) & 1;
}

/**
 * Restart entry point of a paused transfer.
 *
 * @behavior MUST clear the start bit of the channel control register.
 * @param chan channel registers
 * @return the previous start bit
 * @note The body is identical to sceDmaPause and does not start the transfer.
 */
int sceDmaRestart(struct channel *chan)
{
	int control = chan->control;

	chan->control = control & ~0x100;
	return ((unsigned int)(unsigned int)control >> 8) & 1;
}

/**
 * Placeholder for callback registration that is not installed.
 *
 * @behavior MUST only print a notice.
 * @return always 0
 */
int sceDmaCallback(void)
{
	printf("DCallback: not installed yet. sorry\n");
	return 0;
}
