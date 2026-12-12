/* TimeSplitters (USA) v2.00, front/frontfx.c. */

extern int logoposx;
extern int logoposy;
extern int logotop1num;
extern int logotop2num;
extern int logolayerstexnum[4];
typedef struct {
	unsigned short w;
	unsigned short h;
	unsigned char pad[36];
} FrontTexInfo;
typedef struct {
	int pad;
	FrontTexInfo *texinfos;
} FrontTexBuf;
extern FrontTexBuf *thistexbuf;
extern void dlSelectTextureKick(int tex);
extern void dlTextureRectangle(int x1, int y1, int x2, int y2, int u1, int v1, int u2, int v2, unsigned int col);

extern float frontbgtime;
extern float frontbgtranslatey1;
extern float frontbgtranslatey2;
extern float frontbgtranslatex1;
extern float frontbgtranslatex3;
extern unsigned char frontfxalpha[512];
extern float frontfxgoodiestime;
extern int frontfxlpos;
extern float fronttime;
extern const char *logolayersname[3];
#ifdef VERSION_US_1_1
extern const char *frontFlareTextureNames[5] __asm__("flareTexturenames__00347870");
#elif defined(VERSION_EU)
extern const char *frontFlareTextureNames[5] __asm__("flareTexturenames__00352e10");
#else
extern const char *frontFlareTextureNames[5] __asm__("flareTexturenames__00352a78");
#endif
extern const char frontLogoTexture[];
extern const char frontLogoAltTexture[];
extern const char frontGlowTexture[];
extern const char frontGlowAltTexture[];
void preloadAddTexName(const char *name, int flags);

__asm__(".include \"asm/data/front/frontfx.c.0/data.s\"");
__asm__(".include \"asm/data/front/frontfx.c.0/sdata.s\"");
__asm__(".include \"asm/data/front/frontfx.c.0/bss.s\"");

__asm__(".pushsection .rodata,\"a\",@progbits\n"
	".set frontLogoTexture, . + 0x110\n.set frontLogoAltTexture, . + 0x138\n"
	".set frontGlowTexture, . + 0x160\n.set frontGlowAltTexture, . + 0x180\n.popsection");

void frontfxPreload(void)
{
	const char **flare;
	{
		int logoCount;
		const char **logo = logolayersname;
		__asm__("" : "+r"(logo));
		logoCount = 2;
		do {
			preloadAddTexName(*logo++, 0);
		} while (--logoCount >= 0);
	}
	{
		register int flareCount __asm__("$17") = 4;
		__asm__("" : "+r"(flareCount));
		preloadAddTexName(frontLogoTexture, 0);
		preloadAddTexName(frontLogoAltTexture, 0);
		flare = frontFlareTextureNames;
		do {
			preloadAddTexName(*flare++, 0);
		} while (--flareCount >= 0);
	}
	preloadAddTexName(frontGlowTexture, 0);
	preloadAddTexName(frontGlowAltTexture, 0);
}
__asm__(".include \"asm/fn/frontfxReset.s\"");
int frontfxFinished(int layer)
{
	switch (layer) {
	case 0:
	case 4:
		return 1;
	case 1:
		if (fronttime < 2.3f) {
			__asm__ volatile("");
			return 0;
		}
		break;
	}
	return 1;
}
#ifdef VERSION_US_2_0
__asm__(".include \"asm/data/front/frontfx.c.0/rodata.0000_0200.s\"");
#else
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/frontfx.c.0/rodata.s\"");
__asm__(".include \"asm/data/front/frontfx.c.0/lit4.0004_0060.s\"");
#else
__asm__(".include \"asm/data/front/frontfx.c.0/rodata.0000_0200.s\"");
__asm__(".include \"asm/data/front/frontfx.c.0/lit4.0004_005c.s\"");
#endif
#endif
__asm__(".include \"asm/fn/frontfxTick.s\"");
__asm__(".include \"asm/fn/frontfxGfx.s\"");
__asm__(".include \"asm/fn/frontfxLogoGfx.s\"");
void frontfxRenderLayer(int layer, float sx, float sy, float a, float b, float g, float r)
{
	int cy = logoposy;
	unsigned int c1 = ((unsigned int)(a * 127.0f) << 24) | ((unsigned int)(r * 127.0f) & 0xff);
	unsigned int c2 = (((unsigned int)(g * 127.0f) & 0xff) << 8) | (((unsigned int)(b * 127.0f) & 0xff) << 16);
	unsigned int col = c1 | c2;

	if (layer == -1) {
		int y1 = (int)((float)cy - sy * 56.0f);
		int y2 = (int)((float)cy + sy * 56.0f);
		dlSelectTextureKick(logotop1num);
		dlTextureRectangle((int)((float)logoposx - sx * 256.0f), y1, logoposx, y2, 0, 0,
			(thistexbuf->texinfos[logotop1num].w - 1) << 4,
			(thistexbuf->texinfos[logotop1num].h - 1) << 4, col);
		dlSelectTextureKick(logotop2num);
		dlTextureRectangle(logoposx, y1, (int)((float)logoposx + sx * 256.0f), y2, 0, 0,
			(thistexbuf->texinfos[logotop2num].w - 1) << 4,
			(thistexbuf->texinfos[logotop2num].h - 1) << 4, col);
	} else {
		float dx = sx * 320.0f;
		float dy = sy * 56.0f;
		int x1 = (int)((float)logoposx - dx);
		int y1 = (int)((float)cy - dy);
		int x2 = (int)((float)logoposx + dx);
		int y2 = (int)((float)cy + dy);
		dlSelectTextureKick(logolayerstexnum[layer]);
		dlTextureRectangle(x1, y1, x2, y2, 0, 0,
			(thistexbuf->texinfos[logolayerstexnum[layer]].w - 1) << 4,
			(thistexbuf->texinfos[logolayerstexnum[layer]].h - 1) << 4, col);
	}
}
#ifdef VERSION_US_2_0
__asm__(".include \"asm/data/front/frontfx.c.0/lit4.0004_005c.s\"");

void frontfxPageIn(void)
{
}

void frontfxPageOut(void)
{
}

void frontfxBgTick(void)
{
	frontbgtranslatey1 += 0.00080000004f;
	frontbgtime += (1.0f / 60.0f);
	if (frontbgtranslatey1 >= 1.0f) {
		frontbgtranslatey1 -= 1.0f;
	}
	frontbgtranslatey2 += 0.00035000002f;
	if (frontbgtranslatey2 >= 1.0f) {
		frontbgtranslatey2 -= 1.0f;
	}
	frontbgtranslatex1 = 0.2f;
	frontbgtranslatex3 -= (double)(1.0f / 30.0f);
	if (frontbgtranslatex3 <= -1.0f) {
		frontbgtranslatex3 = -1.0f;
	}
}
#else
#ifdef VERSION_US_1_1
void frontfxPageIn(void)
{
	frontbgtranslatex3 = -0.5f;
}

void frontfxPageOut(void)
{
	frontbgtranslatex3 = -0.5f;
}
#else
void frontfxPageIn(void)
{
}

void frontfxPageOut(void)
{
}
#endif
#ifdef VERSION_US_1_1
extern float frontbgtranslatey3;
extern void frontfxPageInCall(void) __asm__("frontfxPageIn");
int joyNewBut(int port);
#endif

void frontfxBgTick(void)
{
#ifdef VERSION_US_1_1
	if (joyNewBut(0) & 8) {
		frontfxPageInCall();
	}
	frontbgtranslatey1 += 0.0008f;
	frontbgtime += 1.0f / 60.0f;
#else
	frontbgtranslatey1 += 0.00096f;
	frontbgtime += 1.0f / 50.0f;
#endif
	if (frontbgtranslatey1 >= 1.0f) {
		frontbgtranslatey1 -= 1.0f;
	}
#ifdef VERSION_US_1_1
	frontbgtranslatey2 += 0.00035f;
#else
	frontbgtranslatey2 += 0.00042f;
#endif
	if (frontbgtranslatey2 >= 1.0f) {
		frontbgtranslatey2 -= 1.0f;
	}
#ifdef VERSION_US_1_1
	{
		register float step __asm__("$f3") = 0.04f;
		register float y __asm__("$f1") = frontbgtranslatey3;
		register float x __asm__("$f0") = frontbgtranslatex3;
		y += step;
		x += step;
		frontbgtranslatex1 = 0.2f;
		frontbgtranslatey3 = y;
		frontbgtranslatex3 = x;
		if (y >= 1.0f) {
			register float wrapped __asm__("$f0") = y - 1.0f;
			__asm__("" : : "f"(wrapped));
			frontbgtranslatey3 = wrapped;
		}
	}
#else
	frontbgtranslatex1 = 0.2f;
	frontbgtranslatex3 -= (double)(1.0f / 25.0f);
	if (frontbgtranslatex3 <= -1.0f) {
		frontbgtranslatex3 = -1.0f;
	}
#endif
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/frontfx.c.0/lit4.0074_0098.s\"");
#else
__asm__(".include \"asm/data/front/frontfx.c.0/lit4.006c_0090.s\"");
#endif
#endif

__asm__(".include \"asm/fn/frontfxWaveyTexture.s\"");
__asm__(".include \"asm/fn/frontfxBgGfx.s\"");
void frontfxGoodiesReset(void)
{
	int i;
	for (i = 0; i < 512; i++) {
		frontfxalpha[i] = 0;
	}
	frontfxgoodiestime = 0.0f;
	frontfxlpos = -64;
}
__asm__(".include \"asm/fn/frontfxGoodiesTick.s\"");
__asm__(".include \"asm/fn/frontfxGoodiesGfx.s\"");
#ifdef VERSION_US_2_0
__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.p2align 4\n"
	"\t.globl guiButtonTextureFormat\nguiButtonTextureFormat:\n"
	"\t.asciz \"host0:textures/misc/mm_button0%d.qpm\"\n"
	"\t.p2align 3\n"
	"\t.globl guiCursorTextureFormat\nguiCursorTextureFormat:\n"
	"\t.asciz \"host0:textures/misc/mm_cursor%d.qpm\"\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
);
__asm__(".include \"asm/data/front/frontfx.c.0/lit4.006c_0090.s\"");
#endif
__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
