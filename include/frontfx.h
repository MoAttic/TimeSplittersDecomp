#ifndef FRONTFX_H
#define FRONTFX_H

void frontfxPreload(void);
void frontfxReset(void);
int frontfxFinished(int layer);
void frontfxTick(int state);
void frontfxGfx(int state);
void frontfxLogoGfx(int state);
void frontfxRenderLayer(int layer, float sx, float sy, float a, float b, float g, float r);
#ifdef VERSION_US_2_0
void frontfxPageIn(void);
void frontfxPageOut(void);
void frontfxBgTick(void);
#endif
#ifndef VERSION_US_2_0
#ifdef VERSION_US_1_1
void frontfxPageIn(void);
void frontfxPageOut(void);
#endif
#endif
#ifndef VERSION_US_2_0
#ifndef VERSION_US_1_1
void frontfxPageIn(void);
void frontfxPageOut(void);
#endif
#endif
#ifndef VERSION_US_2_0
void frontfxBgTick(void);
#endif
void frontfxWaveyTexture(int tex, unsigned int colour, int repeatX, int repeatY, float xx, float xy, float yx, float yy, float tx, float ty, float ux, float uy, float ampX, float ampY, float scrollX, float scrollY);
void frontfxBgGfx(void);
void frontfxGoodiesReset(void);
void frontfxGoodiesTick(void);
void frontfxGoodiesGfx(void);

extern int bgtexnum;
extern int bgtexnum2;
extern float flareintensity[6];
extern float flarescalarx;
extern float flarescalary;
extern const char frontGlowAltTexture[];
extern const char frontGlowTexture[];
extern const char frontLogoAltTexture[];
extern const char frontLogoTexture[];
extern float frontbgtime;
extern float frontbgtranslatex1;
extern float frontbgtranslatex2;
extern float frontbgtranslatex3;
extern float frontbgtranslatey1;
extern float frontbgtranslatey2;
extern float frontbgtranslatey3;
extern unsigned char frontfxalpha[512];
extern float frontfxgoodiestime;
extern int frontfxlpos;
extern float frontfxtime;
extern int frontstate;
extern float fronttime;
extern float globalscalex;
extern float globalscaley;
extern const char *logolayersname[3];
extern int logolayerstexnum[4];
extern int logoposx;
extern int logoposy;
extern int logotop1num;
extern int logotop2num;

#if defined(VERSION_US_1_1)
extern const char *frontFlareTextureNames[5] __asm__("flareTexturenames__00347870");
#endif
#if !(defined(VERSION_US_1_1)) && (defined(VERSION_EU))
extern const char *frontFlareTextureNames[5] __asm__("flareTexturenames__00352e10");
#endif
#if !(defined(VERSION_US_1_1)) && !((defined(VERSION_EU)))
extern const char *frontFlareTextureNames[5] __asm__("flareTexturenames__00352a78");
#endif
#if defined(VERSION_US_1_1)
extern int frontFlareNumbers[] __asm__("flareTextureNum__01fb58c8");
#endif
#if !(defined(VERSION_US_1_1)) && (defined(VERSION_EU))
extern int frontFlareNumbers[] __asm__("flareTextureNum__01fb9c38");
#endif
#if !(defined(VERSION_US_1_1)) && !((defined(VERSION_EU)))
extern int frontFlareNumbers[] __asm__("flareTextureNum__01fbd1b8");
#endif
extern float g_SinTable[];
#if !(defined(VERSION_US_2_0)) && defined(VERSION_US_1_1)
extern void frontfxPageInCall(void) __asm__("frontfxPageIn");
#endif
#endif
