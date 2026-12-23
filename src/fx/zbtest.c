#include "../../include/ps2regs.h"
#include "../../include/zbtest_layout.h"
typedef struct {
	int unk00;
	int unk04;
	int unk08;
	int vram;
	unsigned short unk10;
	unsigned short z;
	int unk14;
} ZBPoint;

typedef struct {
	int unk00;
	int unk04;
	int unk08;
	float x;
	float y;
	int size;
	unsigned int col;
} Glow;

typedef struct {
	int unk00;
	int unk04;
	float x;
	float y;
	float z;
	int unk14;
} FlareFx;

typedef struct {
	int unk00;
	int unk04;
	float x, y, z;
	float dx, dy, dz;
} Torch;

extern void preloadAddTexName(const char *name, void *arg);
extern int preloadGetTexName(const char *name);
extern void *memAlloc(int size, int eter);
extern void *memset(void *s, int c, unsigned int n);
extern int lvGetGlowTexNum(void);
extern void emLoadTextureName(const char *name, void *arg, int *out);
extern void obInstGfx(void *inst, int flag);
#ifdef VERSION_US_1_1
extern void propAddPreLoad(int type);
extern const char torchTextureName[];
__asm__(".pushsection .rodata,\"a\",@progbits\n.set torchTextureName, . + 0x1d0\n.popsection");
#endif

extern int lvlevelnum;
extern int restart;
extern int lastfrbuf;

#ifdef VERSION_US_2_0
extern const char *flareTexturenames[8] __asm__("flareTexturenames__0036a290");
extern ZBPoint *zbval[4];
extern const char *glowtextures[];
extern int flareTextureNum[8] __asm__("flareTextureNum__0036a5b8");
#elif defined(VERSION_US_1_1)
extern const char *flareTexturenames[8] __asm__("flareTexturenames__0035f310");
extern ZBPoint *zbval[4];
extern const char *glowtextures[];
extern int flareTextureNum[8] __asm__("flareTextureNum__0035f638");
#else
extern const char *flareTexturenames[8] __asm__("flareTexturenames__0036a620");
extern ZBPoint *zbval[4];
extern const char *glowtextures[];
extern int flareTextureNum[8] __asm__("flareTextureNum__0036a948");
#endif

__asm__(".include \"asm/data/fx/zbtest.c.0/data.s\"");
#ifdef VERSION_EU
__asm__(".pushsection .rodata,\"a\",@progbits\n.globl weatherWindConstants\n.set weatherWindConstants, . + 0x1f8\n.popsection");
#endif
__asm__(".include \"asm/data/fx/zbtest.c.0/rodata.0000_00e0.s\"");

#ifdef VERSION_EU
#define GLOW_SCALE 0.5333333f
#else
#define GLOW_SCALE 0.46666667f
#endif

#ifdef VERSION_US_2_0
void *zbuffer __attribute__((section(".sdata"))) = 0;
int glowtexnum __attribute__((section(".sdata"))) = -1;
TorchProp *torchprop __attribute__((section(".sdata"))) = 0;
int CurrentAddIndex __attribute__((section(".sdata"))) = 0;
int gs_simagenum __attribute__((section(".sdata"))) = 0;
#else
extern int li3;
extern void *zbuffer;
extern int glowtexnum;
extern TorchProp *torchprop;
extern int CurrentAddIndex;
extern int gs_simagenum;
__asm__(".include \"asm/data/fx/zbtest.c.0/sdata.s\"");
#endif

extern int addptr;
extern int testptr;
extern int drawptr;
extern int numglows;
extern int numflarefx;
extern int numtorches;

__asm__(
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 2\n"
	"\t.globl addptr\naddptr: .space 4\n"
	"\t.globl testptr\ntestptr: .space 4\n"
	"\t.globl drawptr\ndrawptr: .space 4\n"
	"\t.globl numglows\nnumglows: .space 4\n"
	"\t.globl numflarefx\nnumflarefx: .space 4\n"
	"\t.globl numtorches\nnumtorches: .space 4\n"
	"\t.popsection\n"
);

#ifdef VERSION_US_2_0
int numzbvals[4] __attribute__((section(".bss")));
Glow glows[60] __attribute__((section(".bss")));
FlareFx flares[12] __attribute__((section(".bss")));
Torch torches[7] __attribute__((section(".bss")));
#else
extern int numzbvals[4];
extern Glow glows[60];
#ifdef VERSION_US_1_1
extern FlareFx flares[9] __asm__("flares__01fe2a00");
#else
extern FlareFx flares[9] __asm__("flares__01fe71c0");
#endif
extern Torch torches[];
__asm__(".include \"asm/data/fx/zbtest.c.0/bss.s\"");
#endif

typedef unsigned long GSWord;
typedef struct { unsigned int tag[4]; GSWord data[12]; } ImagePacket;
extern int gsdone_sid;
void FlushCache(int);
void WaitSema(int);
void sceGsSyncPath(int,int);
extern GSWord initImage[2] __asm__("init_mp3.111");
#define REG32(a) (*(volatile unsigned int *)(a))
#define REG64(a) (*(volatile GSWord *)(a))
#define SYNC() __asm__ volatile("sync")
typedef unsigned int ImageQuad __attribute__((mode(TI)));
#ifdef VERSION_US_1_1
extern volatile int li4;
#define IMAGE_STAGE(value) li4 = (value)
#else
#define IMAGE_STAGE(value)
#endif

/**
 * Stores an image rectangle from the frame buffer into memory.
 *
 * @param buf Destination buffer.
 * @param base Frame buffer base.
 * @param stride Row stride.
 * @param format Pixel format.
 * @param u Left edge.
 * @param v Top edge.
 * @param w Width.
 * @param h Height.
 * @param dest Destination address.
 */
void sjeStoreImage(void *buf, int base, int stride, int format, int u, int v, int w, int h, int dest)
{
	ImagePacket *p = buf;
	int size, qwc;
	unsigned int spins = 0;
	IMAGE_STAGE(1);
	p->tag[0] = 0;
	p->tag[1] = 0x06008000;
	p->tag[2] = 0x13000000;
	p->tag[3] = 0x50000006;
	p->data[0] = 0x1000000000008005UL;
	p->data[1] = 14;
	p->data[2] = (GSWord)base | ((GSWord)stride << 16) | ((GSWord)format << 24);
	p->data[3] = 80;
	p->data[4] = (GSWord)u | ((GSWord)v << 16);
	p->data[5] = 81;
	p->data[6] = (GSWord)w | ((GSWord)h << 32);
	p->data[7] = 82;
	p->data[8] = 0;
	p->data[9] = 96;
	p->data[10] = 1;
	p->data[11] = 83;
	FlushCache(0);
	IMAGE_STAGE(2);
	switch ((int)((p->data[2] >> 24) & 63)) {
	case 0: case 48: size = w * h * 4; break;
	case 1: case 49: size = w * h * 3; break;
	case 2: case 10: case 50: case 58: size = w * h * 2; break;
	case 19: case 27: size = w * h; break;
	case 20: case 36: case 44: size = (w * h) >> 1; break;
	}
	IMAGE_STAGE(3);
	REG32(0x10009020) = 7;
	qwc = (size >> 4) & 0xfffffff8U;
	REG32(0x10009010) = (unsigned int)p & 0xfffffff;
	REG32(0x10009000) = 257;
	SYNC();
	IMAGE_STAGE(4);
	WaitSema(gsdone_sid);
#ifdef VERSION_US_1_1
	{
		register int status __asm__("$4") = 5;
		li4 = status;
	}
#endif
	{
		register volatile unsigned int *fifo __asm__("$3") = (void *)EE_VIF1_STAT;
		*fifo = 0x800000;
	}
	IMAGE_STAGE(6);
#ifdef VERSION_US_1_1
	REG64(0x12001040) = 1;
#else
	{
		register volatile GSWord *bus __asm__("$2") = (void *)EE_GS_BUSDIR;
		*bus = 1;
	}
#endif
	SYNC();
	IMAGE_STAGE(7);
	REG32(0x10009020) = qwc;
	REG32(0x10009010) = dest & 0xfffffff;
	REG32(0x10009000) = 256;
	SYNC();
	IMAGE_STAGE(8);
	while (REG32(0x10009000) & 256) {
		if (spins++ > 1000000) {
			REG64(0x12001000) = 512;
			REG32(0x10003000) = 1;
			REG32(0x10003c10) = 1;
			return;
		}
	}
	IMAGE_STAGE(9);
	REG32(0x10003c00) = 0;
	SYNC();
	IMAGE_STAGE(10);
	REG64(0x12001040) = 0;
	SYNC();
#ifdef VERSION_US_1_1
	{
		register int status __asm__("$5") = 11;
		li4 = status;
	}
#endif
	{
#ifdef VERSION_US_1_1
		register ImageQuad *src __asm__("$2") = (ImageQuad *)initImage;
		register ImageQuad data __asm__("$4") = *src;
		*(volatile ImageQuad *)EE_VIF1_FIFO = data;
#else
		register GSWord *src __asm__("$3") = initImage;
		register int dst __asm__("$4") = 0x10005000;
		__asm__ volatile("lq $2,0(%0)\n\tsq $2,0(%1)" : : "r"(src), "r"(dst) : "$2");
#endif
	}
	SYNC();
	IMAGE_STAGE(12);
	sceGsSyncPath(0,0);
#ifdef VERSION_US_1_1
	{
		register int status __asm__("$3") = 13;
		li4 = status;
	}
#endif
}
#undef IMAGE_STAGE
#undef REG32
#undef REG64
#undef SYNC
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/fx/zbtest.c.0/rodata.01cc_0218.s\"");
#elif defined(VERSION_EU)
__asm__(".include \"asm/data/fx/zbtest.c.0/rodata.01cc_0228.s\"");
#else
__asm__(".include \"asm/data/fx/zbtest.c.0/rodata.01cc_01f8.s\"");
#endif

/**
 * Preloads the textures used by flares and torches.
 */
void zbtestPreload(void)
{
	int i;
#ifdef VERSION_US_1_1
	const char **texture;
	texture = flareTexturenames;
	i = 6;
	/* Preserve the original allocation of the loop counter. */
	__asm__("" : : "r"(i));
	do {
		preloadAddTexName(*texture++, 0);
	} while (--i >= 0);
	preloadAddTexName(torchTextureName, 0);
	propAddPreLoad(283);
#else
	for (i = 6; i >= 0; i--) {
		preloadAddTexName(flareTexturenames[6 - i], 0);
	}
#endif
}

/**
 * Restarts the depth test system.
 */
void zbtestRestart(void)
{
	addptr = 2;
	testptr = 2;
	drawptr = 0;
	numzbvals[0] = 0;
	numzbvals[1] = 0;
	numzbvals[2] = 0;
	numglows = 0;
	numflarefx = 0;
	numtorches = 0;
}

#ifdef VERSION_US_1_1
#define MAX_ZBPOS 112
#else
#define MAX_ZBPOS 72
#endif

/**
 * Resets the depth test system for a new level.
 */
void zbtestReset(void)
{
#ifdef VERSION_EU
	zbuffer = (void *)(((unsigned int)memAlloc(0x50040, 1) + 63) & 0xffffffc0U);
#else
	zbuffer = (void *)(((unsigned int)memAlloc(0x46040, 1) + 63) & 0xffffffc0U);
#endif
	if (lvlevelnum != 102) {
		zbval[0] = (ZBPoint *)memAlloc(MAX_ZBPOS * 9 * 24, 1);
		memset(zbval[0], 0, MAX_ZBPOS * 9 * 24);
		zbval[1] = (ZBPoint *)memAlloc(MAX_ZBPOS * 9 * 24, 1);
		memset(zbval[1], 0, MAX_ZBPOS * 9 * 24);
		zbval[2] = (ZBPoint *)memAlloc(MAX_ZBPOS * 9 * 24, 1);
		memset(zbval[2], 0, MAX_ZBPOS * 9 * 24);
	}
	if (lvlevelnum != 104) {
		emLoadTextureName(glowtextures[lvGetGlowTexNum()], 0, &glowtexnum);
	}
	zbtestRestart();
}

/**
 * Runs the depth test restart work that must follow other restarts.
 */
void zbtestRestartAfter(void)
{
}

/**
 * Runs the depth test reset work that must follow other resets.
 */
void zbtestResetAfter(void)
{
	int i;
	for (i = 6; i >= 0; i--) {
		flareTextureNum[6 - i] = *(int *)(preloadGetTexName(flareTexturenames[6 - i]) + 20);
	}
	zbtestRestartAfter();
}

/**
 * Ends the depth test system.
 */
void zbtestEnd(void)
{
	if (!restart) {
		zbuffer = 0;
		zbval[0] = 0;
		zbval[1] = 0;
		zbval[2] = 0;
	}
}

typedef struct {
	int count;
	float offset[10], scale[10];
	int tex[10];
	float rgb[10][3];
} FlareData;

extern FlareData flaredata[3];
extern struct { int x0, x1, xc, w, hw, y0, y1, yc, h, hh; } window;
extern int *currentplayer;
void sceVu0MulMatrix(float *, void *, void *);
void matrixVec3Mul4(float *, float *, float *);
int ilinkGetNumLocalPlayers(void);
float sqrtf(float);
void dlSelectTextureKick(int tex);
void dlTextureRectangleFloat(float x1, float y1, float x2, float y2, int u, int v, int w, int h, unsigned col);

/**
 * Draws a lens flare.
 *
 * @param f Flare to draw.
 */
void flareGfx(FlareFx *f)
{
	float vec[4], pos[4], mat[16];
	int visible;
	int more;
	int type = f->unk04;
	float scale = 1.0f;
	float inv, intensity;
	unsigned int alpha;
	int i;

	if (lvlevelnum == 13) {
		scale = 0.3f;
		type = 2;
	}
	sceVu0MulMatrix(mat, (void *)currentplayer[440], (void *)currentplayer[441]);
	matrixVec3Mul4(mat, &f->x, vec);
	inv = 1.0f / vec[3];
	pos[0] = vec[0] * inv;
	pos[1] = vec[1] * inv;
	pos[2] = vec[2] * inv;
	visible = (vec[2] >= 0.0f && pos[2] >= 0.0f &&
		pos[0] >= -1.0f && pos[0] <= 1.0f &&
		pos[1] >= -1.0f && pos[1] <= 1.0f);
	if (visible) {
		intensity = 1.4f - sqrtf(pos[0] * pos[0] + pos[1] * pos[1]);
		{
			float mul = (intensity > 1.0f ? 1.0f : intensity) * scale;
			alpha = mul * (unsigned int)f->unk14;
		}

		for (i = 0; (more = i < flaredata[type].count); i++) {
			float g = flaredata[type].rgb[i][1] * 127.0f;
			float r = flaredata[type].rgb[i][0] * 127.0f;
			float b = flaredata[type].rgb[i][2] * 127.0f;
			unsigned int red = (unsigned int)r << 24;
			unsigned int redAlpha = red | alpha;
			unsigned int blue = (unsigned int)b << 8;
			unsigned int green = (unsigned int)g << 16;
			unsigned int bg = blue | green;
			unsigned int col = redAlpha | bg;
			float x = window.xc + window.hw * pos[0] * flaredata[type].offset[i];
			float y = window.yc + window.hh * -pos[1] * flaredata[type].offset[i];
			float width = flaredata[type].scale[i] * 256.0f * (60.0f / ((float *)currentplayer)[65]);
			float h, w = ilinkGetNumLocalPlayers() >= 2 ? width * 0.5f : width;

			h = w * GLOW_SCALE;
			dlSelectTextureKick(flareTextureNum[flaredata[type].tex[i]]);
			dlTextureRectangleFloat(x - w, y - h, x + w, y + h, 0, 0, 1024, 1024, col);
		}
	}
}

#ifdef VERSION_US_1_1
/**
 * Draws a torch glow.
 *
 * @param t Torch to draw.
 * @note Quirk: two build variants exist and differ in their arguments.
 */
void torchGfx(Torch *t)
{
	TorchProp *p = torchprop;
	p->x = t->x;
	p->y = t->y;
	p->z = t->z;
	p->dx = t->dx;
	p->dy = t->dy;
	p->dz = t->dz;
	obInstGfx(p->unk20, 1);
}
#else
/**
 * Draws a torch glow.
 *
 * @note Quirk: this variant takes no torch argument and draws nothing.
 */
void torchGfx(void)
{
}
#endif
typedef struct { unsigned short w, h; int pad[9]; } GlowTexInfo;
typedef struct { int pad; GlowTexInfo *texinfos; } GlowTexBuffer;
extern GlowTexBuffer *thistexbuf;
void dlSetZB(int mode);
void dlSetBlend(int mode);
void dlSetDitherMatrix(int mode);
void drawTorch(Torch *t) __asm__("torchGfx");

/**
 * Draws the depth tested glows for the frame.
 */
void zbtestGfx(void)
{
    int w, h, i;
    register int offset __asm__("$3") = glowtexnum * 40;
    register GlowTexInfo *base __asm__("$2") = thistexbuf->texinfos;
    register GlowTexInfo *tex __asm__("$3") = (GlowTexInfo *)(offset + (int)base);
    __asm__("" : "+r"(tex));
    w = tex->w;
    h = tex->h;
    dlSelectTextureKick(glowtexnum);
    dlSetZB(0);
    dlSetDitherMatrix(2);
    for (i = 0; i < numglows; i++) {
        Glow *g = &glows[i];
        if (g->unk00 == *currentplayer) {
            register float dx __asm__("$f12") = g->size;
            float dy = dx * GLOW_SCALE;
            unsigned alpha = g->col & 255;
            dlTextureRectangleFloat(g->x - dx, g->y - dy, g->x + dx, g->y + dy, 0, 0, w << 4, h << 4, g->col);
            if (g->col - alpha != 0x7f7f7f00) {
                register float half __asm__("$f13") = dy * 0.75f;
                dx = g->size * 0.75f;
                dlTextureRectangleFloat(g->x - dx, g->y - half, g->x + dx, g->y + half, 0, 0, w << 4, h << 4,
                                        alpha | 0x7f7f7f00);
            }
        }
    }
#ifdef VERSION_US_1_1
    dlSetBlend(3);
#else
    dlSetBlend(2);
#endif
    for (i = 0; i < numflarefx; i++) {
        if (flares[i].unk00 == *currentplayer)
            flareGfx(&flares[i]);
    }
    dlSetDitherMatrix(1);
    dlSetZB(3);
    for (i = 0; i < numtorches; i++) {
        Torch *torch = (Torch *)(i * 32 + (char *)torches);
        if (torch->unk00 == *currentplayer)
            drawTorch(torch);
    }
}

#ifdef VERSION_US_1_1
/**
 * Starts adding glow points for the frame.
 *
 * @note Quirk: two build variants exist and one returns a value.
 */
void zbtestStartAddGlow(void)
{
	CurrentAddIndex = 0;
	if (numzbvals[addptr] < 112) {
		int i;
		for (i = 0; i < 9; i++) {
			zbval[addptr][numzbvals[addptr] * 9 + i].unk00 = -1;
		}
	}
}

/**
 * Finishes adding glow points for the frame.
 *
 * @note Quirk: two build variants exist and share this name.
 */
void zbtestEndAddGlow(void)
{
	if (numzbvals[addptr] < 112) {
		numzbvals[addptr]++;
	}
}
#else
/**
 * Starts adding glow points for the frame.
 *
 * @return Result of the setup pass.
 * @note Quirk: two build variants exist and one returns a value.
 */
int zbtestStartAddGlow(void)
{
	int n = numzbvals[addptr];
	CurrentAddIndex = 0;
	if (n < MAX_ZBPOS) {
		int i;
		ZBPoint *p = &zbval[addptr][n * 9];
		for (i = 8; i >= 0; i--) {
			p->unk00 = -1;
			p++;
		}
		return 1;
	}
	return 0;
}

/**
 * Finishes adding glow points for the frame.
 *
 * @note Quirk: two build variants exist and share this name.
 */
void zbtestEndAddGlow(void)
{
	if (numzbvals[addptr] < MAX_ZBPOS && CurrentAddIndex > 0) {
		numzbvals[addptr]++;
	}
}
#endif

/**
 * Adds one glow test point.
 *
 * @param a First tag.
 * @param b Second tag.
 * @param c Third tag.
 * @param x Screen x.
 * @param y Screen y.
 * @param depth Depth to test against.
 * @param flag Behaviour flag.
 */
void zbtestAddPoint(int a, int b, int c, int x, int y, int depth, int flag)
{
	int offset = (y * 640 + x) * 2;
	int first = a;
	int n = numzbvals[addptr];
	int second = b;
	int slot;
	if (n < MAX_ZBPOS && (slot = CurrentAddIndex) < 9) {
		int idx = n * 9 + slot;
		ZBPoint **base = zbval;
		int bytes = idx * sizeof(ZBPoint);
		ZBPoint *points = base[addptr];
		ZBPoint *p;
		p = (ZBPoint *)(bytes + (int)points);
		p->unk00 = first;
		p->vram = offset;
		p->unk04 = second;
		p->unk08 = c;
		p->unk10 = depth;
		p->unk14 = flag;
		CurrentAddIndex = slot + 1;
	}
}
/**
 * Draws one glow sprite.
 *
 * @param u0 First tag.
 * @param u1 Second tag.
 * @param x Screen x.
 * @param y Screen y.
 * @param sz Sprite size.
 * @param col Packed colour.
 */
void zbtestDrawGlow(int u0, int u1, float x, float y, int sz, unsigned int col) {
    if (numglows < 60) {
        Glow *g = &glows[numglows++];
        g->size = (float)sz;
        g->unk00 = u0;
        g->unk08 = u1;
        g->x = x;
        g->y = y;
        g->col = col;
    }
}

/**
 * Draws a flare effect at a position.
 *
 * @param u0 First tag.
 * @param u1 Second tag.
 * @param pos World position.
 * @param u2 Third tag.
 */
void zbtestDrawFlareFx(int u0, int u1, float *pos, int u2)
{
	if (numflarefx < 12) {
		FlareFx *f = &flares[numflarefx++];
		f->x = pos[0];
		f->unk14 = u2;
		f->y = pos[1];
		f->unk00 = u0;
		f->unk04 = u1;
		f->z = pos[2];
	}
}

#ifdef VERSION_US_1_1
#define MAX_TORCHES 40
#else
#define MAX_TORCHES 0
#endif

/**
 * Draws a torch beam between two points.
 *
 * @param u0 First tag.
 * @param u1 Second tag.
 * @param p1 Start point.
 * @param p2 End point.
 */
void zbtestDrawTorch(int u0, int u1, float *p1, float *p2)
{
	if (numtorches < MAX_TORCHES) {
		Torch *t = &torches[numtorches++];
		t->unk00 = u0;
		t->x = p1[0];
		t->unk04 = u1;
		t->y = p1[1];
		t->z = p1[2];
		t->dx = p2[0];
		t->dy = p2[1];
		t->dz = p2[2];
	}
}

/**
 * Moves the add pointer to the next test slot.
 */
void zbtestAdvanceAddPtr(void)
{
	addptr = (addptr + 1) % 3;
}

/**
 * Moves the test pointer to the next test slot.
 */
void zbtestAdvanceTestPtr(void)
{
	testptr = (testptr + 1) % 3;
}

/**
 * Moves the draw pointer to the next test slot.
 */
void zbtestAdvanceDrawPtr(void)
{
	numglows = 0;
	numzbvals[drawptr] = 0;
	numflarefx = 0;
	numtorches = 0;
	drawptr = (drawptr + 1) % 3;
}

/**
 * Copies the depth buffer so glow points can be tested against it.
 */
void zbtestCopyZB(void)
{
#ifdef VERSION_US_1_1
	li3 = 1;
#endif
#ifdef VERSION_EU
	sjeStoreImage((char *)(torches + MAX_TORCHES) + gs_simagenum * 112, 2560, 10, 50, 0, 0, 640, 256, (int)zbuffer);
#else
	sjeStoreImage((char *)(torches + MAX_TORCHES) + gs_simagenum * 112, 2560, 10, 50, 0, 0, 640, 224, (int)zbuffer);
#endif
#ifdef VERSION_US_1_1
	li3 = 0;
#endif
	gs_simagenum = 1 - gs_simagenum;
}

/**
 * Runs the depth test over the queued glow points.
 */
void zbtestDoTest(void)
{
	int count = numzbvals[testptr] * 9;
	int i;
	for (i = 0; i < count; i++) {
		ZBPoint *p = &zbval[testptr][i];
		if (p->unk00 >= 0) {
			p->z = *(unsigned short *)((char *)zbuffer + p->vram);
		}
	}
}

/**
 * Gets how visible a glow is after the depth test.
 *
 * @param id Glow id.
 * @param second Nonzero to read the second sample.
 * @param c Extra argument.
 * @return The visibility bias.
 */
int zbtestGetVisibleBias(int id, int second, int c)
{
	register int a __asm__("$11") = id;
	register int b __asm__("$13") = second;
	int i;
	int visible;
	for (i = 0, visible = 0; i < numzbvals[drawptr]; i++) {
		ZBPoint *p = &zbval[drawptr][i * 9];
		if (p->unk04 == b && p->unk08 == c && p->unk00 == a) {
			register int j __asm__("$6");
			register int z __asm__("$3");
			register int prev __asm__("$2");
			register int sq __asm__("$5");
			register int bias __asm__("$9");
			register int sign __asm__("$4");
			/* Prime the depth comparison before visiting the rest of the samples. */
			__asm__("lhu %0,18(%5)\n\tli %1,65535\n\tlhu %2,16(%5)\n\tli %3,-1\n\t"
				".set push\n\t.set arch=r5900\n\tmult %4,%0,%0\n\t.set pop"
				: "=r"(z), "=r"(bias), "=r"(prev), "=r"(sign), "=r"(sq) : "r"(p));
			__asm__("daddu %0,$0,$0" : "=r"(j) : "r"(sq));
			accumulate: {
				int diff = z - prev;
				register int threshold __asm__("$2") = sign < sq ? sq : sq + bias;
				++j;
				if (diff < (threshold >> 16)) {
					visible += p->unk14;
					__asm__("nop" : "+r"(visible));
				}
				p++;
				if (j >= 9 || p->unk00 != a) goto done;
				sign = -1;
				
				z = p->z;
				prev = p->unk10;
				sq = z * z;
				goto accumulate;
			}
		}
	}
done:
	return visible;
}
