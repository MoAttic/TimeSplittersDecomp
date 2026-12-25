#include "../../../include/graphdev.h"
#include "../../../include/ps2regs.h"
#include "../../../include/glue.h"
#include "../../../include/intr.h"
#include "../../../include/libc_stdio.h"

struct gs_params *sceGsGetGParam(void);

#ifdef OBJECT_0
/* The library stamp has no terminator. */
static char __ps2_libinfo__[16] = "PsIIlibgraph1620";

/**
 * Resets or flushes the Graphics Synthesizer and, on a full reset, programs the CRT video
 * mode.
 * @behavior With reset 0 it writes 0x200 (RESET) to GS_CSR, records interlace, mode, frame !=
 * 0 and the GS revision (GS_CSR bits 16 to 23, kept in gs_params.output), and masks every GS
 * interrupt with GsPutIMR(0xff00). If gs_params.mode is nonzero it disables INTC channel 2,
 * removes the recorded handler and clears both fields. It then calls SetGsCrt with the low bit
 * of interlace, the low byte of mode and the low bit of frame. With reset 1 it only writes
 * 0x100 (FLUSH) to GS_CSR. Any other value does nothing.
 * @param reset 0 for a full reset, 1 for a flush
 * @param interlace nonzero selects interlaced output in the recorded parameters; only bit 0
 * reaches the CRT
 * @param mode video standard; the display setup here supports 2 (NTSC) and 3 (PAL)
 * @param frame SHOULD be 0 (field mode) or 1 (frame mode): other even values record 1 but
 * program 0
 * @note The register pins reproduce the retail build, which keeps a second copy of the CRT
 * arguments. They are not hardware requirements; no plain C form tried matches.
 */
void sceGsResetGraph(short reset, short interlace, short mode, short frame)
{
	struct gs_params *p;
	/* The CRT arguments are kept in their own registers from entry. */
	register int crt_interlace __asm__("$22") = interlace;
	register int crt_mode __asm__("$20") = mode;
	register int crt_frame __asm__("$21") = frame;
	register int active __asm__("$3");

	switch (reset) {
	case 0:
		p = sceGsGetGParam();
		*(volatile unsigned long long *)EE_GS_CSR = 0x200;
		p->interlace = interlace;
		p->video = mode;
		p->output = (*(volatile unsigned long long *)EE_GS_CSR >> 16) & 0xff;
		GsPutIMR(0xff00);
		active = frame != 0;
		p->frame = active;
		if (p->mode) {
			DisableIntc(2);
			RemoveIntcHandler(2, p->handler);
			p->mode = 0;
			p->handler = 0;
		}
		SetGsCrt(crt_interlace & 1, crt_mode & 255, crt_frame & 1);
		break;
	case 1:
		*(volatile unsigned long long *)EE_GS_CSR = 0x100;
		break;
	}
}


/**
 * Gives access to the library's single record of the current video setup.
 * @behavior Returns a static record that starts as interlaced, NTSC, frame mode, revision 3,
 * with no handler. sceGsResetGraph updates it; callers see those updates through the same
 * pointer. Touches no hardware.
 * @return the shared record, never null
 */
struct gs_params *sceGsGetGParam(void)
{
	/* NTSC, interlaced, frame mode, until the first reset. */
	static struct gs_params current = { 1, 2, 1, 3, 0, 0 };

	return &current;
}

#endif

#ifdef OBJECT_1

/**
 * Resets the VIF1, VU1 and GIF transfer paths to a known idle state.
 * @behavior Resets VIF1 (VIF1_FBRST = 1), writes 2 to VIF1_ERR, sets the VU1 reset bit (0x200)
 * in the VU0 control register vi28, then writes two quadwords of VIF codes to the VIF1 FIFO
 * that set STCYCL 4/4, clear the STMASK data, STMOD, BASE, OFFSET and ITOP and unmask PATH3.
 * Finally writes 1 to GIF_CTRL to reset the GIF. Transfers in flight are lost, so callers
 * SHOULD wait for them first.
 * @note The assembly block holds sync, the vi28 access and sync.p, which C cannot express. The value passed through it is
 * pinned to register 4 because the retail code clears that register before the block.
 */
void sceGsResetPath(void)
{
	register unsigned int control __asm__("$4") = 0;
	/* Two VIF codes packets that clear the VIF1 registers. */
	static unsigned int init_vif_regs[8] __attribute__((aligned(16))) = {
		0x01000404, 0x20000000, 0x00000000, 0x05000000,
		0x06000000, 0x03000000, 0x02000000, 0x04000000,
	};

	*(volatile unsigned int *)EE_VIF1_FBRST = 1;
	*(volatile unsigned int *)EE_VIF1_ERR = 2;
	__asm__ volatile(".set push\n\t.set arch=r5900\n\t.set noreorder\n\tsync\n\t"
		"cfc2 %0,$vi28\n\tori %0,%0,0x200\n\tctc2 %0,$vi28\n\tsync.p\n\t.set pop"
		: "+r"(control) : : "memory");
	*(volatile quadword *)EE_VIF1_FIFO = ((quadword *)init_vif_regs)[0];
	*(volatile quadword *)EE_VIF1_FIFO = ((quadword *)init_vif_regs)[1];
	*(volatile unsigned int *)EE_GIF_CTRL = 1;
}

#endif

#ifdef OBJECT_2
#include "../../../include/sce_gs.h"

/* Interleave the sign extensions and saves of the EE argument registers. */
__asm__(".macro sll r3,a3,b3\n.purgem sll\nsll \\r3,\\a3,\\b3\n.macro sll r2,a2,b2\n"
	".purgem sll\nsll \\r2,\\a2,\\b2\n.macro sll r1,a1,b1\n.purgem sll\n"
	"sll \\r1,\\a1,\\b1\n.macro sll r0,a0,b0\n.purgem sll\nsll \\r0,\\a0,\\b0\n"
	".macro sll d,s,n\n.purgem sll\n.macro sd reg,slot\n.purgem sd\nsd \\reg,\\slot\n"
	"sll \\d,\\s,\\n\n.endm\n.endm\n.endm\n.endm\n.endm\n.endm\n.macro sra d2,s2,n2\n"
	".purgem sra\nsra \\d2,\\s2,\\n2\n.macro sra d1,s1,n1\n.purgem sra\n"
	"sra \\d1,\\s1,\\n1\n.macro sra d0,s0,n0\n.purgem sra\nsra \\d0,\\s0,\\n0\n"
	".macro sra dst,src,amt\n.purgem sra\n.macro sd data,addr\n.purgem sd\n"
	".macro sll out,base,bits\n.purgem sll\n.macro sd saved,loc\n.purgem sd\n"
	"sd \\saved,\\loc\n.macro sd last,offset\n.purgem sd\nsd \\last,\\offset\n"
	"sra \\dst,\\src,\\amt\nsd \\data,\\addr\nsll \\out,\\base,\\bits\ndaddu $22,$5,$0\n"
	".macro daddu env,arg,z\n.purgem daddu\ndaddu \\env,\\arg,\\z\n"
	".macro daddu fmt,color,zero\n.purgem daddu\n.endm\n.endm\n.endm\n.endm\n.endm\n"
	".endm\n.endm\n.endm\n.endm\n.endm");

/**
 * Builds a double buffer: two display environments, two draw environments and their optional
 * clear packets.
 * @behavior Fills 70 64-bit words: two display environments (5 words each), then for each
 * buffer a GIF tag, a draw environment (16 words) and a clear packet (12 words). Every
 * argument after arg_env is truncated to a signed 16-bit value. Each tag is a PACKED A+D tag
 * with EOP and 14 loops when arg_clear is nonzero, else 8. Clear packets are written only when
 * arg_clear is nonzero and paint black with depth 0 over the screen area centred on 2048,2048.
 * When the output is non-interlaced, or interlaced in frame mode, the first draw environment
 * targets the second buffer and the second display environment shows it; in other modes both
 * use page 0. Draw environment bits that sceGsSetDefDrawEnv only modifies keep their old
 * values.
 * @param arg_env The draw environment block; it MUST be 8-byte aligned and at least 560 bytes
 * @param arg_format frame buffer pixel storage format
 * @param arg_width buffer width in pixels; MUST be greater than 0
 * @param arg_height buffer height in lines
 * @param arg_test depth test method 1 to 3, or 0 to disable depth writes and always pass
 * @param arg_depth depth buffer storage format
 * @param arg_clear nonzero to append the clear packets
 * @note The register pins, empty assembly barriers, assembler macros and movn statements reproduce
 * the retail register allocation and instruction order. They are not hardware requirements.
 */
void sceGsSetDefDBuff(gs_word *arg_env, int arg_format, int arg_width, int arg_height,
		       int arg_test, int arg_depth, int arg_clear)
{
	register gs_word *env __asm__("$18");
	register int wide __asm__("$23");
	int tall;
	register int format __asm__("$22");
	int width;
	int height;
	register int test __asm__("$21");
	int depth;
	int clear;
	register int color __asm__("$5");
	register int ztest __asm__("$8");
	volatile int w, h, c;
	struct gs_params *params;
	int savedW;
	register int savedH __asm__("$6");
	int result;
	int colorArg;
	int pages;

	color = (unsigned)arg_format << 16;
	ztest = (unsigned)arg_test << 16;
	tall = (unsigned)arg_height << 16;
	wide = (unsigned)arg_width << 16;
	__asm__("" : "+r"(wide), "+r"(tall));
	clear = (unsigned)arg_clear << 16;
	__asm__("" : "+r"(color), "+r"(ztest), "+r"(tall), "+r"(wide), "+r"(clear));
	height = tall >> 16;
	__asm__("" : "+r"(height));
	width = wide >> 16;
	clear >>= 16;
	__asm__("" : "+r"(clear), "+r"(width));
	color >>= 16;
	__asm__("" : "+r"(color));
	depth = (unsigned)arg_depth << 16;
	__asm__("" : "+r"(height), "+r"(width), "+r"(clear), "+r"(color), "+r"(depth));
	format = color;
	env = arg_env;
	__asm__("" : "+r"(env));
	test = ztest >> 16;
	depth >>= 16;
	__asm__("" : "+r"(format), "+r"(env), "+r"(test), "+r"(depth));
	__asm__ volatile("" : : "r"(test), "r"(depth) : "memory");
	w = width;
	h = height;
	c = clear;
	params = sceGsGetGParam();
	sceGsSetDefDispEnv(env, format, width, height, 0, 0);
	sceGsSetDefDispEnv(env + 5, format, width, height, 0, 0);
	sceGsSetDefDrawEnv(env + 12, format, width, height, test, depth);
	sceGsSetDefDrawEnv(env + 42, format, width, height, test, depth);
	if (clear) {
		int x = 2048;
		register int y __asm__("$17");
		register int half __asm__("$2");
		__asm__ volatile("" : "+r"(tall));
		y = tall >> 17;
		y = x - y;
		__asm__ volatile("" : "+r"(y));
		half = wide >> 17;
		x -= half;

		/* Interleave the clear arguments with the stack stores. */
		__asm__(".macro addu out,base,off\n.purgem addu\n.macro sw v,slot\n.purgem sw\n"
			"sw \\v,\\slot\naddu \\out,\\base,\\off\n.macro daddu d,a,z\n.purgem daddu\n"
			".macro sw value,addr\n.purgem sw\nsw \\value,\\addr\ndaddu \\d,\\a,\\z\n.endm\n"
			".endm\n.endm\n.endm");
		sceGsSetDefClear(env + 28, test, x, y, width, height, 0, 0, 0, 0, 0);
		sceGsSetDefClear(env + 58, test, x, y, width, height, 0, 0, 0, 0, 0);
	}
	{
		/* Write one packed GIF tag for each draw environment. */
		register gs_word header, other __asm__("$6");
		gs_word reg, reg2;
		register gs_word loops __asm__("$2"), loops2 __asm__("$3");
		int count;
		gs_word ad, mask;
		quadword empty = 0;

		mask = ~32767ULL;
		*(quadword *)(env + 10) = empty;
		ad = 14;
		*(quadword *)(env + 40) = empty;
		loops2 = 8;
		header = env[10];
		loops = 8;
		__asm__ volatile("" : "+r"(header), "+r"(loops) : : "memory");
		other = env[40];
		header &= mask;
		reg = env[11];
		other &= mask;
		reg2 = env[41];
		count = c;
		__asm__ volatile("movn %0,%1,%2" : "+r"(loops) : "r"(ad), "r"(count));
		__asm__ volatile("movn %0,%1,%2" : "+r"(loops2) : "r"(ad), "r"(count));
		header |= loops;
		other |= loops2;
		loops = 0x8000;
		loops2 = ~0ULL >> 4;
		other |= loops;
		__asm__ volatile("" : "+r"(other));
		header |= loops;
		mask = ~15ULL;
		loops = 1ULL << 60;
		reg &= mask;
		__asm__ volatile("" : "+r"(reg));
		header &= loops2;
		header |= loops;
		__asm__ volatile("" : "+r"(header), "+r"(reg));
		reg |= ad;
		env[10] = header;
		__asm__ volatile("" ::: "memory");
		reg2 &= mask;
		env[11] = reg;
		__asm__ volatile("" ::: "memory");
		other &= loops2;
		other |= loops;
		__asm__ volatile("" : "+r"(other));
		reg2 |= ad;
		savedW = w;
		colorArg = format;
		__asm__ volatile("" : "+r"(colorArg) : : "memory");
		env[40] = other;
		savedH = h;
		env[41] = reg2;
	}
	result = sceGszbufaddr(colorArg, savedW, savedH);
	{
		struct gs_params *p = params;
		register struct gs_params *q __asm__("$5");
		gs_word state;
		gs_word target = 0x100000001ULL;
		gs_word filter;
		pages = result;
		state = *(gs_word *)p;
		filter = 0xffff0000ffffULL;
		if ((state & filter) != target) {
			q = params;
			__asm__("" : "+r"(q));
			if (q->interlace)
				return;
		}
	}
	{
		gs_word disp;
		gs_word draw;
		register gs_word mask __asm__("$5");
		int offset;
		pages >>= 1;
		disp = env[7];
		draw = env[12];
		offset = (unsigned)pages << 16;
		mask = ~511ULL;
		__asm__("" : "+r"(disp), "+r"(draw), "+r"(offset), "+r"(mask));
		offset >>= 16;
		draw &= mask;
		offset &= 511;
		disp &= mask;
		__asm__ volatile("" : "+r"(disp));
		pages &= 511;
		__asm__("or %0,%0,%1" : "+r"(disp) : "r"(offset));
		draw = draw | pages;
		env[12] = draw;
		__asm__ volatile("" ::: "memory");
		env[7] = disp;
	}
}

#endif

#ifdef OBJECT_3

/**
 * Shows one buffer of a double buffer and starts the GIF transfer that sets up drawing for it.
 * @behavior Uses only bit 0 of frame. Writes that display environment to the GS privileged
 * registers with sceGsPutDispEnv, then sends the matching draw packet on DMA channel 2 with
 * sceGsPutDrawEnv. Does not wait for vertical sync or for the transfer to end.
 * @param buffers a block built by sceGsSetDefDBuff; MUST be written back from the data cache
 * @param frame frame counter; even selects buffer 0, odd buffer 1
 * @return 0 once the transfer starts, -1 if DMA channel 2 never became free
 */
int sceGsSwapDBuff(char *buffers, int frame)
{
	int result;
	int index = frame & 1;

	sceGsPutDispEnv((const unsigned long long *)(buffers + index * 40));
	if (index)
		result = sceGsPutDrawEnv((const unsigned long long *)(buffers + 320));
	else
		result = sceGsPutDrawEnv((const unsigned long long *)(buffers + 80));
	return result;
}

#endif

#ifdef OBJECT_4

/**
 * Blocks until the next vertical sync and reports which field is being displayed.
 * @behavior Waits with VSync, or with VSync2 when gs_params.mode is nonzero. In interlaced
 * mode the field is bit 13 of GS_CSR (or of the VSync2 result). Otherwise no field exists and
 * the result is 1.
 * @return the field, 0 or 1, when gs_params.interlace is 1, else 1
 */
int sceGsSyncV(void)
{
	struct gs_params *params = sceGsGetGParam();

	if (!params->mode) {
		VSync();
		if (params->interlace == 1)
			return (*(volatile unsigned long long *)EE_GS_CSR >> 13) & 1;
	} else {
		long long field = (VSync2() >> 13) & 1;
		if (params->interlace == 1)
			return field;
	}
	return 1;
}

#endif

#ifdef OBJECT_5
#define REG(addr) (*(volatile unsigned int *)(addr))

/**
 * Reads the status of both vector units.
 * @behavior Returns VU0 control register 29 (VPU-STAT) through cfc2. Changes no state.
 * @return the raw VPU-STAT bits; bit 8 (0x100) is set while VU1 runs
 * @note cfc2 reads a VU0 control register, which C cannot express. The register pin reproduces the
 * retail allocation.
 */
static inline unsigned int vuStatus(void)
{
	register unsigned int status __asm__("$6");

	__asm__ volatile("cfc2 %0,$29" : "=r"(status));
	return status;
}

#include "../../../include/gs_sync.h"

/**
 * Tests whether a VU1 microprogram is still executing.
 * @behavior Reads VPU-STAT once and keeps only the VU1 busy bit. Changes no state.
 * @return 0x100 while VU1 runs, else 0
 * @note The register pin and empty assembly statement reproduce the retail register use in
 * sceGsSyncPath and emit no instruction.
 */
static inline unsigned int vuRunning(void)
{
	register unsigned int busy __asm__("$2") = vuStatus() & 0x100;

	__asm__("" : "+r"(busy));
	return busy;
}

/**
 * Waits for, or polls, the whole drawing pipeline from the DMA channels to the GIF.
 * @behavior With mode 0 it waits in order for DMA channel 1, DMA channel 2, VIF1 (VIF1_STAT &
 * 0x1f000003), VU1 and the active GIF path (GIF_STAT & 0xc00). One spin counter is shared by
 * all five waits; past 0x1000000 spins it prints the stalled stage and a dump of the DMA, VIF1
 * and GIF registers and gives up. With a nonzero mode it reads each stage once and never waits
 * or prints.
 * @param mode 0 to block, nonzero to poll
 * @return mode 0: 0 when idle, -1 on timeout; otherwise a mask of busy stages: 1 DMA channel
 * 1, 2 DMA channel 2, 4 VIF1, 8 VU1, 16 GIF
 * @note The message pointer is pinned to register 4, the first argument register, to reproduce the
 * retail code.
 */
int sceGsSyncPath(int mode)
{
	unsigned int spins = 0;
	int flags = 0;
	register const char *text __asm__("$4");

	if (!mode) {
		while (REG(0x10009000) & 0x100) {
			if (spins++ > 0x1000000)
				goto dmaOneBusy;
		}
		while (REG(0x1000a000) & 0x100) {
			if (spins++ > 0x1000000)
				goto dmaTwoBusy;
		}
		while (REG(0x10003c00) & 0x1f000003) {
			if (spins++ > 0x1000000)
				goto vifBusy;
		}
		if (vuRunning()) {
			do {
				if (spins++ > 0x1000000)
					goto vuBusy;
			} while (vuRunning());
		}
		while (REG(0x10003020) & 0xc00) {
			if (spins++ > 0x1000000)
				goto gifBusy;
		}
		return 0;
	dmaOneBusy:
		text = dmaOne;
		goto report;
	dmaTwoBusy:
		text = dmaTwo;
		goto report;
	vifBusy:
		text = vif;
		goto report;
	vuBusy:
		text = vu;
		goto report;
	gifBusy:
		text = gif;
		goto report;
	report:
		printf(text);
		printf(oneControl, REG(0x10009000));
		printf(oneTag, REG(0x10009030));
		printf(oneAddr, REG(0x10009010));
		printf(oneCount, REG(0x10009020));
		printf(twoControl, REG(0x1000a000));
		printf(twoTag, REG(0x1000a030));
		printf(twoAddr, REG(0x1000a010));
		printf(twoCount, REG(0x1000a020));
		printf(vifStatus, REG(0x10003c00));
		printf(gifStatus, REG(0x10003020));
		return -1;
	}
	if (REG(0x10009000) & 0x100)
		flags |= 1;
	if (REG(0x1000a000) & 0x100)
		flags |= 2;
	if (REG(0x10003c00) & 0x1f000003)
		flags |= 4;
	if (vuStatus() & 0x100)
		flags |= 8;
	if (REG(0x10003020) & 0xc00)
		flags |= 16;
	return flags;
}


/* The diagnostics of sceGsSyncPath. Each starts on a doubleword boundary. */
/** DMA channel 1 never went idle. */
const char dmaOne[] __attribute__((aligned(8))) = "sceGsSyncPath: DMA Ch.1 does not terminate\r\n";
/** Dump line: D1_CHCR. */
const char oneControl[] __attribute__((aligned(8))) = "\t<D1_CHCR=%08x:";
/** Dump line: D1_TADR. */
const char oneTag[] __attribute__((aligned(8))) = "D1_TADR=%08x:";
/** Dump line: D1_MADR. */
const char oneAddr[] __attribute__((aligned(8))) = "D1_MADR=%08x:";
/** Dump line: D1_QWC. */
const char oneCount[] __attribute__((aligned(8))) = "D1_QWC=%08x>\r\n";
/** Dump line: D2_CHCR. */
const char twoControl[] __attribute__((aligned(8))) = "\t<D2_CHCR=%08x:";
/** Dump line: D2_TADR. */
const char twoTag[] __attribute__((aligned(8))) = "D2_TADR=%08x:";
/** Dump line: D2_MADR. */
const char twoAddr[] __attribute__((aligned(8))) = "D2_MADR=%08x:";
/** Dump line: D2_QWC. */
const char twoCount[] __attribute__((aligned(8))) = "D2_QWC=%08x>\r\n";
/** Dump line: VIF1_STAT. */
const char vifStatus[] __attribute__((aligned(8))) = "\t<VIF1_STAT=%08x:";
/** Dump line: GIF_STAT. */
const char gifStatus[] __attribute__((aligned(8))) = "GIF_STAT=%08x>\r\n";
/** DMA channel 2 never went idle. */
const char dmaTwo[] __attribute__((aligned(8))) = "sceGsSyncPath: DMA Ch.2 does not terminate\r\n";
/** VIF1 never went idle. */
const char vif[] __attribute__((aligned(8))) = "sceGsSyncPath: VIF1 does not terminate\r\n";
/** The VU1 microprogram never ended. */
const char vu[] __attribute__((aligned(8))) = "sceGsSyncPath: VU1 does not terminate\r\n";
/** The GIF path never went idle. */
const char gif[] __attribute__((aligned(8))) = "sceGsSyncPath: GIF does not terminate\r\n";
#endif

#ifdef OBJECT_6
typedef unsigned long long gs_word;

const char imageTooLarge[] = "sceGsSetDefLoadImage: too big size\r\n";

/**
 * The 128-bit tag that heads a GIF packet.
 * @behavior Overlays the two 64-bit halves of the tag: the transfer control word and the register descriptor list.
 */
struct gif_tag {
	unsigned long long nloop : 15, /**< number of register loops or image quadwords */
		eop : 1, /**< set on the last tag of the packet */
		: 16,
		: 14,
		pre : 1, /**< set to write prim to the PRIM register */
		prim : 11, /**< PRIM value used when pre is set */
		flg : 2, /**< data format: 0 PACKED, 1 REGLIST, 2 IMAGE */
		nreg : 4; /**< number of register descriptors */
	unsigned long long regs0 : 4, /**< first register descriptor */
		: 60;
};

/**
 * The GIF packet that sets up a host to local image transfer.
 * @behavior An A+D tag, four register value and address pairs, then the IMAGE mode tag that the pixel data follows.
 */
struct load_image {
	struct gif_tag setup; /**< A+D tag covering the four register writes */
	gs_word bitbltbuf, /**< BITBLTBUF value */
		bitbltbuf_address; /**< A+D address of BITBLTBUF */
	gs_word trxpos, /**< TRXPOS value */
		trxpos_address; /**< A+D address of TRXPOS */
	gs_word trxreg, /**< TRXREG value */
		trxreg_address; /**< A+D address of TRXREG */
	gs_word trxdir, /**< TRXDIR value */
		trxdir_address; /**< A+D address of TRXDIR */
	struct gif_tag image; /**< IMAGE mode tag for the pixel data */
};

/**
 * Builds the GIF packet that precedes an image upload from main memory to GS local memory.
 * @behavior Writes 12 64-bit words: an A+D tag of 4 registers (BITBLTBUF, TRXPOS, TRXREG and
 * TRXDIR as host to local) and an IMAGE mode tag with EOP whose loop count is the image size
 * in quadwords, truncated. A format outside 0, 1, 2, 10, 19, 20, 27, 36, 44, 48, 49, 50 and 58
 * gives a loop count of 0. If the size exceeds 32767 quadwords it prints a message and leaves
 * the block unwritten. Ends with a sync barrier but does not write back the data cache or
 * start any DMA. The pixel data MUST follow as a separate transfer.
 * @param env packet block of 96 bytes; MUST be 16-byte aligned
 * @param base destination buffer base pointer, in units of 64 words
 * @param stride destination buffer width, in units of 64 pixels
 * @param format pixel storage format of the upload
 * @param x left of the destination rectangle in pixels
 * @param y top of the destination rectangle in pixels
 * @param width rectangle width in pixels
 * @param height rectangle height in pixels
 * @return 6, the packet length in quadwords, or 0 if the image is too large
 * @note sync is an EE pipeline barrier that C cannot express.
 */
int sceGsSetDefLoadImage(gs_word *env, short base, short stride, short format, short x, short y,
			 short width, short height)
{
	struct load_image *packet = (struct load_image *)env;
	int count = 0;

	/* Convert the pixel count to 128-bit transfer units. */
	switch (format) {
	case 0:
	case 48:
		count = (width * height) >> 2;
		break;
	case 1:
	case 49:
		count = (width * height * 3) >> 4;
		break;
	case 2:
	case 10:
	case 50:
	case 58:
		count = (width * height) >> 3;
		break;
	case 19:
	case 27:
		count = (width * height) >> 4;
		break;
	case 20:
	case 36:
	case 44:
		count = (width * height) >> 5;
		break;
	}
	if (count > 32767) {
		printf(imageTooLarge);
		return 0;
	}
	*(quadword *)&packet->image = 0;
	*(quadword *)&packet->setup = 0;
	packet->setup.nloop = 4;
	packet->setup.nreg = 1;
	packet->setup.regs0 = 14;
	packet->image.nloop = count;
	packet->bitbltbuf = ((gs_word)base << 32) | ((gs_word)stride << 48) | ((gs_word)format << 56);
	packet->image.eop = 1;
	packet->bitbltbuf_address = 80;
	packet->trxpos = ((gs_word)x << 32) | ((gs_word)y << 48);
	packet->trxpos_address = 81;
	packet->trxreg = (gs_word)width | ((gs_word)height << 32);
	packet->trxreg_address = 82;
	packet->trxdir_address = 83;
	packet->trxdir = 0;
	packet->image.flg = 2;
	__asm__ volatile("sync" ::: "memory");
	return 6;
}
const char displayError[] = "sceGsDefDispEnv:Not support displaymode for %d!!\n";
#endif

#ifdef OBJECT_7

/**
 * Replaces the GS interrupt mask and hands back the one it replaced.
 * @behavior Reads the mask with GsGetIMR, then writes the new one with GsPutIMR. The two steps
 * are not atomic.
 * @param mask new GS IMR value; a set bit masks that interrupt
 * @return the previous IMR value
 */
int sceGsPutIMR(int mask)
{
	int previous = GsGetIMR();

	GsPutIMR(mask);
	return previous;
}

#endif

#ifdef OBJECT_8
#define GS_XYOFFSET(x, y) ((unsigned long long)(x) | ((unsigned long long)(y) << 32))

/**
 * The SCISSOR register, the clip rectangle of a draw environment.
 * @behavior Overlays one 64-bit register value. Both corners are inclusive pixel coordinates.
 */
struct scissor {
	unsigned long long x0 : 11, /**< left edge (SCAX0) */
		: 5,
		x1 : 11, /**< right edge (SCAX1) */
		: 5,
		y0 : 11, /**< top edge (SCAY0) */
		: 5,
		y1 : 11, /**< bottom edge (SCAY1) */
		: 5;
};

/**
 * The head of a draw environment, one register value and one register address each.
 * @behavior Views the first seven words of the block sceGsSetDefDrawEnv fills.
 */
struct draw_env {
	unsigned long long frame, /**< FRAME_1 value */
		frame_address; /**< A+D address of FRAME_1 */
	unsigned long long zbuf, /**< ZBUF_1 value */
		zbuf_address; /**< A+D address of ZBUF_1 */
	unsigned long long xyoffset, /**< XYOFFSET_1 value, X low and Y high in 12.4 fixed point */
		xyoffset_address; /**< A+D address of XYOFFSET_1 */
	struct scissor scissor; /**< SCISSOR_1 value */
};

/**
 * Recentres the primitive coordinate window of a draw environment, optionally shifted half a
 * line for one field.
 * @behavior Takes the screen size from the SCISSOR far corner (x1 + 1, y1 + 1) and writes
 * XYOFFSET so that cx,cy maps to the middle of it, in 12.4 fixed point. A nonzero field adds 8
 * (half a pixel) to Y. Only memory changes; the packet MUST be sent again to take effect.
 * @param draw the draw environment, starting at its FRAME value (after the GIF tag)
 * @param cx primitive X of the screen centre in pixels; MUST NOT be less than half the width
 * @param cy primitive Y of the screen centre in pixels; MUST NOT be less than half the height
 * @param field nonzero to apply the half line offset
 */
void sceGsSetHalfOffset(void *draw, short cx, short cy, short field)
{
	struct draw_env *env = draw;
	long long y = (cy - ((unsigned long long)(env->scissor.y1 + 1) >> 1)) << 4;
	long long x = (cx - ((unsigned long long)(env->scissor.x1 + 1) >> 1)) << 4;

	if (field)
		env->xyoffset = GS_XYOFFSET(x, y + 8);
	else
		env->xyoffset = GS_XYOFFSET(x, y);
}
#endif

#ifdef OBJECT_9

/**
 * Reads which GS interrupts are currently masked.
 * @behavior Returns the result of GsGetIMR and changes nothing.
 * @return the GS IMR value
 */
int sceGsGetIMR(void)
{
	int mask = GsGetIMR();

	return mask;
}

#endif

#ifdef OBJECT_10
typedef unsigned long long gs_word;


/**
 * Fills the five display register values that show a frame buffer centred on an NTSC or PAL
 * screen.
 * @behavior Writes env[0] PMODE (0x66, read circuit 2), env[1] SMODE2 from the recorded
 * interlace and frame flags, env[2] DISPFB at base page 0, env[3] DISPLAY and env[4] 0.
 * Horizontal magnification is (width + 2559) / width. The DISPLAY origin is 636,50 interlaced
 * or 636,25 otherwise for NTSC, and 656,72 or 656,36 for PAL, plus the offsets. An interlaced
 * frame mode display is twice height tall. For any other video standard it prints a message
 * and leaves env[3] unchanged. Touches no hardware.
 * @param env five 64-bit words to fill
 * @param format pixel storage format; only the low 4 bits are used
 * @param width visible width in pixels; MUST be greater than 0
 * @param height visible height in lines
 * @param arg_dx horizontal shift in frame buffer pixels
 * @param arg_dy vertical shift in display lines
 * @note The register pins, empty assembly barriers and mult statements reproduce the retail
 * register allocation and instruction order. A plain C body computes the same values but reuses the
 * loaded parameters differently.
 */
void sceGsSetDefDispEnv(gs_word *env, short format, short width, short height, short arg_dx, short arg_dy)
{
	register int dx __asm__("$20") = arg_dx;
	register int dy __asm__("$18") = arg_dy;
	struct gs_params *p = sceGsGetGParam();
	register int scale __asm__("$2");

	register int vert __asm__("$3"), field, horiz __asm__("$5");
	register int pixels, col __asm__("$7"), row __asm__("$5");
	register gs_word top, mag __asm__("$10"), left;
	register gs_word xpos __asm__("$3"), extent __asm__("$3"), display __asm__("$2");
	register gs_word lines __asm__("$6"), origin, span;

	env[0] = 102;
	if (p->interlace != 0) {
		if (p->frame)
			env[1] = 3;
		else
			env[1] = 1;
	} else
		env[1] = 2;
	__asm__ volatile("" ::: "memory");
	env[2] = ((gs_word)(format & 15) << 15) | ((gs_word)(((width + 63) >> 6) & 63) << 9);
	if (p->video == 2) {
		if (p->interlace == 1) {
			/* Interlaced display uses field coordinates. */
			vert = dy + 50;
			scale = (width + 2559) / width;
			vert &= 4095;
			top = (gs_word)vert << 12;
			field = p->frame;
			__asm__("mult1\t%0,%2,%3\n\tmult\t%1,%3,%4"
				: "=r"(horiz), "=r"(pixels) : "r"((int)dx), "r"(scale), "r"((int)width));
			scale--;
			xpos = (gs_word)horiz + 636;
			mag = (gs_word)scale << 23;
			__asm__ volatile("" : "+r"(mag), "+r"(xpos));
			left = xpos & 4095;
			__asm__ volatile("" : "+r"(left), "+r"(pixels));
			pixels--;
			__asm__("" : "+r"(pixels));
			extent = (gs_word)pixels << 32;
			if (!field)
				goto single;
			scale = height * 2;
			extent = mag | extent;
			scale--;
			goto pack;
		} else {
			/* Progressive display uses the full height. */
			lines = (gs_word)(height - 1) << 44;
			scale = (width + 2559) / width;
			row = dy + 25;
			__asm__("" : "+r"(row), "+r"(lines));
			origin = (gs_word)(row & 4095) << 12;
			col = dx * scale;
			pixels = scale * width;
			scale--;
			xpos = (gs_word)col + 636;
			goto progressive;
		}
	} else if (p->video == 3) {
		if (p->interlace == 1) {
			/* Interlaced display uses field coordinates. */
			vert = dy + 72;
			scale = (width + 2559) / width;
			vert &= 4095;
			top = (gs_word)vert << 12;
			field = p->frame;
			__asm__("mult1\t%0,%2,%3\n\tmult\t%1,%3,%4"
				: "=r"(horiz), "=r"(pixels) : "r"((int)dx), "r"(scale), "r"((int)width));
			scale--;
			xpos = (gs_word)horiz + 656;
			mag = (gs_word)scale << 23;
			__asm__ volatile("" : "+r"(mag), "+r"(xpos));
			left = xpos & 4095;
			__asm__ volatile("" : "+r"(left), "+r"(pixels));
			pixels--;
			__asm__("" : "+r"(pixels));
			extent = (gs_word)pixels << 32;
			if (!field)
				goto single;
			scale = height * 2;
			__asm__("or %0,%1,%0" : "+r"(extent) : "r"(mag));
			scale--;
			goto pack;
		single:
			scale = height - 1;
			extent = mag | extent;
		pack:
			display = (gs_word)scale << 44;
			display = left | display;
			extent |= display;
			display = extent | top;
			env[3] = display;
		} else {
			/* Progressive display uses the full height. */
			lines = (gs_word)(height - 1) << 44;
			scale = (width + 2559) / width;
			row = dy + 36;
			__asm__("" : "+r"(row), "+r"(lines));
			origin = (gs_word)(row & 4095) << 12;
			col = dx * scale;
			pixels = scale * width;
			scale--;
			xpos = (gs_word)col + 656;
		progressive:
			display = (gs_word)scale << 23;
			__asm__ volatile("" : "+r"(display), "+r"(xpos));
			xpos &= 4095;
			pixels--;
			xpos |= lines;
			__asm__("" : "+r"(pixels), "+r"(xpos));
			span = (gs_word)pixels << 32;
			display |= span;
			display |= xpos;
			env[3] = display | origin;
		}
	} else {
		printf(displayError, p->video);
	}
	env[4] = 0;
}
#endif

#ifdef OBJECT_11

#define GS_REG(address) (*(volatile unsigned long long *)(address))

/**
 * Applies a display environment to the GS privileged registers.
 * @behavior When the recorded GS revision is 1 it writes env[0] to PMODE, env[2] to DISPFB1,
 * env[3] to DISPLAY1 and env[4] to 0x120000c0, skipping env[1]. Otherwise it writes PMODE,
 * SMODE2, DISPFB2, DISPLAY2 and BGCOLOR from env[0] to env[4]. The writes take effect at once,
 * so callers SHOULD issue them during vertical blank.
 * @param env five values laid out as sceGsSetDefDispEnv fills them
 */
void sceGsPutDispEnv(const unsigned long long *env)
{
	if (sceGsGetGParam()->output == 1) {
		GS_REG(0x12000000) = env[0];
		GS_REG(0x12000070) = env[2];
		GS_REG(0x12000080) = env[3];
		GS_REG(0x120000c0) = env[4];
	} else {
		GS_REG(0x12000000) = env[0];
		GS_REG(0x12000020) = env[1];
		GS_REG(0x12000090) = env[2];
		GS_REG(0x120000a0) = env[3];
		GS_REG(0x120000e0) = env[4];
	}
}

#endif

#ifdef OBJECT_12

/**
 * Computes the first free GS page past the frame buffers, which is where the depth buffer
 * starts.
 * @behavior A buffer spans pages 64 pixels wide, 64 lines tall when bit 1 of format is set and
 * 32 lines otherwise, rounding up. Interlaced field mode needs one buffer; every other mode
 * needs two. Touches no hardware.
 * @param format frame buffer pixel storage format
 * @param width buffer width in pixels
 * @param height buffer height in lines
 * @return the page number, in units of 2048 words
 */
short sceGszbufaddr(short format, short width, short height)
{
	struct gs_params *params = sceGsGetGParam();
	int cols = (width + 63) / 64;
	int rows;

	if (format & 2)
		rows = (height + 63) / 64;
	else
		rows = (height + 31) / 32;
	if ((*(unsigned long long *)params & 0x0000ffff0000ffffULL) == 1)
		return cols * rows;
	return cols * rows * 2;
}

#endif

#ifdef OBJECT_13
typedef unsigned long long gs_word;

/**
 * Fills the eight A+D register writes that set up drawing into one frame buffer.
 * @behavior Writes 16 words as value and address pairs: FRAME_1 (base page 0), ZBUF_1 (base
 * from sceGszbufaddr, writes masked when test is 0), XYOFFSET_1 (buffer centred on 2048,2048),
 * SCISSOR_1 (whole buffer), PRMODECONT, COLCLAMP, DTHE (on when bit 1 of format is set) and
 * TEST_1. PRMODECONT, COLCLAMP and DTHE change only bit 0 of the existing value. Ends with a
 * sync barrier; sends nothing.
 * @param env The draw environment block; it MUST be 8-byte aligned of 16 words
 * @param format frame buffer pixel storage format; low 4 bits used
 * @param width buffer width in pixels
 * @param height buffer height in lines
 * @param test depth test method 1 to 3, or 0 to always pass without writing depth
 * @param zformat depth buffer storage format; low 4 bits used
 * @return 8, the number of register writes
 * @note sync is an EE pipeline barrier that C cannot express.
 */
int sceGsSetDefDrawEnv(gs_word *env, short format, short width, short height, short test, short zformat)
{
	env[1] = 76;
	env[0] = ((gs_word)(((width + 63) >> 6) & 63) << 16) | ((gs_word)(format & 15) << 24);
	env[3] = 78;
	if (!test)
		env[2] = (gs_word)graphdevSceGszbufaddr(format, width, height) | ((gs_word)(zformat & 15) << 24) | (1ULL << 32);
	else
		env[2] = (gs_word)graphdevSceGszbufaddr(format, width, height) | ((gs_word)(zformat & 15) << 24);
	env[5] = 24;
	env[4] = ((2048ULL - (short)(width >> 1)) << 4) | ((2048ULL - (short)(height >> 1)) << 36);
	env[7] = 64;
	env[6] = ((gs_word)(width - 1) << 16) | ((gs_word)(height - 1) << 48);
	env[9] = 26;
	env[8] |= 1;
	env[11] = 70;
	env[10] |= 1;
	env[13] = 69;
	if (format & 2)
		env[12] |= 1;
	else
		env[12] &= ~1ULL;
	env[15] = 71;
	if (test)
		env[14] = ((gs_word)(test & 3) << 17) | 0x10000;
	else
		env[14] = 0x30000;
	__asm__ volatile("sync" ::: "memory");
	return 8;
}

#endif

#ifdef OBJECT_14
typedef unsigned long long gs_word;

/**
 * Fills the six A+D register writes that clear a rectangle by drawing one flat sprite.
 * @behavior Writes 12 words: TEST_1 set to always pass, PRIM sprite, RGBAQ with Q 1.0, two
 * XYZ2 corners at the given depth, then TEST_1 restored to the requested method. Ends with a
 * sync barrier; sends nothing.
 * @param env 12 words to fill
 * @param test depth test method 1 to 3 to restore, or 0 for always pass
 * @param x left edge in primitive coordinates, pixels; MUST NOT be negative
 * @param y top edge in primitive coordinates, pixels; MUST NOT be negative
 * @param w width in pixels
 * @param h height in pixels
 * @param r red
 * @param g green
 * @param b blue
 * @param a alpha
 * @param depth Z value written by the sprite
 * @return 6, the number of register writes
 * @note sync is an EE pipeline barrier that C cannot express.
 */
int sceGsSetDefClear(gs_word *env, short test, short x, short y, short w, short h,
		     unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned int depth)
{
	gs_word color, start, end;

	color = r | ((gs_word)g << 8) | ((gs_word)b << 16) | ((gs_word)a << 24) | 0x3f80000000000000ULL;
	start = (gs_word)(x << 4) | ((gs_word)(y << 4) << 16) | ((gs_word)depth << 32);
	end = (gs_word)((x + w) << 4) | ((gs_word)((y + h) << 4) << 16) | ((gs_word)depth << 32);
	env[1] = 71;
	env[0] = 0x30000;
	env[2] = 6;
	env[3] = 0;
	env[5] = 1;
	env[4] = color;
	env[6] = start;
	env[7] = 5;
	env[9] = 5;
	env[8] = end;
	env[11] = 71;
	if (test)
		env[10] = ((gs_word)(test & 3) << 17) | 0x10000;
	else
		env[10] = 0x30000;
	__asm__ volatile("sync" ::: "memory");
	return 6;
}

#endif

#ifdef OBJECT_15
#define drawTimeout "sceGsPutDrawEnv: DMA Ch.2 does not terminate\r\n"

/**
 * Sends a draw environment packet to the GIF over DMA channel 2.
 * @behavior Waits for channel 2 to go idle, then starts a normal mode transfer of NLOOP + 1
 * quadwords, NLOOP read from the tag. A scratchpad address is flagged with the SPR bit.
 * Returns without waiting for the new transfer. After 0x1000000 spins on a busy channel it
 * prints a message and starts nothing.
 * @param env the GIF tag followed by its register writes; MUST be 16-byte aligned, written
 * back from the data cache and left unchanged until the transfer ends
 * @return 0 once started, -1 on timeout
 */
int sceGsPutDrawEnv(const unsigned long long *env)
{
	unsigned int spins = 0;
	unsigned int address = (unsigned int)env;

	while (*(volatile unsigned int *)EE_D2_CHCR & 0x100) {
		if (spins++ > 0x1000000) {
			printf(drawTimeout);
			return -1;
		}
	}
	*(volatile unsigned int *)EE_D2_QWC = (int)(*env & 0x7fff) + 1;
	if ((address & 0x70000000) == 0x70000000)
		*(volatile unsigned int *)EE_D2_MADR = (address & 0xfffffff) | 0x80000000;
	else
		*(volatile unsigned int *)EE_D2_MADR = address & 0xfffffff;
	*(volatile unsigned int *)EE_D2_CHCR = 0x101;
	return 0;
}

#endif
