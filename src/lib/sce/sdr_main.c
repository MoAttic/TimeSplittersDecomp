typedef void (*callback)(void *);
extern callback gEnd_func __attribute__((section(".data")));

#include "include/syscall.h"

extern char gCd[40];
extern const char sdBindError[];
extern int printf(const char *format, ...);
extern void sceSifInitRpc(int mode);
extern int sceSifBindRpc(void *client, unsigned int id, int mode);
extern void FlushCache(int mode);

int sceSdRemoteInit(void)
{
	register int delay __asm__("$2");
	register char *client __asm__("$18") = gCd;

	sceSifInitRpc(0);
	do {
		if (sceSifBindRpc(gCd, 0x80000701, 0) < 0) {
			printf(sdBindError);
			for (;;)
				;
		}
		delay = 10000;
		RPC_BIND_DELAY(delay);
		/* Read the server pointer only after the IOP binding delay. */
		__asm__ volatile("" : "+r"(client) : : "memory");
	} while (!*(int *)(client + 36));
	FlushCache(0);
	return 1;
}

struct sd_transfer {
	void *source;
	void *destination;
	int size;
	int attr;
};

extern struct sd_transfer transData __asm__("transData.6");
extern int sceSifSetDma(struct sd_transfer *transfer, int count);
extern int sceSifDmaStat(int id);

/* The EE issues the source store before saving the link register.
   Pair the destination store with the argument move. */
__asm__(".macro save_link\n.macro sd reg,slot\n.purgem sd\n"
	".ifc \\reg,$31\n"
	".macro daddu saved,arg,zero\n.purgem daddu\n"
	".macro sw source,addr\n.purgem sw\nsw \\source,\\addr\n"
	"daddu \\saved,\\arg,\\zero\nsd \\reg,\\slot\n"
	".macro sw dest,offset\n.purgem sw\n"
	".macro daddu out,base,z\n.purgem daddu\n"
	"daddu \\out,\\base,\\z\nsw \\dest,\\offset\n.endm\n.endm\n.endm\n.endm\n"
	".else\nsd \\reg,\\slot\nsave_link\n.endif\n.endm\n.endm\nsave_link");

int sceSdTransToIOP(void *src, void *dst, int size, int wait)
{
	int id;

	transData.source = src;
	transData.destination = dst;
	transData.size = size;
	transData.attr = 0;
	id = sceSifSetDma(&transData, 1);
	if (wait == 1)
		while (sceSifDmaStat(id) >= 0)
			;
	return id ? 0 : -1;
}

__asm__(".purgem save_link");

void sceSdCallBack(callback func)
{
	gEnd_func = func;
}

extern void (*_sce_sdr_gDMA0CB)(void) __attribute__((section(".data")));
extern void (*_sce_sdr_gDMA1CB)(void) __attribute__((section(".data")));
extern void (*_sce_sdr_gIRQCB)(void) __attribute__((section(".data")));
extern void (*_sce_sdr_transIntr0Hdr)(int, void *) __attribute__((section(".data")));
extern void (*_sce_sdr_transIntr1Hdr)(int, void *) __attribute__((section(".data")));
extern void (*_sce_sdr_spu2IntrHdr)(int, void *) __attribute__((section(".data")));
extern void *_sce_sdr_transIntr0Arg __attribute__((section(".data")));
extern void *_sce_sdr_transIntr1Arg __attribute__((section(".data")));
extern void *_sce_sdr_spu2IntrArg __attribute__((section(".data")));
extern int sbuff[16];
extern int sceSifCallRpc(void *client, int number, int mode, void *send, int size,
			 void *recv, int recv_size, callback end, void *arg);

/* Interleave buffer address setup with the variable argument saves. */
__asm__(".macro subu stack,src,size\n.purgem subu\n.macro lui p,hi\n.purgem lui\n"
	"lui \\p,\\hi\nsubu \\stack,\\src,\\size\n.endm\n.endm\n.macro sd reg,slot\n"
	".purgem sd\n.macro addiu d,p,lo\n.purgem addiu\naddiu \\d,\\p,\\lo\n"
	"sd \\reg,\\slot\n.endm\n.endm");

int sceSdRemote(int wait, ...)
{
	register int command __asm__("$8");
	register callback end __asm__("$11") = 0;
	register int mode __asm__("$9") = wait;
	register int result __asm__("$17");
	register int *out __asm__("$6");
	register int i __asm__("$4");
	register char *args __asm__("$5") = sceArgs(__builtin_next_arg(wait));

	register int *base __asm__("$3");
	register unsigned int page __asm__("$2");
	register unsigned int saved __asm__("$16");
	register unsigned int client __asm__("$10");
	unsigned int frame[4];

	__asm__("lui %0,%%hi(sbuff)" : "=r"(page));
	__asm__("addiu %0,%1,%%lo(sbuff)" : "=r"(base) : "r"(page));
	args += 8;
	__asm__("" : "+r"(args));
	__asm__("daddu %0,%1,$0" : "=r"(saved) : "r"(page));
	out = base + 1;
	__asm__("lui %0,%%hi(gCd)" : "=r"(client) : "r"(mode));
	__asm__("" : "=m"(frame) : "r"(end));

	i = 5;
	__asm__("" : "+r"(base), "+r"(mode) : "r"(i));

	__asm__ volatile("sw %0,%%lo(sbuff)(%1)" : : "r"(base), "r"(page) : "memory");

	command = *(int *)(args - 8);
	/* Advance the destination in the loop branch delay slot. */
	__asm__(".macro sw reg,slot\n.purgem sw\nsw \\reg,\\slot\n.macro addu d,p,n\n"
		".purgem addu\nnop\n.macro nop \n.purgem nop\naddu \\d,\\p,\\n\n.endm\n.endm\n"
		".endm");
	for (; i >= 0; i--) {
		args += 8;
		*out++ = *(int *)(args - 8);
	}
	if (!mode) {
		mode = 1;
		end = gEnd_func;
	} else {
		mode = 0;
	}
	if (command == 0x8110) {
		register int channel __asm__("$2");
		register int fn __asm__("$3");
		__asm__ volatile("addiu %0,%1,%%lo(sbuff)" : "=r"(base) : "r"(saved));
		channel = base[1];
		fn = base[2];

		if (!channel)
			_sce_sdr_gDMA0CB = (void (*)(void))fn;
		else
			_sce_sdr_gDMA1CB = (void (*)(void))fn;
	} else if (command == 0x8120) {
		register int *irq __asm__("$2");
		register unsigned int irqPage __asm__("$4");
		register int fn __asm__("$3");
		__asm__ volatile("addiu %0,%1,%%lo(sbuff)" : "=r"(irq) : "r"(saved));
		__asm__ volatile("lui %0,%%hi(_sce_sdr_gIRQCB)" : "=r"(irqPage) : : "memory");
		fn = irq[1];
		__asm__(".macro sw r,slot\n.purgem sw\nsw \\r,%lo(_sce_sdr_gIRQCB)($4)\n.endm");
		*(int *)irqPage = fn;
	} else if (command == 0x8160) {
		register void *arg __asm__("$4");
		__asm__ volatile("addiu %0,%1,%%lo(sbuff)" : "=r"(base) : "r"(saved));
		arg = (void *)base[3];
		if (!base[1]) {
			register int fn __asm__("$3");
			register unsigned int hdr __asm__("$5"), param __asm__("$2");
			__asm__ volatile("lui %0,%%hi(_sce_sdr_transIntr0Hdr)" : "=r"(hdr) : : "memory");
			fn = base[2];
			__asm__ volatile("lui %0,%%hi(_sce_sdr_transIntr0Arg)" : "=r"(param) : : "memory");
			__asm__ volatile("sw %0,%%lo(_sce_sdr_transIntr0Arg)(%1)" : : "r"(arg), "r"(param) : "memory");
			__asm__(".macro sw r,slot\n.purgem sw\nsw \\r,%lo(_sce_sdr_transIntr0Hdr)($5)\n.endm");
			*(int *)hdr = fn;
		} else {
			register int fn __asm__("$3");
			register unsigned int hdr __asm__("$5"), param __asm__("$2");
			__asm__ volatile("lui %0,%%hi(_sce_sdr_transIntr1Hdr)" : "=r"(hdr) : : "memory");
			fn = base[2];
			__asm__ volatile("lui %0,%%hi(_sce_sdr_transIntr1Arg)" : "=r"(param) : : "memory");
			__asm__ volatile("sw %0,%%lo(_sce_sdr_transIntr1Arg)(%1)" : : "r"(arg), "r"(param) : "memory");
			__asm__(".macro sw r,slot\n.purgem sw\nsw \\r,%lo(_sce_sdr_transIntr1Hdr)($5)\n.endm");
			*(int *)hdr = fn;
		}
	} else if (command == 0x8170) {
		register unsigned int hdr __asm__("$6"), param __asm__("$2");
		register int fn __asm__("$3"), argument __asm__("$5");
		register int *spu __asm__("$4");
		__asm__ volatile("addiu %0,%1,%%lo(sbuff)" : "=r"(spu) : "r"(saved));
		__asm__ volatile("lui %0,%%hi(_sce_sdr_spu2IntrHdr)" : "=r"(hdr) : : "memory");
		argument = spu[2];
		__asm__ volatile("lui %0,%%hi(_sce_sdr_spu2IntrArg)" : "=r"(param) : : "memory");
		fn = spu[1];
		__asm__ volatile("sw %0,%%lo(_sce_sdr_spu2IntrArg)(%1)" : : "r"(argument), "r"(param) : "memory");
		__asm__ volatile("sw %0,%%lo(_sce_sdr_spu2IntrHdr)(%1)" : : "r"(fn), "r"(hdr) : "memory");
	}
	{
		register int *data __asm__("$2");
		register void *arg __asm__("$3");
		register char *rpc __asm__("$4");
		register int number __asm__("$5");
		register int flags __asm__("$6");
		register void *send __asm__("$7");
		register int size __asm__("$8");
		register void *recv __asm__("$9");
		register int length __asm__("$10");

		if (command == 0x8130) {
			__asm__ volatile("addiu %0,%1,%%lo(sbuff)" : "=r"(data) : "r"(saved));
			__asm__ volatile("lw %0,%%lo(sbuff)(%1)" : "=r"(arg) : "r"(saved) : "memory");
			number = data[1];
			__asm__ volatile("addiu %0,%1,%%lo(gCd)" : "=r"(rpc) : "r"(client) : "memory");
			send = (void *)data[2];
			__asm__ volatile("" : "+r"(send));
			flags = mode;
			__asm__ volatile("sw %0,0($sp)" : : "r"(arg), "r"(flags) : "memory");
			__asm__(".macro addu d,page,lo\n.purgem addu\naddiu \\d,\\page,%lo(sbuff)\n.endm");
			number |= 0x8130;
			size = 64;
			recv = 0;
			length = 0;
		} else if (command == 0x8140) {
			__asm__ volatile("addiu %0,%1,%%lo(sbuff)" : "=r"(send) : "r"(saved));
			__asm__ volatile("addiu %0,%1,%%lo(gCd)" : "=r"(rpc) : "r"(client));
			data = (int *)((int *)send)[2];
			number = ((int *)send)[1];
			sceSifCallRpc(rpc, number | 0x8140, mode, send, 64, data, 64, end, data);
			/* This command returns the incoming saved register. */
			__asm__("" : "=r"(result));
			return result;
		} else {
			/* The one-shot addu above relocates this immediate to %lo(sbuff). */
			data = (int *)(saved + 1);
			__asm__ volatile("addiu %0,%1,%%lo(gCd)" : "=r"(rpc) : "r"(client));
			send = data;
			__asm__ volatile("" : "+r"(send));
			number = command;
			flags = mode;
			__asm__ volatile("sw %0,0($sp)" : : "r"(data), "r"(flags), "r"(number), "r"(send) : "memory");
			size = 64;
			__asm__ volatile("" : "+r"(size));
			recv = send;
			length = 16;
		}
		/* Both paths have already stored the ninth RPC argument. */
		__asm__ volatile(".macro sw arg,slot\n.purgem sw\nnop\n.endm" : : "r"(length));
		sceSifCallRpc(rpc, number, flags, send, size, recv, length, end, 0);
	}
	__asm__("lw %0,%%lo(sbuff)(%1)" : "=r"(result) : "r"(saved) : "memory");
	return result;
}
__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/sce/sdr_main.c.0/data.s\"");
#ifdef VERSION_EU
__asm__(".include \"asm/data/lib/sce/sdr_main.c.0/rodata.s\"");
#endif
__asm__(".include \"asm/data/lib/sce/sdr_main.c.0/bss.s\"");
