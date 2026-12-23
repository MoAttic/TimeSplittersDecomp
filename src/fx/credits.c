#include "../../include/credits_layout.h"
/* TimeSplitters (USA) v2.00, fx/credits.c. */
typedef struct { int unk0; int unk4; int unk8; int type; int id; float wait; float time; } CreditsTextEntry;
typedef struct {
    float pos[3];
    union {
        int data[9];
        struct { int red, green, blue; } rgb[3];
    } channels;
} TunnelPoint;
typedef struct { int x0, x1, xc, w, hw; int y0, y1, yc, h, hh; int sx0, sx1, sxc, sw, shw; int sy0, sy1, syc, sh, shh; float xscale, yscale; int xwide, ywide; } Window;

extern Window window;
extern float updateframesf;
void preloadAddTexName(const char *name, int flag);
void *memAlloc(int size, int align);
void *memset(void *dst, int val, int size);
void dlSetClip(int x0, int y0, int x1, int y1);
void ipMotionBlur(int val);
void dlSetBlend(int mode);
void dlFillRectangle(int x0, int y0, int x1, int y1, int alpha);
void creditsBgReset(void);
void creditsBgTick(void);
void creditsBgGfx(void);
void creditsTextGfx(void);
void creditsSetQuad(TunnelData *td, int sliceA, int sliceB, int quad);
int dlSetDitherMatrix(int mode);
int textSelect(int font);
int textWidth(const char *s);
int textHeight(const char *s);
int creditsCalcTextWave(int y);
void textPrint(int *px, int *py, const char *s, int col);
void textOutline(int x, int y, const char *s, int col, int outline);

typedef struct { unsigned char pad0[20]; int texnum; } CreditsPreloadTex;
CreditsPreloadTex *preloadGetTexName(const char *name);
unsigned int newrnd(void);
extern unsigned int ucode_loadgif[6];
extern unsigned int ucode_loadxyzw[6];
extern unsigned int ucode_loadst[6];
extern unsigned int ucode_loadrgba[6];

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/fx/credits.c.0/data.s\"");
__asm__(".include \"asm/data/fx/credits.c.0/rodata.0000_0718.s\"");
__asm__(".include \"asm/data/fx/credits.c.0/sdata.s\"");

extern CreditsTextEntry creditsText[];
extern int creditsTextIndex;
extern int creditsPageSize;
extern float creditsStartPos;
extern float creditspagetime;
extern float creditswaittime;
extern float creditstexttime;
extern TunnelData *currenttunneldata;
extern TunnelData *tunnelDataHead;
extern int currenttunnelsection;
extern const char *tunneltexturename[];
extern int tunneltexnum[];
extern TunnelPoint tunnel[];
extern float layerMultiplier[3];
extern int credits_giftags[4];
extern int credits_vif_load_mmtx[4];
extern int credits_vif_entry_loadm[4];
extern int credits_vif_load_giftags[4];
extern int credits_vif_load_xyzw[4];
extern int credits_vif_load_stnorm[4];
extern int credits_vif_load_rgba[4];
extern float randomsinewavetime;
extern float randomsinewaveintensity;
extern float creditstime;
extern float creditscampos[3];
extern int creditalpha[3];
extern float layerrot[4];
extern float creditscamrotz;
extern float creditscamup[4];
extern float creditscamdir[4];
extern float dirvec[2];
extern int creditsmatrix;
void creditsTextReset(void);
void creditsRestartTunnel(void);
void creditsTextTick(void);
#else
typedef struct { int unk0; int unk4; int unk8; int type; short id; short pad12; float wait; float time; } LocalizedCreditsTextEntry;
extern LocalizedCreditsTextEntry creditsText[];
extern const char **languages[];
extern int cur_language;
CreditsTextEntry creditsTextData[183] __asm__("creditsText") __attribute__((section(".data"))) = {
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x80808080, 0x00000080, 0x00000002, 0x000001f2, 0.0f, 0.0f},
	{0x0000003c, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x000001f3, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x000001f4, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x000001f5, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x000001f6, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x000001f7, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x000001f8, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 5.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x000001f9, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x000001fa, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x000001fb, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x000001fc, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x000001fd, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x000001fe, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x000001ff, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000200, 0.0f, 0.0f},
	{0x0000000a, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.5f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000201, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000202, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000203, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000204, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000205, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000206, 0.0f, 0.0f},
	{0x0000000a, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.5f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000207, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000208, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000209, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x0000020a, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000020b, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x0000020c, 0.0f, 0.0f},
	{0x0000000a, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.5f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000020d, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x0000020e, 0.0f, 0.0f},
	{0x00000019, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000020f, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000210, 0.0f, 0.0f},
	{0x00000028, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000211, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000212, 0.0f, 0.0f},
	{0x0000000a, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.5f},
	{0x00000004, 0x80808080, 0x00000080, 0x00000002, 0x00000213, 0.0f, 0.0f},
	{0x00000028, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000214, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000215, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000216, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000217, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000218, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000219, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000021a, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000021b, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000021c, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000021d, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000021e, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000021f, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000220, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000221, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000222, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000223, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000224, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000225, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000226, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000227, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.0f},
	{0x00000004, 0x80808080, 0x00000080, 0x00000002, 0x00000228, 0.0f, 0.0f},
	{0x00000032, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000229, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x0000022a, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000022b, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x0000022c, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000022d, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x0000022e, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 1.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000022f, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000230, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000231, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000232, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000233, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000234, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000235, 0.0f, 0.0f},
	{0x00000002, 0x80808080, 0x00000080, 0x00000003, 0x00000236, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 0.25f},
	{0x00000004, 0x80808080, 0x00000080, 0x00000002, 0x00000237, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000238, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000239, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000023a, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000023b, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000023c, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000023d, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000023e, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000023f, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000240, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000241, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000242, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000243, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 0.25f},
	{0x00000004, 0x80808080, 0x00000080, 0x00000002, 0x00000244, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000245, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000246, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000247, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x00000248, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x00000249, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000024a, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000024b, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000024c, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000024d, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000003, 0x0000024e, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000001, 0x0000024f, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 0.25f},
	{0x00000004, 0x80808080, 0x00000080, 0x00000002, 0x00000250, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000251, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000252, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000253, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000254, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000255, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000256, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000257, 0.0f, 0.0f},
	{0x00000014, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.5f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x00000259, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x0000025a, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000004, 0x40648080, 0x00000080, 0x00000002, 0x0000025b, 0.0f, 0.0f},
	{0x0000001e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.5f},
	{0x00000004, 0x80808080, 0x00000080, 0x00000002, 0x0000025c, 0.0f, 0.0f},
	{0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0.0f, 2.5f},
	{0x00000000, 0x00000000, 0x00000000, -1, 0x00000000, 0.0f, 0.0f},
};
float sinwavetimestart[6] __attribute__((section(".data"))) = { -2.0f, 0.5f, 1.0f, 1.2000000476837158f, 1.5f, 10.0f };
float sinwaveintensity[6] __attribute__((section(".data"))) = { 1000.0f, -150.0f, 15.0f, -5.0f, 0.0f, 0.0f };
float creditscamup[4] __attribute__((section(".data"))) = { 0.0f, 1.0f, 0.0f, 0.0f };
TunnelPoint tunnel[54] __attribute__((section(".data"))) = {
	{{0.0f, 0.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{4.0f, 0.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{8.0f, 4.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-6.0f, -4.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{4.0f, 2.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, -7.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-10.0f, 0.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{14.0f, 2.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{6.0f, 14.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{4.0f, 2.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-2.0f, 5.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, -2.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-15.0f, 5.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{3.0f, 13.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 0.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-24.0f, 2.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{6.0f, 24.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{14.0f, 2.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 8.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 0.0f, 2.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 0.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-5.0f, 0.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{5.0f, 2.0f, 5.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{4.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{8.0f, 4.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-6.0f, -4.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{4.0f, 2.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, -7.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-10.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{14.0f, 2.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{6.0f, 14.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{4.0f, 2.0f, 2.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-2.0f, 5.0f, 2.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, -2.0f, 2.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-15.0f, 5.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{3.0f, 13.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-24.0f, 2.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{6.0f, 24.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{14.0f, 2.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{2.0f, 0.0f, 2.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 8.0f, 2.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{0.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{-5.0f, 0.0f, 3.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
	{{5.0f, 2.0f, 4.0f}, {0x000000c0, 0x00000097, 0x000000ff, 0x000000ff, 0x000000b2, 0x000000ff, 0x000000ff, 0x000000ff, 0x000000ff}},
};
const char *tunneltexturename[3] __attribute__((section(".data"))) = {
	"host0:textures/misc/tunnel.qpm",
	"host0:textures/misc/tunnel3.qpm",
	"host0:textures/misc/tunnel2.qpm",
};
int tunneltexnum[3] __attribute__((section(".data"))) = { -1, -1, -1 };
float layerMultiplier[3] __attribute__((section(".data"))) = { 1.0f, 1.5f, 2.0f };
float layerColMultiplier[3] __attribute__((section(".data"))) = { 1.0f, 0.5f, 0.0f };
float layerSpeed[3] __attribute__((section(".data"))) = { 0.007000000216066837f, -0.0f, 0.007000000216066837f };
int creditalpha[3] __attribute__((section(".data"))) = { 79, 95, 127 };
float creditscampos[3] __attribute__((section(".data"))) = { 0.0f, 0.0f, 0.0f };
float creditscamdir[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
float layerrot[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
int credits_giftags[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
int credits_vif_load_mmtx[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
int credits_vif_entry_loadm[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
int credits_vif_load_giftags[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
int credits_vif_load_xyzw[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
int credits_vif_load_stnorm[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };
int credits_vif_load_rgba[4] __attribute__((section(".data"), aligned(16))) = { 0, 0, 0, 0 };

float dirvec[2] __attribute__((section(".sdata"))) = { 0.0f, 0.0f };
TunnelData *tunnelDataHead __attribute__((section(".sdata"))) = 0;
TunnelData *currenttunneldata __attribute__((section(".sdata"))) = 0;

__asm__(".pushsection .rodata,\"a\",@progbits\n\t.p2align 3\n\t.popsection");

extern float creditstime;
void creditsTextReset(void);
void creditsRestartTunnel(void);
void creditsTextTick(void);
#endif

/**
 * Preloads the tunnel textures used by the credits background.
 */
void creditsPreload(void)
{
	int i = 2;
	const char **p = tunneltexturename;
	do {
		preloadAddTexName(*p++, 0);
	} while (--i >= 0);
}

/**
 * Allocates and clears the tunnel slice data, resets the background and text, and zeroes the
 * credits clock.
 */
void creditsReset(void)
{
	currenttunneldata = (TunnelData *)memAlloc(sizeof(TunnelData) * 40, 1);
	memset(currenttunneldata, 0, sizeof(TunnelData) * 40);
	creditsBgReset();
	creditsTextReset();
	creditstime = 0.0f;
}

/**
 * Drops the pointer to the tunnel slice data.
 */
void creditsEnd(void)
{
	currenttunneldata = 0;
}

/**
 * Advances the credits clock by one frame and ticks the background and the text.
 *
 * @note Quirk: the EU build divides by 50 per second and the other builds by 60.
 */
void creditsTick(void)
{
#ifdef VERSION_EU
	creditstime += updateframesf * (1.0f / 50.0f);
#else
	creditstime += updateframesf * (1.0f / 60.0f);
#endif
	creditsBgTick();
	creditsTextTick();
}

/**
 * Draws the credits. Sets the clip to the window, then draws the tunnel background and the
 * scrolling text.
 *
 * @note Quirk: the 1.1 build references a renamed blur symbol while the others use a local static.
 */
void creditsGfx(void)
{
#ifdef VERSION_US_1_1
	extern int blur __asm__("blur.123");
#else
	static int blur = 88;
#endif
	dlSetClip(window.x0, window.y0, window.x1, window.y1);
	creditsBgGfx();
	creditsTextGfx();
	ipMotionBlur(blur);
	if (creditstime < 1.9f) {
#ifdef VERSION_US_1_1
		dlSetBlend(2);
#else
		dlSetBlend(1);
#endif
#ifdef VERSION_EU
		dlFillRectangle(0, 0, 640, 256, 127);
#else
		dlFillRectangle(0, 0, 640, 224, 127);
#endif
	}
}

#ifndef VERSION_US_1_1
int creditsTextIndex __attribute__((section(".sdata"))) = 0;
int creditsPageSize __attribute__((section(".sdata"))) = 0;
float creditsStartPos __attribute__((section(".sdata"))) = 0.0f;
float creditspagetime __attribute__((section(".sdata"))) = 0.0f;
float creditswaittime __attribute__((section(".sdata"))) = 0.0f;
float creditstexttime __attribute__((section(".sdata"))) = 0.0f;
float fade __attribute__((section(".sdata"))) = 0.0f;
float creditscamrotz __attribute__((section(".sdata"))) = 0.0f;
int creditsmatrix __attribute__((section(".sdata"))) = 0;
int currenttunnelsection __attribute__((section(".sdata"))) = 0;
float randomsinewavetime __attribute__((section(".sdata"))) = 0.0f;
float randomsinewaveintensity __attribute__((section(".sdata"))) = 0.0f;
float creditstime __attribute__((section(".sdata"))) = 0.0f;
#endif

/**
 * Rebuilds the linked list of tunnel slices so every slice points at the next one and the head
 * returns to the first slice.
 */
void creditsRestartTunnel(void)
{
	int i;
	int s;
	tunnelDataHead = currenttunneldata;
	for (i = 38; i >= 0; i--) {
		currenttunneldata[i].next = &currenttunneldata[i + 1];
	}
	currenttunneldata[39].next = 0;
	for (s = 0; s < 40; s++) {
		TunnelData *sec = &currenttunneldata[39 - s];
		int next = s + 1;
		int q;
		sec->section = s;
		for (q = 0; q < 12; q++) {
			creditsSetQuad(sec, s, next, q);
		}
	}
	currenttunnelsection = 0;
}
/**
 * Resets the tunnel background state and builds the first tunnel slices.
 */
void creditsBgReset(void)
{
	int i;
	int j;
	unsigned int *p;

	for (j = 0; j < 3; j++) {
		tunneltexnum[j] = preloadGetTexName(tunneltexturename[j])->texnum;
	}
	creditsRestartTunnel();

	p = (unsigned int *)credits_giftags;
	*p++ = 0x00008004;
	*p++ = 0x302e4000;
	*p++ = 0x00000412;
	*p++ = 0x00000000;

	p = (unsigned int *)credits_vif_load_mmtx;
	*p++ = 0x00000000;
	*p++ = 0x00000000;
	*p++ = 0x01000404;
	*p++ = 0x6c048004;

	p = (unsigned int *)credits_vif_entry_loadm;
	*p++ = 0x140007a8;
	*p++ = 0x00000000;
	*p++ = 0x00000000;
	*p++ = 0x11000000;

	p = (unsigned int *)credits_vif_load_giftags;
	*p++ = 0x00000000;
	*p++ = 0x00000000;
	*p++ = 0x01000404;
	*p++ = 0x6c018000 | ucode_loadgif[0];

	p = (unsigned int *)credits_vif_load_xyzw;
	*p++ = 0x00000000;
	*p++ = 0x00000000;
	*p++ = 0x01000404;
	*p++ = 0x6c048000 | ucode_loadxyzw[0];

	p = (unsigned int *)credits_vif_load_stnorm;
	*p++ = 0x00000000;
	*p++ = 0x00000000;
	*p++ = 0x01000404;
	*p++ = 0x6c048000 | ucode_loadst[0];

	p = (unsigned int *)credits_vif_load_rgba;
	*p++ = 0x00000000;
	*p++ = 0x00000000;
	*p++ = 0x01000404;
	*p++ = 0x6e048000 | ucode_loadrgba[0];

	for (i = 0; i < 54; i++) {
		for (j = 0; j < 3; j++) {
			tunnel[i].channels.data[j * 3 + 0] = 155 + (newrnd() % 100);
			tunnel[i].channels.data[j * 3 + 1] = 155 + (newrnd() % 100);
			tunnel[i].channels.data[j * 3 + 2] = 155 + (newrnd() % 100);
		}
	}

	randomsinewavetime = 0.0f;
	randomsinewaveintensity = 0.0f;
}
extern int gameframe;
float sinf(float);
float cosf(float);
double sqrt(double);
void getCreditTunnelPos(float dist, float *x, float *y);
void creditsSetST(TunnelData *td, int a, int b);

/**
 * Advances the tunnel by one frame. Recycles slices that passed the camera and generates new ones
 * ahead.
 */
void creditsBgTick(void)
{
    float dx, dy, speed, length, z;
    int i, j;

    creditscampos[2] += updateframesf * 1.2f;
    if (creditscampos[2] > 270000.0f) {
        creditscampos[2] -= 270000.0f;
        creditsRestartTunnel();
    }
    getCreditTunnelPos(creditscampos[2], creditscampos, creditscampos + 1);
    getCreditTunnelPos(creditscampos[2] + 30.0f, creditscamdir, creditscamdir + 1);
    dx = creditscamdir[0] - creditscampos[0];
    dy = creditscamdir[1] - creditscampos[1];
    dx = dirvec[0] + (dx - dirvec[0]) * 0.1f;
    dy = dirvec[1] + (dy - dirvec[1]) * 0.1f;
    dirvec[0] = dx;
    dirvec[1] = dy;
    creditscamdir[0] = creditscampos[0] + dirvec[0];
    creditscamdir[1] = creditscampos[1] + dirvec[1];
    length = dirvec[0] * dirvec[0] + dirvec[1] * dirvec[1];
    speed = sqrt(length) * 0.05f;
    creditscamdir[2] = creditscampos[2] + 30.0f;
    creditscamrotz += updateframesf;
#ifdef VERSION_EU
    randomsinewavetime += updateframesf * 0.65f / 50.0f;
#else
    randomsinewavetime += updateframesf * 0.65f / 60.0f;
#endif
    if (randomsinewavetime > 1.0f) {
        float r = newrnd() * (1.0f / 4294967296.0f) * 2.0f - 1.0f;
        randomsinewavetime = 0.0f;
        randomsinewaveintensity = r * r * r;
    }
#ifdef VERSION_EU
    layerrot[0] = sinf(gameframe * 0.01f * 1.2f) + 1.0f;
    layerrot[1] = sinf(gameframe * 0.006f * 1.2f) + 1.0f;
    z = sinf(gameframe * 0.002f * 1.2f) + 1.0f;
#else
    layerrot[0] = sinf(gameframe * 0.01f) + 1.0f;
    layerrot[1] = sinf(gameframe * 0.006f) + 1.0f;
    z = sinf(gameframe * 0.002f) + 1.0f;
#endif
    layerrot[2] = z + (cosf(randomsinewavetime * 2.0f * 3.141592653589793 - 3.141592653589793) + 1.0f) * 0.5f * randomsinewaveintensity * speed * speed;

    for (i = 0; i < 40; i++) {
        if (!currenttunneldata[i].next && currenttunneldata[i].section * 5.0f < creditscampos[2] - 5.0f) {
            int k, next;
            for (k = 0; k < 40; k++) {
                if (currenttunneldata[k].next == &currenttunneldata[i])
                    currenttunneldata[k].next = 0;
            }
            currenttunneldata[i].section = currenttunnelsection + 40;
            currenttunneldata[i].next = tunnelDataHead;
            currenttunnelsection++;
            tunnelDataHead = &currenttunneldata[i];
            next = tunnelDataHead->section + 1;
            for (j = 0; j < 12; j++)
                creditsSetQuad(tunnelDataHead, tunnelDataHead->section, next, j);
            break;
        }
    }
    for (i = 0; i < 40; i++)
        creditsSetST(&currenttunneldata[i], currenttunneldata[i].section, currenttunneldata[i].section + 1);
}

/**
 * Gets the tunnel centre line position at a distance along the tunnel.
 *
 * @param dist Distance along the tunnel.
 * @param x Receives the horizontal offset.
 * @param y Receives the vertical offset.
 */
void getCreditTunnelPos(float dist, float *x, float *y) {
    float delta[2];
    float section = dist / 50.0f;
    int index = (int)section;
    int a = index % 54;
    int b = (a + 1) % 54;
    float t = cosf((section - index) * 3.141592653589793 + 3.141592653589793) * 0.5f + 0.5f;
    delta[0] = tunnel[b].pos[0] - tunnel[a].pos[0];
    delta[1] = tunnel[b].pos[1] - tunnel[a].pos[1];
    *x = tunnel[a].pos[0] + t * delta[0];
    *y = tunnel[a].pos[1] + t * delta[1];
}

/**
 * Gets the tunnel section point for a distance along the tunnel.
 *
 * @param out Receives the section point.
 * @param dist Distance along the tunnel in whole units.
 */
void getCreditTunnelSection(TunnelPoint *out, int dist)
{
    float delta[3], colour[3];
    int i;
    int d = dist % 540;
    int a = d / 10;
    int b = (a + 1) % 54;
    float t = cosf((d / 10.0f - a) * 3.141592653589793 + 3.141592653589793) * 0.5f + 0.5f;

    delta[0] = tunnel[b].pos[0] - tunnel[a].pos[0];
    delta[1] = tunnel[b].pos[1] - tunnel[a].pos[1];
    delta[2] = tunnel[b].pos[2] - tunnel[a].pos[2];
    out->pos[0] = tunnel[a].pos[0] + t * delta[0];
    out->pos[1] = tunnel[a].pos[1] + t * delta[1];
    out->pos[2] = tunnel[a].pos[2] + t * delta[2];
    /* The original writes the interpolated depth twice. */
    out->pos[2] = tunnel[a].pos[2] + t * delta[2];
    {
        int blue = (int)&out->channels.data[2];
        int green = (int)&out->channels.data[1];
        int red = (int)&out->channels.data[0];
        i = 0;
        do {
            colour[0] = tunnel[b].channels.data[i] - tunnel[a].channels.data[i];
            colour[1] = tunnel[b].channels.data[i + 1] - tunnel[a].channels.data[i + 1];
            colour[2] = tunnel[b].channels.data[i + 2] - tunnel[a].channels.data[i + 2];
            *(int *)red = (tunnel[a].channels.data[i] + t * colour[0]) * 0.5f;
            *(int *)green = (tunnel[a].channels.data[i + 1] + t * colour[1]) * 0.5f;
            *(int *)blue = (tunnel[a].channels.data[i + 2] + t * colour[2]) * 0.5f;
            red += 3 * sizeof(int);
            green += 3 * sizeof(int);
            blue += 3 * sizeof(int);
            i += 3;
        } while (blue < (int)(out + 1) + 2 * (int)sizeof(int));
    }
}

extern float g_SinTable[];

/* The EE compiler assigns the same temporary pointers to different stack
   slots. Keep each load paired with its store in the original frame. */
#define SLOT(from, to) \
    ".ifc \\addr," #from "($sp)\n\\op \\reg," #to "($sp)\n" \
    "quadSlots \\op\n.exitm\n.endif\n"
#define QUAD_SLOTS(map) \
    __asm__(".macro quadSlots op\n" \
            ".macro \\op reg,addr\n.purgem \\op\n" map \
            "\\op \\reg,\\addr\nquadSlots \\op\n.endm\n.endm\n" \
            "quadSlots sw\nquadSlots lw")
#define END_QUAD_SLOTS __asm__(".purgem sw\n.purgem lw\n.purgem quadSlots")

QUAD_SLOTS(SLOT(172, 268) SLOT(176, 272) SLOT(180, 280) SLOT(184, 284)
           SLOT(188, 288) SLOT(192, 292) SLOT(196, 296) SLOT(200, 300)
           SLOT(204, 172) SLOT(208, 176) SLOT(212, 180) SLOT(220, 184)
           SLOT(228, 188) SLOT(232, 236) SLOT(236, 192) SLOT(240, 196)
           SLOT(244, 200) SLOT(248, 204) SLOT(252, 208) SLOT(256, 212)
           SLOT(260, 220) SLOT(264, 228) SLOT(268, 232) SLOT(272, 240)
           SLOT(276, 260) SLOT(280, 264) SLOT(284, 244) SLOT(288, 276)
           SLOT(292, 248) SLOT(296, 252) SLOT(300, 256));

/* The EE loads red before the colour index multiply and overlaps the
   remaining colour operations with the vertex address calculations.
   Save the compiler's operands until their independent load is issued.
   Reinstall the stack mapping before replaying a delayed load. */
__asm__(".macro quadHold op,name,next\n"
        ".ifc \\op,lw\n.purgem lw\n.endif\n"
        ".macro \\op args:vararg\n.purgem \\op\n"
        ".ifc \\op,lw\nquadSlots lw\n.endif\n"
        ".ifb \\name\n\\op \\args\n.else\n"
        ".macro \\name\n\\op \\args\n.purgem \\name\n.endm\n"
        ".endif\n\\next\n.endm\n.endm\n"
        ".macro mtlo base\n.purgem mtlo\nmtlo \\base\n"
        "quadHold mtlo indexBase,quadIndex\n.endm\n"
        ".macro quadIndex\n"
        "quadHold lw layer,quadDepth\nquadHold s.s depth,quadWeight\n"
        "quadHold madd offset\nquadHold addu vertex\n.endm\n"
        ".macro quadDepth\nquadHold lw texcoord,quadTexture\n.endm\n"
        ".macro quadWeight\nquadHold s.s weight\n.endm\n"
        ".macro quadTexture\nquadHold lw table,quadRed\n.endm\n"
        ".macro quadRed\nquadHold lw,,quadResume\n.endm\n"
        ".macro quadResume\nindexBase\nlayer\ndepth\ntexcoord\n"
        ".set push\n.set arch=r5900\noffset\n.set pop\nweight\ntable\nvertex\n"
        "quadHold l.s sine\nquadHold lw,,quadAlpha\n.endm\n"
        ".macro quadAlpha\nsine\nquadHold li alpha\nquadHold lw,,quadColour\n.endm\n"
        ".macro quadColour\nalpha\nquadHold or opacity\nquadHold addu,,quadPack\n.endm\n"
        ".macro quadPack\nopacity\nquadHold or rgb\nquadHold addu,,quadOutput\n.endm\n"
        ".macro quadOutput\nrgb\nquadHold lw,,quadRadius\n.endm\n"
        ".macro quadRadius\nquadHold lw green\nquadHold mul.s,,quadPosition\n.endm\n"
        ".macro quadPosition\ngreen\nquadHold addu,,quadNext\n.endm\n"
        ".macro quadNext\nquadHold addu,,quadEnd\n.endm\n"
        ".macro quadEnd\nquadHold lw red,quadTail\nquadHold addu blue\n"
        "quadHold add.s,,quadFinish\n.endm\n"
        ".macro quadTail\nquadHold lw colour\n.endm\n"
        ".macro quadFinish\nred\nblue\ncolour\n.endm\n");

/**
 * Fills the vertices of one tunnel quad between two slices.
 *
 * @param td Tunnel slice data to write.
 * @param sliceA First slice index.
 * @param sliceB Second slice index.
 * @param quad Quad index around the ring.
 */
void creditsSetQuad(TunnelData *td, int sliceA, int sliceB, int quad)
{
    TunnelPoint a, b;
    float start[3], end[3];
    float angle0 = quad / 12.0f * 360 * 3.14159274f / 180;
    float angle1 = (quad + 1.0f) / 12.0f * 360 * 3.14159274f / 180;
    int i;

    if (angle1 >= 6.283185307179586)
        angle1 -= 6.283185307179586;
    getCreditTunnelSection(&a, sliceA);
    getCreditTunnelSection(&b, sliceB);
    start[0] = a.pos[0];
    start[1] = a.pos[1];
    start[2] = sliceA * 5.0f;
    end[0] = b.pos[0];
    end[1] = b.pos[1];
    end[2] = sliceB * 5.0f;
    for (i = 0; i < 3; i++) {
        float r0 = a.pos[2] * layerMultiplier[i];
        float r1 = b.pos[2] * layerMultiplier[i];
        int u = (int)(angle0 * 325.94931f + 0.5f);
        int v = (int)(angle1 * 325.94931f + 0.5f);

        td->xyzw[i][quad][0][0] = start[0] + g_SinTable[(u + 512) & 2047] * r0;
        td->xyzw[i][quad][0][1] = start[1] + g_SinTable[u & 2047] * r0;
        td->xyzw[i][quad][0][2] = start[2];
        td->xyzw[i][quad][0][3] = 1;
        td->xyzw[i][quad][1][0] = start[0] + g_SinTable[(v + 512) & 2047] * r0;
        td->xyzw[i][quad][1][1] = start[1] + g_SinTable[v & 2047] * r0;
        td->xyzw[i][quad][1][2] = start[2];
        td->xyzw[i][quad][1][3] = 1;
        td->xyzw[i][quad][2][0] = end[0] + g_SinTable[(u + 512) & 2047] * r1;
        td->xyzw[i][quad][2][1] = end[1] + g_SinTable[u & 2047] * r1;
        td->xyzw[i][quad][2][2] = end[2];
        td->xyzw[i][quad][2][3] = 1;
        td->xyzw[i][quad][3][0] = end[0] + g_SinTable[(v + 512) & 2047] * r1;
        td->xyzw[i][quad][3][1] = end[1] + g_SinTable[v & 2047] * r1;
        td->xyzw[i][quad][3][2] = end[2];
        td->xyzw[i][quad][3][3] = 1;
        td->st[i][quad][0].q = 1;
        td->st[i][quad][0].pad = 1;
        td->st[i][quad][1].q = 1;
        td->st[i][quad][1].pad = 1;
        td->st[i][quad][2].q = 1;
        td->st[i][quad][2].pad = 1;
        td->st[i][quad][3].q = 1;
        td->st[i][quad][3].pad = 1;
        td->col[i][quad][0] = a.channels.rgb[i].red |
            (a.channels.rgb[i].green << 8) | (a.channels.rgb[i].blue << 16) | 0x7f000000;
        td->col[i][quad][1] = td->col[i][quad][0];
        td->col[i][quad][2] = b.channels.rgb[i].red |
            (b.channels.rgb[i].green << 8) | (b.channels.rgb[i].blue << 16) | 0x7f000000;
        td->col[i][quad][3] = td->col[i][quad][2];
    }
}

__asm__(".purgem quadHold\n.purgem quadIndex\n.purgem quadDepth\n"
        ".purgem quadWeight\n.purgem quadTexture\n.purgem quadRed\n"
        ".purgem quadResume\n.purgem quadAlpha\n.purgem quadColour\n"
        ".purgem quadPack\n.purgem quadOutput\n.purgem quadRadius\n"
        ".purgem quadPosition\n.purgem quadNext\n.purgem quadEnd\n"
        ".purgem quadTail\n.purgem quadFinish\n");
END_QUAD_SLOTS;
#undef SLOT
#undef QUAD_SLOTS
#undef END_QUAD_SLOTS

/**
 * Sets the texture coordinates of a tunnel slice pair.
 *
 * @param td Tunnel slice data to write.
 * @param a First slice index.
 * @param b Second slice index.
 */
void creditsSetST(TunnelData *td, int a, int b)
{
    float fade0 = 1.0f - (a * 5.0f - creditscampos[2]) / 200.0f;
    float fade1 = 1.0f - (b * 5.0f - creditscampos[2]) / 200.0f;
    int i, j;

    fade0 *= fade0;
    fade1 *= fade1;
    for (i = 0; i < 3; i++) {
        unsigned int col0 = (unsigned int)(int)(creditalpha[i] * fade0) << 24;
        unsigned int col1 = (unsigned int)(int)(creditalpha[i] * fade1) << 24;
        for (j = 0; j < 12; j++) {
            float texS0 = j / 6.0f;
            float texS1 = (j + 1) / 6.0f;
            float texT0 = (a % 6) / 6.0f;
            float texT1 = (b % 6) / 6.0f;
            if (texT1 < texT0) texT1 += 1.0f;
            td->st[i][j][0].s = texS0 + layerrot[i];
            td->st[i][j][0].t = texT0;
            td->st[i][j][1].s = texS1 + layerrot[i];
            td->st[i][j][1].t = texT0;
            td->st[i][j][2].s = texS0 + layerrot[i];
            td->st[i][j][2].t = texT1;
            td->st[i][j][3].s = texS1 + layerrot[i];
            td->st[i][j][3].t = texT1;
            td->col[i][j][0] = (td->col[i][j][0] & 0xffffff) | col0;
            td->col[i][j][1] = (td->col[i][j][1] & 0xffffff) | col0;
            td->col[i][j][2] = (td->col[i][j][2] & 0xffffff) | col1;
            td->col[i][j][3] = (td->col[i][j][3] & 0xffffff) | col1;
        }
    }
}
typedef struct { unsigned short qwc; unsigned char pad, id; void *addr; int rest[2]; } CreditTag;
typedef struct { int pad[8]; void *kick; int end; } CreditTexture;
typedef struct { int pad; CreditTexture *tex; } CreditBuffer;
extern CreditTag *gfxtag;
extern CreditBuffer *thistexbuf;
extern int *players;
extern int startucode[];
void *memdbAlloc(int);
void matrixRotZ(void *, float);
void matrixVecMul(void *, float *);
void matrixLookAt(void *, void *, void *, void *);
void sceVu0MulMatrix(void *, void *, void *);
/**
 * Keeps a block of memory referenced so the compiler does not drop or reorder it.
 *
 * @param addr Address of the block.
 * @param count Number of items.
 */
static __inline__ void creditRef(void *addr, int count)
{
    gfxtag->id = 48;
    gfxtag->addr = addr;
    gfxtag->qwc = count;
    gfxtag++;
}

/**
 * Draws the tunnel background by walking the live slices and emitting their quads.
 */
void creditsBgGfx(void)
{
    float combined[16], rot[16], up[3];
    TunnelData *td = tunnelDataHead;
    int i, j;
    void *view;
    dlSetDitherMatrix(1);
    view = (void *)players[440];
    up[0] = creditscamup[0];
    up[1] = creditscamup[1];
    up[2] = creditscamup[2];
    creditsmatrix = (int)memdbAlloc(64);
    matrixRotZ(rot, creditscamrotz * 3.14159274f / 180.0f);
    matrixVecMul(rot, up);
    matrixLookAt((void *)creditsmatrix, creditscampos, creditscamdir, up);
    sceVu0MulMatrix(combined, view, (void *)creditsmatrix);
    dlSetDitherMatrix(1);
    while (td) {
        for (i = 2; i >= 0; i--) {
#ifdef VERSION_US_1_1
            if ((unsigned)i < 2) dlSetBlend(2);
            else dlSetBlend(1);
#else
            if ((unsigned)i < 2) dlSetBlend(1);
            else dlSetBlend(0);
#endif
            for (j = 0; j < 12; j++) {
                creditRef(credits_vif_load_mmtx, 1);
                creditRef((void *)creditsmatrix, 4);
                creditRef(credits_vif_entry_loadm, 1);
                if (j < 2) {
                    int tex = tunneltexnum[i];
                    if (tex < 0) tex = 0;
                    creditRef(thistexbuf->tex[tex].kick, 8);
                }
                creditRef(credits_vif_load_giftags, 1);
                creditRef(credits_giftags, 1);
                creditRef(credits_vif_load_xyzw, 1);
                creditRef(td->xyzw[i][j], 4);
                creditRef(credits_vif_load_stnorm, 1);
                creditRef(td->st[i][j], 4);
                creditRef(credits_vif_load_rgba, 1);
                creditRef(td->col[i][j], 1);
                creditRef(startucode + 4, 1);
            }
        }
        td = td->next;
    }
}
/**
 * Resets the credits text scroll state.
 */
void creditsTextReset(void)
{
	creditscampos[0] = 0.0f;
	creditspagetime = 0.0f;
	creditsTextIndex = 0;
	creditscampos[1] = 0.0f;
	creditscampos[2] = -10.0f;
	creditscamrotz = 0.0f;
}
/**
 * Advances the credits text scroll by one frame.
 */
void creditsTextTick(void) {
    int i;
    i = creditsTextIndex;
    while (creditsText[i].type != 4) i++;
#ifdef VERSION_EU
    creditspagetime += updateframesf / 50.0f;
#else
    creditspagetime += updateframesf / 60.0f;
#endif
    if (creditspagetime > creditsText[i].wait + creditsText[i].time + 4.0f + 4.0f) {
        creditsTextIndex = i + 1;
        creditspagetime = 0.0f;
        if (creditsText[creditsTextIndex].type == -1)
            creditsTextIndex = 0;
    }
    creditsPageSize = 0;
    for (i = creditsTextIndex; creditsText[i].type != 4; i++)
        if (creditsText[i].type == 0)
            creditsPageSize += creditsText[i].unk0;
    creditswaittime = creditsText[i].wait;
    creditstexttime = creditsText[i].time;
    creditsStartPos = window.h / 2 - creditsPageSize / 2;
}

/**
 * Calculates the horizontal wave offset for a text line at a screen height.
 *
 * @param y Screen height of the line.
 * @return The offset to apply to the line.
 */
int creditsCalcTextWave(int y)
{
    float wait = creditswaittime;
    float frac = (float)y / window.h;
    register float start __asm__("$f5") = wait + 4.0f;
    float end = start + creditstexttime;
    float time = creditspagetime;
    register float sample __asm__("$f7") = time;
    register float t __asm__("$f4");
    register int i __asm__("$5");
    int result;
    register int next __asm__("$2");

    if (time < wait || time >= end + 4.0f || (time >= start && time < end))
        return 0;

    if (sample < start) {
        register float local __asm__("$f0") = time - wait;
        register float delay __asm__("$f1") = frac * 2.0f;
        t = local - delay;
        if (t >= 0.0f) {
            register int times __asm__("$6");
            register int levels __asm__("$17");

            /* Keep the high halves across the interval search and the sine call. */
            i = 0;
            __asm__("lui %0,%%hi(sinwavetimestart)" : "=r"(times), "+r"(i));
            __asm__("lui %0,%%hi(sinwaveintensity)" : "=r"(levels), "+r"(i) : "r"(times));
            for (next = i + 1; ; next = i + 1) {
                float phase;
                register float zero __asm__("$f2");
                register int index __asm__("$16") = i * sizeof(float);
                register float *base __asm__("$3");
                register float numerator __asm__("$f3");
                register float *cur __asm__("$4");
                register float denom __asm__("$f0");

                i = next;
                __asm__("addiu %0,%1,%%lo(sinwavetimestart)" : "=r"(base) : "r"(times), "r"(i));
                __asm__("" : : "f"(t));
                __asm__("addu %0,%1,%2" : "=r"(cur) : "r"(index), "r"(base));
                numerator = t - *cur;
                denom = base[i] - *cur;
                __asm__("mtc1 $0,%0" : "=f"(zero) : "f"(denom), "f"(numerator));
                phase = numerator / denom;
                __asm__("" : "+r"(i) : "f"(phase));
                if (phase >= zero) {
                    register float one __asm__("$f0");
                    __asm__("li.s %0,1.0" : "=f"(one) : "f"(phase));
                    if (phase < one) {
                        float wave = sinf(phase * 3.141592653589793);
                        register float *value __asm__("$2");
                        __asm__("addiu %0,%1,%%lo(sinwaveintensity)" : "=r"(value) : "r"(levels), "f"(wave));
                        __asm__("addu %0,%1,%0" : "+r"(value) : "r"(index));
                        result = wave * *value;
                        break;
                    }
                }
            }
            return result;
        }
        return 700;
    }

    {
        float exitTime = time - end - frac * 2.0f;
        if (exitTime >= 0.0f && exitTime < 1.0f)
            return sinf(exitTime * 3.141592653589793 * 0.5) * -1200.0f;
        if (exitTime >= 1.0f)
            return -700;
        return 0;
    }
}

#ifdef VERSION_US_1_1
__asm__(".pushsection .rodata,\"a\",@progbits\n\t.space 8\n\t.popsection");
#elif defined(VERSION_EU)
__asm__(".pushsection .rodata,\"a\",@progbits\n\t.asciz \"cyberbrain\"\n\t.space 5\n\t.popsection");
#endif

/**
 * Draws the credits text lines with the wave offset and fade applied.
 */
void creditsTextGfx(void)
{
	int x;
	int y;
	int i;
#ifndef VERSION_US_1_1
	const char **language;
#endif
	dlSetDitherMatrix(0);
	if (creditspagetime < creditswaittime) {
		return;
	}
	y = (int)creditsStartPos;
	i = creditsTextIndex;
	while (creditsText[i].type != 4) {
		if (creditsText[i].type == 0) {
			y += creditsText[i].unk0;
		} else {
			int tx;
			const char *str;
			textSelect(creditsText[i].unk0);
#ifdef VERSION_US_1_1
			str = (const char *)creditsText[i].id;
#else
			language = languages[cur_language];
			str = language[creditsText[i].id];
#endif
			switch (creditsText[i].type) {
			case 1:
				tx = 64;
				break;
			case 3:
				tx = 580 - textWidth(str);
				break;
			case 2:
				tx = 320 - textWidth(str) / 2;
				break;
			}
			x = tx + creditsCalcTextWave(y + textHeight(str) / 2);
			if (!creditsText[i].unk8) {
				textPrint(&x, &y, str, creditsText[i].unk4);
			} else {
				textOutline(x, y, str, creditsText[i].unk4, creditsText[i].unk8);
			}
		}
		i++;
	}
}
