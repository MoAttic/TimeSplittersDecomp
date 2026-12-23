#include "../../../include/ps2regs.h"
#include "include/syscall.h"

struct channel {
	volatile int control;
	int pad0[3];
	void *volatile address;
	int pad1[3];
	volatile int count;
	int pad2[3];
	void *tag;
};

struct environment {
	unsigned char stall_source, stall_dest, fifo, release;
	unsigned short priority, enabled, skip, transfer;
	unsigned int ring_base, ring_size;
};

extern struct channel *dch[10];
extern int sceDmaDebugMode __attribute__((section(".data")));
extern struct environment sceDmaCurrentEnv;

extern int printf(const char *format, ...);

void memclr(unsigned char *p, int count)
{
	register int size __asm__("$2");

	if (count == 0)
		return;
	size = count - 1;
	do {
		*p = 0;
		size--;
		PAD_SHORT_LOOP(size);
		p++;
	} while (size != -1);
}

struct channel *sceDmaGetChan(int index)
{
	if ((unsigned int)index < 10)
		return dch[index];
	return 0;
}

extern int isclr[10];
extern int sceDmaPutEnv(struct environment *env);

int sceDmaReset(int enable)
{
	struct environment env;
	volatile unsigned int *control = (volatile unsigned int *)EE_D_CTRL;
	register volatile unsigned int *status __asm__("$3");
	unsigned int previous = *control & 1;
	int i;
	register int one __asm__("$3");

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

int sceDmaDebug(int mode)
{
	int old = sceDmaDebugMode;

	sceDmaDebugMode = mode;
	return old;
}

extern unsigned char ststbl[10], stdtbl[10], mfdtbl[10];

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

__asm__(".purgem dma_offset");

struct environment *sceDmaGetEnv(struct environment *env)
{
	*env = sceDmaCurrentEnv;
	return env;
}

void *sceDmaPutStallAddr(void *address)
{
	void *volatile *reg = (void *volatile *)0x1000e060;
	void *old = *reg;

	if (address != (void *)-1)
		*reg = address;
	return old;
}

const char dmaTimeout[] __attribute__((aligned(8))) = "libdma: sync timeout\n";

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

static inline void waitChannel(struct channel *chan)
{
	int retry = 0x1000000;

	while (chan->control & 0x100)
		checkTimeout(chan, --retry);
}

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

void sceDmaRecv(struct channel *chan)
{
	register int control __asm__("$2");

	waitChannel(chan);
	control = chan->control;
	chan->count = 0;
	control = (control & ~12) | 4;
	chan->control = (control & ~1) | 0x100;
}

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

void sceDmaSendM(void)
{
	printf("DSendM: not installed yet. sorry\n");
}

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

int sceDmaSyncN(void)
{
	printf("DSyncN: not installed yet. sorry\n");
	return 0;
}

void sceDmaLastSyncTime(void)
{
	printf("DLastSyncTime: not installed yet. sorry\n");
}

int sceDmaPause(struct channel *chan)
{
	int control = chan->control;

	chan->control = control & ~0x100;
	return ((unsigned int)(unsigned int)control >> 8) & 1;
}

int sceDmaRestart(struct channel *chan)
{
	int control = chan->control;

	chan->control = control & ~0x100;
	return ((unsigned int)(unsigned int)control >> 8) & 1;
}

int sceDmaCallback(void)
{
	printf("DCallback: not installed yet. sorry\n");
	return 0;
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/sce/libdma.c.0/data.s\"");
__asm__(".section .rodata\n.align 3\n.previous");
