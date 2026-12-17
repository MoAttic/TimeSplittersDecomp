struct gs_params {
	short interlace;
	short video;
	short frame;
	short output;
	int mode;
	int handler;
};

#ifdef OBJECT_0
extern struct gs_params *sceGsGetGParam(void);
extern void GsPutIMR(int mask);
extern int DisableIntc(int cause);
extern int RemoveIntcHandler(int cause, int handler);
extern void SetGsCrt(int interlace, int mode, int frame);

void sceGsResetGraph(short reset, short interlace, short mode, short frame)
{
	register volatile unsigned long long *csr __asm__("$3");
	struct gs_params *p;
	register int crt_interlace __asm__("$22") = interlace;
	register int crt_mode __asm__("$20") = mode;
	register int crt_frame __asm__("$21") = frame;
	register unsigned long long revision __asm__("$2");
	register int mask __asm__("$4");
	register int active __asm__("$3");

	switch (reset) {
	case 0:
		p = sceGsGetGParam();
		__asm__ volatile("li %0,0x12001000\n\tli $2,512\n\tsd $2,0(%0)\n\tli %1,0xff00"
				 : "=r"(csr), "=r"(mask) : : "$2", "memory");
		*(volatile short *)&p->interlace = interlace;
		__asm__ volatile("ld %0,0(%1)" : "=r"(revision) : "r"(csr) : "memory");
		p->video = mode;
		__asm__("" : "+r"(revision) : : "memory");
		p->output = (revision >> 16) & 0xff;
		GsPutIMR(mask);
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
		__asm__ volatile("lui $2,0x1200\n\tli $3,256\n\tori $2,$2,0x1000\n\tsd $3,0($2)"
				 : : : "$2", "$3", "memory");
		break;
	}
}

extern struct gs_params params __asm__("gp.6");

struct gs_params *sceGsGetGParam(void)
{
	return &params;
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/sce/graphdev.c.0/data.s\"");
#ifdef VERSION_US_2_0
__asm__(".pushsection .rodata\n.globl gsSyncMessages\ngsSyncMessages:\n.popsection");
__asm__(".include \"asm/data/lib/sce/graphdev.c.0/rodata.s\"");
/* US 2.0 pools the draw timeout string at the end of the first object. */
__asm__(".pushsection .rodata\n.globl drawTimeout\ndrawTimeout = . - 48\n.popsection");
#endif
#endif

#ifdef OBJECT_1
typedef unsigned int quadword __attribute__((mode(TI)));
extern quadword init_vif_regs[2] __asm__("init_vif_regs.3");

void sceGsResetPath(void)
{
	register volatile quadword *fifo __asm__("$6");
	register quadword *data __asm__("$5");
	register volatile unsigned int *gif __asm__("$3");
	register unsigned int control __asm__("$4") = 0;

	*(volatile unsigned int *)0x10003c10 = 1;
	*(volatile unsigned int *)0x10003c20 = 2;
	__asm__ volatile(".set push\n\t.set arch=r5900\n\t.set noreorder\n\tsync\n\t"
		"cfc2 %0,$vi28\n\tori %0,%0,0x200\n\tctc2 %0,$vi28\n\tsync.p\n\t.set pop"
		: "+r"(control) : : "memory");
	data = init_vif_regs;
	fifo = (volatile quadword *)0x10005000;
	__asm__("" : "+r"(data), "+r"(fifo));
	__asm__ volatile(".set push\n\t.set arch=r5900\n\tlq $4,0(%2)\n\t"
		"lui %0,0x1000\n\tori %0,%0,0x3000\n\tsq $4,0(%1)\n\t"
		"lq $2,16(%2)\n\tsq $2,0(%1)\n\t.set pop"
		: "=r"(gif) : "r"(fifo), "r"(data) : "$2", "$4", "memory");
	*gif = 1;
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/sce/graphdev.c.1/data.s\"");
#endif

#ifdef OBJECT_2
typedef unsigned long long gs_word;
typedef unsigned int quadword __attribute__((mode(TI)));

extern struct gs_params *sceGsGetGParam(void);
extern void sceGsSetDefDispEnv(gs_word *env, int format, int width, int height, int x, int y);
extern int sceGsSetDefDrawEnv(gs_word *env, int format, int width, int height, int test, int depth);
extern int sceGsSetDefClear(gs_word *env, int test, int x, int y, int width, int height,
			    unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned int depth);
extern int sceGszbufaddr(int format, int width, int height);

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

void sceGsSetDefDBuff(gs_word *arg_env, int arg_format, int arg_width, int arg_height,
		       int arg_test, int arg_depth, int arg_clear)
{
	register gs_word *env __asm__("$18");
	register int wide __asm__("$23");
	register int tall __asm__("$30");
	register int format __asm__("$22");
	register int width __asm__("$19");
	register int height __asm__("$20");
	register int test __asm__("$21");
	register int depth __asm__("$16");
	register int clear __asm__("$17");
	register int color __asm__("$5");
	register int ztest __asm__("$8");
	volatile int w, h, c;
	struct gs_params *params;
	register int savedW __asm__("$5");
	register int savedH __asm__("$6");
	register int result __asm__("$2");
	register int colorArg __asm__("$4");
	register int pages __asm__("$6");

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
	__asm__ volatile("" : "+m"(params));
	sceGsSetDefDispEnv(env, format, width, height, 0, 0);
	sceGsSetDefDispEnv(env + 5, format, width, height, 0, 0);
	sceGsSetDefDrawEnv(env + 12, format, width, height, test, depth);
	sceGsSetDefDrawEnv(env + 42, format, width, height, test, depth);
	if (clear) {
		register int x __asm__("$16") = 2048;
		register int y __asm__("$17");
		register int half __asm__("$2");
		__asm__("" : "+r"(x));
		__asm__ volatile("" : "+r"(tall));
		y = tall >> 17;
		__asm__("" : "+r"(y));
		y = x - y;
		__asm__ volatile("" : "+r"(y));
		half = wide >> 17;
		__asm__("" : "+r"(half), "+r"(y));
		x -= half;
		__asm__ volatile("" : "+r"(x) : : "memory");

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
		register gs_word header __asm__("$4"), other __asm__("$6");
		register gs_word reg __asm__("$7"), reg2 __asm__("$8");
		register gs_word loops __asm__("$2"), loops2 __asm__("$3");
		register int count __asm__("$5");
		register gs_word ad __asm__("$9"), mask __asm__("$5");
		register quadword empty __asm__("$2") = 0;

		__asm__ volatile("" : "+r"(empty));
		mask = ~32767ULL;
		__asm__ volatile("" : "+r"(mask) : : "memory");
		*(quadword *)(env + 10) = empty;
		ad = 14;
		__asm__ volatile("" : "+r"(ad) : : "memory");
		*(quadword *)(env + 40) = empty;
		loops2 = 8;
		__asm__ volatile("" : "+r"(loops2) : : "memory");
		header = env[10];
		loops = 8;
		__asm__ volatile("" : "+r"(header), "+r"(loops) : : "memory");
		other = env[40];
		header &= mask;
		__asm__ volatile("" : "+r"(other), "+r"(header) : : "memory");
		reg = env[11];
		__asm__ volatile("" : "+r"(reg));
		other &= mask;
		__asm__ volatile("" : "+r"(reg), "+r"(other) : : "memory");
		reg2 = env[41];
		__asm__ volatile("" : "+r"(reg2) : : "memory");
		count = c;
		__asm__ volatile("movn %0,%1,%2" : "+r"(loops) : "r"(ad), "r"(count));
		__asm__ volatile("movn %0,%1,%2" : "+r"(loops2) : "r"(ad), "r"(count));
		__asm__("" : "+r"(loops), "+r"(loops2));
		header |= loops;
		other |= loops2;
		__asm__("" : "+r"(header), "+r"(other));
		loops = 0x8000;
		loops2 = ~0ULL >> 4;
		__asm__("" : "+r"(loops), "+r"(loops2));
		other |= loops;
		__asm__ volatile("" : "+r"(other));
		header |= loops;
		__asm__ volatile("" : "+r"(header), "+r"(other));
		mask = ~15ULL;
		__asm__("" : "+r"(header), "+r"(other), "+r"(mask));
		loops = 1ULL << 60;
		__asm__("" : "+r"(loops));
		reg &= mask;
		__asm__ volatile("" : "+r"(reg));
		header &= loops2;
		header |= loops;
		__asm__ volatile("" : "+r"(header), "+r"(reg));
		reg |= ad;
		__asm__("" : "+r"(header), "+r"(reg));
		env[10] = header;
		__asm__ volatile("" ::: "memory");
		reg2 &= mask;
		__asm__ volatile("" : "+r"(reg2) : : "memory");
		env[11] = reg;
		__asm__ volatile("" ::: "memory");
		other &= loops2;
		other |= loops;
		__asm__ volatile("" : "+r"(other));
		reg2 |= ad;
		__asm__ volatile("" : "+r"(other), "+r"(reg2) : : "memory");
		savedW = w;
		__asm__ volatile("" : "+r"(savedW) : : "memory");
		colorArg = format;
		__asm__ volatile("" : "+r"(colorArg) : : "memory");
		env[40] = other;
		savedH = h;
		env[41] = reg2;
	}
	result = sceGszbufaddr(colorArg, savedW, savedH);
	{
		register struct gs_params *p __asm__("$3") = params;
		register struct gs_params *q __asm__("$5");
		register gs_word state __asm__("$2");
		register gs_word target __asm__("$4") = 0x100000001ULL;
		register gs_word filter __asm__("$3");
		__asm__("" : "+r"(p));
		pages = result;
		__asm__("" : "+r"(pages), "+r"(p), "+r"(target));
		state = *(gs_word *)p;
		__asm__("" : "+r"(state));
		filter = 0xffff0000ffffULL;
		__asm__("" : "+r"(filter));
		if ((state & filter) != target) {
			q = params;
			__asm__("" : "+r"(q));
			if (q->interlace)
				return;
		}
	}
	{
		register gs_word disp __asm__("$4");
		register gs_word draw __asm__("$3");
		register gs_word mask __asm__("$5");
		register int offset __asm__("$2");
		__asm__ volatile("" : "+r"(pages));
		pages >>= 1;
		__asm__("" : "+r"(pages));
		disp = env[7];
		draw = env[12];
		offset = (unsigned)pages << 16;
		mask = ~511ULL;
		__asm__("" : "+r"(disp), "+r"(draw), "+r"(offset), "+r"(mask));
		offset >>= 16;
		__asm__ volatile("" : "+r"(offset));
		draw &= mask;
		__asm__("" : "+r"(draw), "+r"(offset));
		offset &= 511;
		__asm__ volatile("" : "+r"(offset));
		disp &= mask;
		__asm__ volatile("" : "+r"(disp));
		pages &= 511;
		__asm__("" : "+r"(disp), "+r"(pages), "+r"(offset));
		__asm__("or %0,%0,%1" : "+r"(disp) : "r"(offset));
		__asm__("or %0,%0,%1" : "+r"(draw) : "r"(pages));
		__asm__("" : "+r"(disp), "+r"(draw));
		env[12] = draw;
		__asm__ volatile("" ::: "memory");
		env[7] = disp;
	}
}

__asm__(".text\n.align 3");
#endif

#ifdef OBJECT_3
extern void sceGsPutDispEnv(const unsigned long long *env);
extern int sceGsPutDrawEnv(const unsigned long long *env);

int sceGsSwapDBuff(char *buffers, int frame)
{
	int result;
	int index = frame & 1;

	sceGsPutDispEnv((const unsigned long long *)(buffers + index * 40));
	if (index)
		result = sceGsPutDrawEnv((const unsigned long long *)(buffers + 320));
	else
		result = sceGsPutDrawEnv((const unsigned long long *)(buffers + 80));
	__asm__("" : "+r"(result));
	return result;
}

__asm__(".text\n.align 3");
#endif

#ifdef OBJECT_4
extern struct gs_params *sceGsGetGParam(void);
extern void VSync(void);
extern long long VSync2(void);

int sceGsSyncV(void)
{
	struct gs_params *params = sceGsGetGParam();

	if (!params->mode) {
		VSync();
		if (params->interlace == 1)
			return (*(volatile unsigned long long *)0x12001000 >> 13) & 1;
	} else {
		long long field = (VSync2() >> 13) & 1;
		if (params->interlace == 1)
			return field;
	}
	return 1;
}

__asm__(".text\n.align 3");
#endif

#ifdef OBJECT_5
extern int printf(const char *format, ...);
#define REG(addr) (*(volatile unsigned int *)(addr))

static inline unsigned int vuStatus(void)
{
	register unsigned int status __asm__("$6");

	__asm__ volatile("cfc2 %0,$29" : "=r"(status));
	return status;
}

extern const char dmaOne[], dmaTwo[], vif[], vu[], gif[],
	oneControl[], oneTag[], oneAddr[], oneCount[],
	twoControl[], twoTag[], twoAddr[], twoCount[],
	vifStatus[], gifStatus[];
__asm__("dmaOne = gsSyncMessages + 0");
__asm__("dmaTwo = gsSyncMessages + 224");
__asm__("vif = gsSyncMessages + 272");
__asm__("vu = gsSyncMessages + 320");
__asm__("gif = gsSyncMessages + 360");
__asm__("oneControl = gsSyncMessages + 48");
__asm__("oneTag = gsSyncMessages + 64");
__asm__("oneAddr = gsSyncMessages + 80");
__asm__("oneCount = gsSyncMessages + 96");
__asm__("twoControl = gsSyncMessages + 112");
__asm__("twoTag = gsSyncMessages + 128");
__asm__("twoAddr = gsSyncMessages + 144");
__asm__("twoCount = gsSyncMessages + 160");
__asm__("vifStatus = gsSyncMessages + 176");
__asm__("gifStatus = gsSyncMessages + 200");

static inline unsigned int vuRunning(void)
{
	register unsigned int busy __asm__("$2") = vuStatus() & 0x100;

	__asm__("" : "+r"(busy));
	return busy;
}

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
		__asm__("" : "+r"(text));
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

__asm__(".text\n.align 3");
#ifndef VERSION_US_2_0
__asm__(".pushsection .rodata\ngsSyncMessages:\n.popsection");
__asm__(".include \"asm/data/lib/sce/graphdev.c.5/rodata.s\"");
#endif
#endif

#ifdef OBJECT_6
typedef unsigned long long gs_word;
typedef unsigned int quadword __attribute__((mode(TI)));
extern int printf(const char *format, ...);
extern const char imageTooLarge[];

#ifdef VERSION_US_2_0
/* US 2.0 pools the switch table and both diagnostics in the first object. */
__asm__(".pushsection .rodata,\"ae\",@progbits\n.popsection\nimageTooLarge = gsSyncMessages + 400\n"
	".macro lui reg,hi\n.purgem lui\nlui \\reg,%hi(gsSyncMessages + 448)\n.endm\n"
	".macro addiu dst,src,lo\n.purgem addiu\naddiu \\dst,\\src,%lo(gsSyncMessages + 448)\n.endm");
#else
__asm__(".pushsection .rodata\nimageTooLarge:\n"
	".asciz \"sceGsSetDefLoadImage: too big size\\r\\n\"\n.popsection");
#endif

/* The EE extends stride before x and keeps the destination in the last move. */
__asm__(".macro sra fmt,raw,sh\n.purgem sra\nsra \\fmt,\\raw,\\sh\n.macro sra x,a,b\n"
	".purgem sra\n.macro sra stride,c,d\n.purgem sra\nsra \\stride,\\c,\\d\n"
	"sra \\x,\\a,\\b\n.macro sra y,e,f\n.purgem sra\n.macro daddu env,src,z\n"
	".purgem daddu\n.macro sra base,g,h\n.purgem sra\nsra \\base,\\g,\\h\n"
	"sra \\y,\\e,\\f\n.macro sra w,i,j\n.purgem sra\nsra \\w,\\i,\\j\n"
	".macro sra rows,k,l\n.purgem sra\nsra \\rows,\\k,\\l\ndaddu \\env,\\src,\\z\n.endm\n"
	".endm\n.endm\n.endm\n.endm\n.endm\n.endm\n.endm");

int sceGsSetDefLoadImage(gs_word *arg_env, short arg_base, short arg_stride, short arg_format, short arg_x, short arg_y,
			 short arg_width, short arg_height)
{
	register gs_word *env __asm__("$14") = arg_env;
	register int format __asm__("$13") = arg_format;
	register int x __asm__("$15") = arg_x;
	register int y __asm__("$24") = arg_y;
	register int stride __asm__("$12") = arg_stride;
	register int base __asm__("$7") = arg_base;
	register int width __asm__("$10") = arg_width;
	register int height __asm__("$8") = arg_height;
	register int total __asm__("$3");
	register int pixels __asm__("$2");
	register int count __asm__("$6") = 0;

	/* Convert the pixel count to 128-bit transfer units. */
	switch (format) {
	case 0:
	case 48:
		pixels = width * height;
		__asm__("" : "+r"(pixels));
		count = pixels >> 2;
		break;
	case 1:
	case 49:
		total = width * height;
		__asm__("" : "+r"(total));
		pixels = total * 3;
		__asm__("" : "+r"(pixels));
		count = pixels >> 4;
		break;
	case 2:
	case 10:
	case 50:
	case 58:
		pixels = width * height;
		__asm__("" : "+r"(pixels));
		count = pixels >> 3;
		break;
	case 19:
	case 27:
		pixels = width * height;
		__asm__("" : "+r"(pixels));
		count = pixels >> 4;
		break;
	case 20:
	case 36:
	case 44:
		pixels = width * height;
		__asm__("" : "+r"(pixels));
		count = pixels >> 5;
		break;
	}
	if (count > 32767) {
		printf(imageTooLarge);
		return 0;
	}
	{
		/* Set the GIF tags, transfer buffer, origin and extent. */
		register gs_word image __asm__("$4");
		register gs_word header __asm__("$5");
		register gs_word desc __asm__("$11");
		register gs_word buffer __asm__("$6");
		register gs_word pos __asm__("$9");
		register gs_word size __asm__("$10");
		register gs_word loops __asm__("$3");
		register gs_word mask __asm__("$7");
		register quadword empty __asm__("$2") = 0;
		register gs_word value __asm__("$2"), end __asm__("$3");
		register gs_word pitch __asm__("$12"), rows __asm__("$8");
		register gs_word psm __asm__("$13");
		__asm__ volatile("" : "+r"(empty));
		loops = count & 32767;
		__asm__ volatile("" : "+r"(loops) : : "memory");
		*(quadword *)(env + 10) = empty;
		__asm__ volatile("" : "+r"(base) : : "memory");
		buffer = (gs_word)base << 48;
		__asm__ volatile("" : "+r"(buffer) : : "memory");
		*(quadword *)env = empty;
		mask = ~(3ULL << 58);
		__asm__ volatile("" : "+r"(mask) : : "memory");
		image = env[10];
		value = ~32767ULL;
		__asm__ volatile("" : "+r"(image), "+r"(value) : : "memory");
		header = env[0];
		pitch = (gs_word)stride << 48;
		__asm__ volatile("" : "+r"(header), "+r"(pitch) : : "memory");
		image &= value;
		__asm__ volatile("" : "+r"(image) : : "memory");
		desc = env[1];
		__asm__ volatile("" : "+r"(desc));
		header &= value;
		image |= loops;
		__asm__ volatile("" : "+r"(desc), "+r"(header), "+r"(image));
		value = 4;
		end = 0x8000;
		__asm__ volatile("" : "+r"(value), "+r"(end));
		header |= value;
		image |= end;
		__asm__ volatile("" : "+r"(image), "+r"(header));
		value = (1ULL << 60) - 1;
		end = ~15ULL;
		__asm__ volatile("" : "+r"(value), "+r"(end));
		header &= value;
		desc &= end;
		image &= mask;
		__asm__ volatile("" : "+r"(header), "+r"(desc), "+r"(image));
		buffer = (long long)buffer >> 16;
		size = (gs_word)width << 48;
		rows = (gs_word)height << 48;
		__asm__ volatile("" : "+r"(buffer), "+r"(size), "+r"(rows));
		buffer |= pitch;
		rows = (long long)rows >> 16;
		__asm__ volatile("" : "+r"(buffer), "+r"(rows));
		value = 1ULL << 60;
		end = 14;
		mask = 2ULL << 58;
		__asm__ volatile("" : "+r"(value), "+r"(end), "+r"(mask));
		pos = (gs_word)x << 48;
		size = (long long)size >> 48;
		__asm__ volatile("" : "+r"(pos), "+r"(size));
		header |= value;
		size |= rows;
		desc |= end;
		image |= mask;
		__asm__ volatile("" : "+r"(header), "+r"(size), "+r"(desc), "+r"(image));
		psm = (gs_word)format << 56;
		pos = (long long)pos >> 16;
		__asm__ volatile("" : "+r"(psm), "+r"(pos));
		pitch = (gs_word)y << 48;
		__asm__ volatile("" : "+r"(psm), "+r"(pos), "+r"(pitch));
		buffer |= psm;
		pos |= pitch;
		__asm__ volatile("" : "+r"(buffer), "+r"(pos));
		value = 80;
		end = 81;
		mask = 82;
		rows = 83;
		__asm__ volatile("" : "+r"(value), "+r"(end), "+r"(mask), "+r"(rows) : : "memory");
		env[10] = image;
		env[0] = header;
		env[1] = desc;
		env[2] = buffer;
		env[3] = value;
		env[4] = pos;
		env[5] = end;
		env[6] = size;
		env[7] = mask;
		env[9] = rows;
		env[8] = 0;
	}
	__asm__ volatile("sync" ::: "memory");
	return 6;
}
__asm__(".text\n.align 3");
#ifndef VERSION_US_2_0
__asm__(".pushsection .rodata\n.align 3\n.globl displayError\ndisplayError:\n"
	".asciz \"sceGsDefDispEnv:Not support displaymode for %d!!\\n\"\n.align 3\n.popsection");
#endif
#endif

#ifdef OBJECT_7
extern int GsGetIMR(void);
extern void GsPutIMR(int mask);

int sceGsPutIMR(int mask)
{
	int previous = GsGetIMR();

	GsPutIMR(mask);
	return previous;
}

__asm__(".text\n.align 3");
#endif

#ifdef OBJECT_8
void sceGsSetHalfOffset(void *draw, short cx, short cy, short field)
{
	unsigned long long *regs = draw;
	unsigned long long scissor = regs[6];
	int ymax = (scissor >> 48) & 0x7ff;
	int xmax = (scissor >> 16) & 0x7ff;
	unsigned long long y = cy - ((unsigned long long)(ymax + 1) >> 1);
	unsigned long long x = cx - ((unsigned long long)(xmax + 1) >> 1);
	register unsigned long long offset __asm__("$2");

	offset = y << 4;
	x <<= 4;
	if (field)
		regs[4] = x | ((offset + 8) << 32);
	else
		regs[4] = x | (y << 36);
}
#endif

#ifdef OBJECT_9
extern int GsGetIMR(void);

int sceGsGetIMR(void)
{
	int mask = GsGetIMR();

	__asm__("" : "+r"(mask));
	return mask;
}

__asm__(".text\n.align 3");
#endif

#ifdef OBJECT_10
extern struct gs_params *sceGsGetGParam(void);
extern int printf(const char *format, ...);
extern const char displayError[];
typedef unsigned long long gs_word;

#ifdef VERSION_US_2_0
__asm__("displayError = gsSyncMessages + 688");
#endif

void sceGsSetDefDispEnv(gs_word *env, short format, short width, short height, short arg_dx, short arg_dy)
{
	register int dx __asm__("$20") = arg_dx;
	register int dy __asm__("$18") = arg_dy;
	struct gs_params *p = sceGsGetGParam();
	register int scale __asm__("$2");

	register int vert __asm__("$3"), field __asm__("$6"), horiz __asm__("$5");
	register int pixels __asm__("$4"), col __asm__("$7"), row __asm__("$5");
	register gs_word top __asm__("$7"), mag __asm__("$10"), left __asm__("$5");
	register gs_word xpos __asm__("$3"), extent __asm__("$3"), display __asm__("$2");
	register gs_word lines __asm__("$6"), origin __asm__("$5"), span __asm__("$4");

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
			__asm__("" : "+r"(field), "+r"(top), "+r"(scale));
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
			__asm__("or %0,%1,%0" : "+r"(extent) : "r"(mag));
			scale--;
			goto pack;
		} else {
			/* Progressive display uses the full height. */
			lines = (gs_word)(height - 1) << 44;
			scale = (width + 2559) / width;
			row = dy + 25;
			__asm__("" : "+r"(row), "+r"(lines));
			origin = (gs_word)(row & 4095) << 12;
			__asm__("" : "+r"(origin), "+r"(scale));
			col = dx * scale;
			pixels = scale * width;
			__asm__("" : "+r"(col), "+r"(pixels));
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
			__asm__("" : "+r"(field), "+r"(top), "+r"(scale));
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
			__asm__("or %0,%1,%0" : "+r"(extent) : "r"(mag));
		pack:
			display = (gs_word)scale << 44;
			display = left | display;
			__asm__("" : "+r"(display), "+r"(extent));
			extent |= display;
			__asm__("" : "+r"(extent));
			display = extent | top;
			__asm__("" : "+r"(display));
			env[3] = display;
		} else {
			/* Progressive display uses the full height. */
			lines = (gs_word)(height - 1) << 44;
			scale = (width + 2559) / width;
			row = dy + 36;
			__asm__("" : "+r"(row), "+r"(lines));
			origin = (gs_word)(row & 4095) << 12;
			__asm__("" : "+r"(origin), "+r"(scale));
			col = dx * scale;
			pixels = scale * width;
			__asm__("" : "+r"(col), "+r"(pixels));
			scale--;
			xpos = (gs_word)col + 656;
		progressive:
			display = (gs_word)scale << 23;
			__asm__ volatile("" : "+r"(display), "+r"(xpos));
			xpos &= 4095;
			__asm__("" : "+r"(xpos));
			pixels--;
			xpos |= lines;
			__asm__("" : "+r"(pixels), "+r"(xpos));
			span = (gs_word)pixels << 32;
			display |= span;
			__asm__("" : "+r"(display));
			display |= xpos;
			__asm__("" : "+r"(display));
			env[3] = display | origin;
		}
	} else {
		printf(displayError, p->video);
	}
	env[4] = 0;
}
#endif

#ifdef OBJECT_11
extern struct gs_params *sceGsGetGParam(void);

#define GS_REG(address) (*(volatile unsigned long long *)(address))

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

__asm__(".text\n.align 3");
#endif

#ifdef OBJECT_12
extern struct gs_params *sceGsGetGParam(void);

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

__asm__(".text\n.align 3");
#endif

#ifdef OBJECT_13
extern short sceGszbufaddr(short format, short width, short height);
typedef unsigned long long gs_word;

int sceGsSetDefDrawEnv(gs_word *env, short format, short width, short height, short test, short zformat)
{
	env[1] = 76;
	env[0] = ((gs_word)(((width + 63) >> 6) & 63) << 16) | ((gs_word)(format & 15) << 24);
	env[3] = 78;
	if (!test)
		env[2] = (gs_word)sceGszbufaddr(format, width, height) | ((gs_word)(zformat & 15) << 24) | (1ULL << 32);
	else
		env[2] = (gs_word)sceGszbufaddr(format, width, height) | ((gs_word)(zformat & 15) << 24);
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

__asm__(".text\n.align 3");

#endif

#ifdef OBJECT_14
typedef unsigned long long gs_word;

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

__asm__(".text\n.align 3");

#endif

#ifdef OBJECT_15
#ifdef VERSION_US_2_0
extern const char drawTimeout[];
#else
#define drawTimeout "sceGsPutDrawEnv: DMA Ch.2 does not terminate\r\n"
#endif

extern int printf(const char *format, ...);

int sceGsPutDrawEnv(const unsigned long long *env)
{
	unsigned int spins = 0;
	unsigned int address = (unsigned int)env;

	while (*(volatile unsigned int *)0x1000a000 & 0x100) {
		if (spins++ > 0x1000000) {
			printf(drawTimeout);
			return -1;
		}
	}
	*(volatile unsigned int *)0x1000a020 = (int)(*env & 0x7fff) + 1;
	if ((address & 0x70000000) == 0x70000000)
		*(volatile unsigned int *)0x1000a010 = (address & 0xfffffff) | 0x80000000;
	else
		*(volatile unsigned int *)0x1000a010 = address & 0xfffffff;
	*(volatile unsigned int *)0x1000a000 = 0x101;
	return 0;
}

__asm__(".text\n.align 3");
#endif
