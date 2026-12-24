#include "../../../include/sdr_main.h"
#include "../../../include/libc_stdio.h"

#include "include/syscall.h"
#include "../../../include/sce_sif.h"

#include "../../../include/sifrpc.h"
#include "../../../include/game_libc.h"

static char __ps2_libinfo__[16] __attribute__((section(".data"))) = "PsIIlibsdr  1620";
sdrMainCallback gEnd_func __attribute__((section(".data"))) = 0;
char gCd[40] __attribute__((section(".data"), aligned(8))) = {0};

struct sd_transfer transData __attribute__((section(".bss"))) = {0};
static char unused[304] __attribute__((section(".bss"))) = {0};
int sbuff[16] __attribute__((section(".bss"))) = {0};

#ifdef VERSION_EU
const char sdBindError[16] = "error \n";
#endif

/**
 * Reads the server address of a bound sound driver RPC client.
 * @behavior Returns the word at byte 36 of the client work area, which sceSifBindRpc leaves 0 until the server is
 * found.
 * @param client RPC client work area, gCd.
 * @return the IOP server data address, or 0 if the bind has not found it.
 */
static inline int boundServer(const char *client)
{
	return *(const int *)(client + 36);
}

/**
 * Binds the EE to the IOP sound driver server.
 * @behavior Calls sceSifInitRpc, then binds gCd to server 0x80000701, retrying
 * after a delay until the server exists, and flushes the cache. A failed bind
 * request prints an error and hangs.
 * @return always 1.
 * @hazard Blocks forever if the IOP driver is not loaded.
 */
int sceSdRemoteInit(void)
{
	sceSifInitRpc(0);
	do {
		int delay;

		if (sceSifBindRpc(gCd, 0x80000701, 0) < 0) {
			printf(sdBindError);
			for (;;)
				;
		}
		delay = 10000;
		while (delay--)
			;
	} while (!boundServer(gCd));
	FlushCache(0);
	return 1;
}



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

/**
 * Copies a block from EE memory to IOP memory by SIF DMA.
 * @behavior Queues one transfer through the shared transData descriptor. No
 * cache write back is done; callers MUST do it first. Not reentrant.
 * @param src EE source address.
 * @param dst IOP destination address.
 * @param size bytes to copy.
 * @param wait 1 polls until the transfer finishes; any other value returns at
 * once.
 * @return 0 if queued, -1 if the DMA was refused.
 */
int sceSdTransToIOP(void *src, void *dst, int size, int wait)
{
	int id;

	transData.source = src;
	transData.destination = dst;
	transData.size = size;
	transData.attr = 0;
	id = sceSifSetDma((struct dma_transfer *)&transData, 1);
	if (wait == 1)
		while (sceSifDmaStat(id) >= 0)
			;
	return id ? 0 : -1;
}

__asm__(".purgem save_link");

/**
 * Sets the completion callback of non-blocking sound calls.
 * @behavior Stored in gEnd_func and picked up by later sceSdRemote calls with
 * wait 0.
 * @param func callback run in interrupt context, or null to disable.
 */
void sceSdCallBack(sdrMainCallback func)
{
	gEnd_func = func;
}


/* Interleave buffer address setup with the variable argument saves. */
__asm__(".macro subu stack,src,size\n.purgem subu\n.macro lui p,hi\n.purgem lui\n"
	"lui \\p,\\hi\nsubu \\stack,\\src,\\size\n.endm\n.endm\n.macro sd reg,slot\n"
	".purgem sd\n.macro addiu d,p,lo\n.purgem addiu\naddiu \\d,\\p,\\lo\n"
	"sd \\reg,\\slot\n.endm\n.endm");

/**
 * Sends one sound driver command to the IOP over RPC.
 * @behavior Reads the command and six following words from the varargs into
 * sbuff[1..6]; the RPC function number is the command. 0x8110, 0x8120, 0x8160
 * and 0x8170 also record EE callbacks before being sent: DMA channel and
 * handler; IRQ handler; channel, handler and argument of a transfer interrupt;
 * SPU2 handler and argument.
 * @behavior 0x8130 ORs sbuff[1] into the number, sends 64 bytes from the
 * address in sbuff[2] and receives nothing. 0x8140 ORs in sbuff[1], sends
 * sbuff and receives 64 bytes at the address in sbuff[2]. Other commands send
 * 64 bytes of sbuff and receive 16 bytes into it.
 * @param wait nonzero blocks until the IOP replies; 0 returns at once and runs
 * the sceSdCallBack handler on completion.
 * @return sbuff[0] after the call: the first reply word of an ordinary
 * blocking command. It is the address of sbuff for 0x8130, and not a result
 * when wait is 0.
 * @bug 0x8140 returns an unset saved register.
 * @hazard All calls share sbuff and gCd, so the function is not reentrant. The
 * RPC status is ignored.
 */
int sceSdRemote(int wait, ...)
{
	int command;
	sdrMainCallback end = 0;
	register int mode __asm__("$9") = wait;
	register int result __asm__("$17");
	register int *out __asm__("$6");
	int i;
	register char *args __asm__("$5") = sceArgs(__builtin_next_arg(wait));

	int *base;
	unsigned int page;
	unsigned int saved;
	unsigned int client;
	unsigned int frame[4];

	__asm__("lui %0,%%hi(sbuff)" : "=r"(page));
	__asm__("addiu %0,%1,%%lo(sbuff)" : "=r"(base) : "r"(page));
	args += 8;
	__asm__("daddu %0,%1,$0" : "=r"(saved) : "r"(page));
	out = base + 1;
	__asm__("lui %0,%%hi(gCd)" : "=r"(client) : "r"(mode));

	i = 5;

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
		int channel;
		register int fn __asm__("$3");
		__asm__ volatile("addiu %0,%1,%%lo(sbuff)" : "=r"(base) : "r"(saved));
		channel = base[1];
		fn = base[2];

		if (!channel)
			_sce_sdr_gDMA0CB = (void (*)(void))fn;
		else
			_sce_sdr_gDMA1CB = (void (*)(void))fn;
	} else if (command == 0x8120) {
		int *irq;
		unsigned int irqPage;
		int fn;
		__asm__ volatile("addiu %0,%1,%%lo(sbuff)" : "=r"(irq) : "r"(saved));
		__asm__ volatile("lui %0,%%hi(_sce_sdr_gIRQCB)" : "=r"(irqPage) : : "memory");
		fn = irq[1];
		__asm__(".macro sw r,slot\n.purgem sw\nsw \\r,%lo(_sce_sdr_gIRQCB)($4)\n.endm");
		*(int *)irqPage = fn;
	} else if (command == 0x8160) {
		void *arg;
		__asm__ volatile("addiu %0,%1,%%lo(sbuff)" : "=r"(base) : "r"(saved));
		arg = (void *)base[3];
		if (!base[1]) {
			int fn;
			register unsigned int hdr __asm__("$5"), param;
			__asm__ volatile("lui %0,%%hi(_sce_sdr_transIntr0Hdr)" : "=r"(hdr) : : "memory");
			fn = base[2];
			__asm__ volatile("lui %0,%%hi(_sce_sdr_transIntr0Arg)" : "=r"(param) : : "memory");
			__asm__ volatile("sw %0,%%lo(_sce_sdr_transIntr0Arg)(%1)" : : "r"(arg), "r"(param) : "memory");
			__asm__(".macro sw r,slot\n.purgem sw\nsw \\r,%lo(_sce_sdr_transIntr0Hdr)($5)\n.endm");
			*(int *)hdr = fn;
		} else {
			int fn;
			register unsigned int hdr __asm__("$5"), param;
			__asm__ volatile("lui %0,%%hi(_sce_sdr_transIntr1Hdr)" : "=r"(hdr) : : "memory");
			fn = base[2];
			__asm__ volatile("lui %0,%%hi(_sce_sdr_transIntr1Arg)" : "=r"(param) : : "memory");
			__asm__ volatile("sw %0,%%lo(_sce_sdr_transIntr1Arg)(%1)" : : "r"(arg), "r"(param) : "memory");
			__asm__(".macro sw r,slot\n.purgem sw\nsw \\r,%lo(_sce_sdr_transIntr1Hdr)($5)\n.endm");
			*(int *)hdr = fn;
		}
	} else if (command == 0x8170) {
		unsigned int hdr, param;
		register int fn __asm__("$3"), argument;
		int *spu;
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
		void *arg;
		char *rpc;
		int number;
		int flags;
		void *send;
		int size;
		void *recv;
		int length;

		if (command == 0x8130) {
			__asm__ volatile("addiu %0,%1,%%lo(sbuff)" : "=r"(data) : "r"(saved));
			__asm__ volatile("lw %0,%%lo(sbuff)(%1)" : "=r"(arg) : "r"(saved) : "memory");
			number = data[1];
			__asm__ volatile("addiu %0,%1,%%lo(gCd)" : "=r"(rpc) : "r"(client) : "memory");
			send = (void *)data[2];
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
;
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
