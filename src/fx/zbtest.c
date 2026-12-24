#include "../../include/ps2regs.h"
#include "../../include/zbtest_layout.h"
#include "../../include/boss.h"
#include "../../include/zbtest.h"
#include "../../include/preload.h"
#include "../../include/lv.h"
#include "../../include/fx.h"
#include "../../include/mem.h"
#include "../../include/em.h"
void obInstGfx(void *inst, int flag);
void propAddPreLoad(int type);

/** Texture path of flare sprite 7. */
const char flare7TextureName[] = "host0:textures/misc/flare7.qpm";
/** Texture path of flare sprite 6. */
const char flare6TextureName[] = "host0:textures/misc/flare6.qpm";
/** Texture path of flare sprite 5. */
const char flare5TextureName[] = "host0:textures/misc/flare5.qpm";
/** Texture path of flare sprite 4. */
const char flare4TextureName[] = "host0:textures/misc/flare4.qpm";
/** Texture path of flare sprite 3. */
const char flare3TextureName[] = "host0:textures/misc/flare3.qpm";
/** Texture path of flare sprite 2. */
const char flare2TextureName[] = "host0:textures/misc/flare2.qpm";
/** Texture path of flare sprite 1. */
const char flare1TextureName[] = "host0:textures/misc/flare1.qpm";

#ifdef VERSION_EU
#define GLOW_SCALE 0.5333333f
#else
#define GLOW_SCALE 0.46666667f
#endif

#ifdef VERSION_US_1_1
int li3 __attribute__((section(".sdata"))) = 0;
volatile int li4 __attribute__((section(".sdata"))) = 0;
#endif
void *zbuffer __attribute__((section(".sdata"))) = 0;
int glowtexnum __attribute__((section(".sdata"))) = -1;
TorchProp *torchprop __attribute__((section(".sdata"))) = 0;
int CurrentAddIndex __attribute__((section(".sdata"))) = 0;
int gs_simagenum __attribute__((section(".sdata"))) = 0;

int addptr __attribute__((section(".sbss"))) = 0;
int testptr __attribute__((section(".sbss"))) = 0;
int drawptr __attribute__((section(".sbss"))) = 0;
int numglows __attribute__((section(".sbss"))) = 0;
int numflarefx __attribute__((section(".sbss"))) = 0;
int numtorches __attribute__((section(".sbss"))) = 0;

#ifdef VERSION_US_1_1
#define MAX_TORCHES 40
#else
#define MAX_TORCHES 0
#endif
/* The storage behind the torches, in records, that zbtestCopyZB stores the depth copy packets in: 224 bytes. */
#define COPY_PACKET_SLOTS 7

int numzbvals[4] __attribute__((section(".bss"))) = { 0 };
Glow glows[60] __attribute__((section(".bss"))) = { { 0 } };
FlareFx flares[12] __attribute__((section(".bss"))) = { { 0 } };
Torch torches[MAX_TORCHES + COPY_PACKET_SLOTS] __attribute__((section(".bss"))) = { { 0 } };

void FlushCache(int);
int WaitSema(int);
int sceGsSyncPath(int,int);
#define REG32(a) (*(volatile unsigned int *)(a))
#define REG64(a) (*(volatile GSWord *)(a))
#define SYNC() __asm__ volatile("sync")

#ifdef VERSION_US_1_1
#define IMAGE_STAGE(value) li4 = (value)
#else
#define IMAGE_STAGE(value)
#endif

/**
 * Stores an image rectangle from the frame buffer into memory.
 *
 * @behavior Transfers the rectangle from video memory through the VIF FIFO, giving up and resetting the GS and
 * VIF after about a million polls.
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
	IMAGE_STAGE(5);
	*(volatile unsigned int *)EE_VIF1_STAT = 0x800000;
	IMAGE_STAGE(6);
#ifdef VERSION_US_1_1
	REG64(0x12001040) = 1;
#else
	{
		volatile GSWord *bus = (void *)EE_GS_BUSDIR;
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
	IMAGE_STAGE(11);
	*(volatile ImageQuad *)EE_VIF1_FIFO = *(ImageQuad *)init_mp3;
	SYNC();
	IMAGE_STAGE(12);
	sceGsSyncPath(0,0);
	IMAGE_STAGE(13);
}
#undef IMAGE_STAGE
#undef REG32
#undef REG64
#undef SYNC
#ifdef VERSION_US_1_1
const char torchTextureName[] = "host0:textures/misc/torch.qpm";
#endif

/**
 * Texture paths of the seven flare sprites, followed by a null entry.
 * @behavior zbtestPreload and zbtestResetAfter walk the first seven.
 */
const char *flareTexturenames[8] = {
	flare1TextureName, flare2TextureName, flare3TextureName, flare4TextureName,
	flare5TextureName, flare6TextureName, flare7TextureName, 0,
};

/**
 * The three lens flare types.
 * @behavior flareGfx picks one by the flare type.
 */
FlareData flaredata[3] = {
	{
		8,
		{ -1.5f, -1.2f, -0.7f, -0.4f, -0.2f, 0.4f, 0.6f, 1.0f },
		{ 0.3f, 0.1f, 0.15f, 0.1f, 0.05f, 0.07f, 0.1f, 0.6f },
		{ 3, 4, 3, 2, 5, 4, 5, 6 },
		{
			{ 0.3f, 1.0f, 0.3f },
			{ 0.3f, 1.0f, 0.5f },
			{ 0.5f, 0.5f, 1.0f },
			{ 0.8f, 0.8f, 1.0f },
			{ 1.0f, 1.0f, 1.0f },
			{ 0.5f, 0.75f, 1.0f },
			{ 0.5f, 0.5f, 1.0f },
			{ 0.3f, 0.3f, 0.8f },
		},
	},
	{
		5,
		{ -0.7f, -0.4f, 0.4f, 0.6f, 1.0f, 1.1f },
		{ 0.3f, 0.35f, 0.05f, 0.1f, 0.6f, 0.4f },
		{ 3, 0, 5, 4, 6, 3 },
		{
			{ 0.3f, 0.5f, 0.7f },
			{ 0.5f, 0.5f, 0.8f },
			{ 0.5f, 0.5f, 1.0f },
			{ 0.3f, 0.7f, 1.0f },
			{ 1.0f, 1.0f, 1.0f },
			{ 0.5f, 0.75f, 1.0f },
		},
	},
	{
		7,
		{ -1.5f, -1.2f, -0.7f, -0.4f, -0.2f, 0.4f, 0.6f },
		{ 0.3f, 0.1f, 0.15f, 0.1f, 0.05f, 0.07f, 0.1f },
		{ 3, 4, 3, 2, 5, 4, 5 },
		{
			{ 0.3f, 1.0f, 0.3f },
			{ 0.3f, 1.0f, 0.5f },
			{ 0.5f, 0.5f, 1.0f },
			{ 0.8f, 0.8f, 1.0f },
			{ 1.0f, 1.0f, 1.0f },
			{ 0.5f, 0.75f, 1.0f },
			{ 0.5f, 0.5f, 1.0f },
		},
	},
};


/**
 * The three rotating sample buffers and one unused entry.
 * @behavior Allocated by zbtestReset and dropped by zbtestEnd.
 */
ZBPoint *zbval[4] = { 0 };

/**
 * GIF tag quadword that sjeStoreImage sends through the VIF1 FIFO to drain the transfer.
 */
GSWord init_mp3[2] = { 0x06000000, 0 };

/**
 * Glow texture paths, indexed by lvGetGlowTexNum.
 */
const char *glowtextures[2] __attribute__((section(".data"))) = { "host0:textures/misc/glow_128.qpm", 0 };

#ifdef VERSION_EU
/**
 * Constants of the wind strength calculation, in the order weatherCalcWindAtTime loads them.
 * @behavior Holds pi, 0.025, 1024 over pi, 0.4, 0.3 and 0.35; on EU they sit at the end of this unit's read only data.
 */
const double weatherWindConstants[6] = { 3.141592653589793, 0.025f, 325.949310302734375, 0.4f, 0.3f, 0.35f };
#endif

/**
 * Loaded texture numbers of the flare sprites.
 * @behavior Filled by zbtestResetAfter and read by flareGfx.
 */
int flareTextureNum[8] = { 0 };

/**
 * Preloads the textures used by flares and torches.
 * @behavior Preloads the seven flare textures and, on US 1.1, the torch texture and prop.
 */
void zbtestPreload(void)
{
	int i;
	for (i = 0; i < 7; i++) {
		preloadAddTexName(flareTexturenames[i], 0);
	}
#ifdef VERSION_US_1_1
	preloadAddTexName(torchTextureName, 0);
	propAddPreLoad(283);
#endif
}

/**
 * Restarts the depth test system.
 * @behavior Resets the ring indices and empties the glow, flare and torch queues.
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
 * @behavior Allocates the depth copy and test point buffers, loads the glow texture and restarts.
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
 * @behavior Does nothing.
 */
void zbtestRestartAfter(void)
{
}

/**
 * Runs the depth test reset work that must follow other resets.
 * @behavior Looks up the flare texture numbers and calls zbtestRestartAfter.
 */
void zbtestResetAfter(void)
{
	int i;
	for (i = 6; i >= 0; i--) {
		flareTextureNum[6 - i] = preloadGetTexName(flareTexturenames[6 - i])->loaded;
	}
	zbtestRestartAfter();
}

/**
 * Ends the depth test system.
 * @behavior Drops the buffer pointers unless the level is restarting.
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

/**
 * Screen rectangle of the current viewport.
 * @behavior flareGfx places flare sprites relative to its centre.
 */
extern struct {
    /** x0: Left edge. x1: Right edge. xc: Horizontal centre. w: Width. hw: Half width. */
    int x0, x1, xc, w, hw;
    /** y0: Top edge. y1: Bottom edge. yc: Vertical centre. h: Height. hh: Half height. */
    int y0, y1, yc, h, hh;
} window;
void sceVu0MulMatrix(float *, void *, void *);
void matrixVec3Mul4(float *, float *, float *);
int ilinkGetNumLocalPlayers(void);
float sqrtf(float);
void dlSelectTextureKick(int tex);
void dlTextureRectangleFloat(float x1, float y1, float x2, float y2, int u, int v, int w, int h, unsigned col);

/**
 * Draws a lens flare.
 *
 * @behavior Projects the flare and, when on screen, draws its sprites along the line through the screen centre.
 * @param f Flare to draw.
 */
void flareGfx(FlareFx *f)
{
	float vec[4], pos[4], mat[16];
	int visible;
	int more;
	int type = f->tagA;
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
			alpha = mul * (unsigned int)f->weight;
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
 * @behavior US 1.1 moves the shared torch prop to the torch and draws it; other builds do nothing.
 * @param t Torch to draw.
 * @note Quirk: two build variants exist and differ in their arguments.
 */
void torchGfx(Torch *t)
{
	TorchProp *p = torchprop;
	p->pos[0] = t->x;
	p->pos[1] = t->y;
	p->pos[2] = t->z;
	p->pitch = t->dx;
	p->yaw = t->dy;
	p->rollOffset = t->dz;
	obInstGfx(p->ob, 1);
}
#else
/**
 * Draws a torch glow.
 *
 * @behavior US 1.1 moves the shared torch prop to the torch and draws it; other builds do nothing.
 * @param t Torch to draw.
 * @note Quirk: this variant draws nothing.
 */
void torchGfx(Torch *t)
{
}
#endif

int dlSetZB(int mode);
int dlSetBlend(int mode);
int dlSetDitherMatrix(int mode);

/**
 * Draws the depth tested glows for the frame.
 * @behavior Draws the queued glows, flares and torches that belong to the current player.
 */
void zbtestGfx(void)
{
    int w, h, i;
    int offset = glowtexnum * 40;
    EmImage *base = thistexbuf->texs;
    EmImage *tex = (EmImage *)(offset + (int)base);
    w = tex->width;
    h = tex->height;
    dlSelectTextureKick(glowtexnum);
    dlSetZB(0);
    dlSetDitherMatrix(2);
    for (i = 0; i < numglows; i++) {
        Glow *g = &glows[i];
        if (g->player == *currentplayer) {
            float size, dx, dy;
            unsigned alpha;
            size = g->size;
            dx = size;
            dy = size * GLOW_SCALE;
            alpha = g->col & 255;
            dlTextureRectangleFloat(g->x - dx, g->y - dy, g->x + dx, g->y + dy, 0, 0, w << 4, h << 4, g->col);
            if (g->col - alpha != 0x7f7f7f00) {
                float half = dy * 0.75f;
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
        if (flares[i].player == *currentplayer)
            flareGfx(&flares[i]);
    }
    dlSetDitherMatrix(1);
    dlSetZB(3);
    for (i = 0; i < numtorches; i++) {
        Torch *torch = &torches[i];
        if (torch->player == *currentplayer)
            torchGfx(torch);
    }
}


#ifdef VERSION_US_1_1
/**
 * Starts adding glow points for the frame.
 *
 * @behavior Marks the test points of the next glow slot empty when the queue has room.
 * @note Quirk: two build variants exist and one returns a value.
 */
void zbtestStartAddGlow(void)
{
	CurrentAddIndex = 0;
	if (numzbvals[addptr] < 112) {
		int i;
		for (i = 0; i < 9; i++) {
			zbval[addptr][numzbvals[addptr] * 9 + i].player = -1;
		}
	}
}

/**
 * Finishes adding glow points for the frame.
 *
 * @behavior Counts the glow being added when the queue has room.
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
 * @behavior Marks the test points of the next glow slot empty when the queue has room.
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
			p->player = -1;
			p++;
		}
		return 1;
	}
	return 0;
}

/**
 * Finishes adding glow points for the frame.
 *
 * @behavior Counts the glow being added when the queue has room.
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
 * @behavior Appends a test point to the current glow, at most nine per glow.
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
		p->player = first;
		p->vram = offset;
		p->tagA = second;
		p->tagB = c;
		p->prevDepth = depth;
		p->weight = flag;
		CurrentAddIndex = slot + 1;
	}
}
/**
 * Draws one glow sprite.
 *
 * @behavior Queues a glow sprite; drops it when 60 are queued.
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
        g->player = u0;
        g->tagB = u1;
        g->x = x;
        g->y = y;
        g->col = col;
    }
}

/**
 * Draws a flare effect at a position.
 *
 * @behavior Queues a flare; drops it when 12 are queued.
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
		f->weight = u2;
		f->y = pos[1];
		f->player = u0;
		f->tagA = u1;
		f->z = pos[2];
	}
}

/**
 * Draws a torch beam between two points.
 *
 * @behavior Queues a torch; only US 1.1 has room for any.
 * @param u0 First tag.
 * @param u1 Second tag.
 * @param p1 Start point.
 * @param p2 End point.
 */
void zbtestDrawTorch(int u0, int u1, float *p1, float *p2)
{
	if (numtorches < MAX_TORCHES) {
		Torch *t = &torches[numtorches++];
		t->player = u0;
		t->x = p1[0];
		t->tagA = u1;
		t->y = p1[1];
		t->z = p1[2];
		t->dx = p2[0];
		t->dy = p2[1];
		t->dz = p2[2];
	}
}

/**
 * Moves the add pointer to the next test slot.
 * @behavior Steps addptr through the three test slots.
 */
void zbtestAdvanceAddPtr(void)
{
	addptr = (addptr + 1) % 3;
}

/**
 * Moves the test pointer to the next test slot.
 * @behavior Steps testptr through the three test slots.
 */
void zbtestAdvanceTestPtr(void)
{
	testptr = (testptr + 1) % 3;
}

/**
 * Moves the draw pointer to the next test slot.
 * @behavior Empties the queues of the draw slot and steps drawptr.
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
 * @behavior Stores the depth buffer into the current half of the copy buffer and swaps halves.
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
 * @behavior Reads the copied depth under each queued point of the test slot.
 */
void zbtestDoTest(void)
{
	int count = numzbvals[testptr] * 9;
	int i;
	for (i = 0; i < count; i++) {
		ZBPoint *p = &zbval[testptr][i];
		if (p->player >= 0) {
			p->z = *(unsigned short *)((char *)zbuffer + p->vram);
		}
	}
}

/**
 * Gets how visible a glow is after the depth test.
 *
 * @behavior Sums the weights of the matching points whose depth test passed.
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
		if (p->tagA == b && p->tagB == c && p->player == a) {
			int j;
			int z;
			register int prev __asm__("$2");
			register int sq __asm__("$5");
			int bias;
			int sign;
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
					visible += p->weight;
					__asm__("nop" : "+r"(visible));
				}
				p++;
				if (j >= 9 || p->player != a) goto done;
				sign = -1;
				
				z = p->z;
				prev = p->prevDepth;
				sq = z * z;
				goto accumulate;
			}
		}
	}
done:
	return visible;
}
