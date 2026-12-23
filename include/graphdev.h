#ifndef GRAPHDEV_H
#define GRAPHDEV_H

void sceGsSetDefDBuff(unsigned long long *env, int format, int width, int height, int test, int depth, int clear);
int sceGsSetDefLoadImage(unsigned long long *env, short base, short stride, short format, short x, short y, short width, short height);
void sceGsResetGraph(short reset, short interlace, short mode, short frame);
void sceGsResetPath(void);
int sceGsSwapDBuff(char *buffers, int frame);
int sceGsSyncV(void);
int sceGsSyncPath(int mode);
int sceGsPutIMR(int mask);
void sceGsSetHalfOffset(void *draw, short cx, short cy, short field);
int sceGsGetIMR(void);
void sceGsPutDispEnv(const unsigned long long *env);
int sceGsPutDrawEnv(const unsigned long long *env);
void GsPutIMR(int mask);
int RemoveIntcHandler(int cause, int handler);
extern const char imageTooLarge[];
int GsGetIMR(void);
extern const char displayError[];

#if defined(OBJECT_0)
extern void SetGsCrt(int interlace, int mode, int frame);
#endif

struct gs_params {
	short interlace;
	short video;
	short frame;
	short output;
	int mode;
	int handler;
};
#ifdef OBJECT_1
typedef unsigned int quadword __attribute__((mode(TI)));
#endif
#ifdef OBJECT_2
typedef unsigned int quadword __attribute__((mode(TI)));
#endif
#ifdef OBJECT_6
typedef unsigned int quadword __attribute__((mode(TI)));
#endif

struct gs_params;
#ifdef OBJECT_0
#include "sce_gs.h"
#endif
#ifdef OBJECT_0
extern struct gs_params params __asm__("gp.6");
#endif
#ifdef OBJECT_1
extern quadword init_vif_regs[2] __asm__("init_vif_regs.3");
#endif
#if defined(OBJECT_4) || defined(OBJECT_10) || defined(OBJECT_11) || defined(OBJECT_12)
extern struct gs_params *graphdevSceGsGetGParam(void) __asm__("sceGsGetGParam");
#endif
#ifdef OBJECT_13
extern short graphdevSceGszbufaddr(short format, short width, short height) __asm__("sceGszbufaddr");
#endif
#if defined(OBJECT_15) && defined(VERSION_US_2_0)
extern const char drawTimeout[];
#endif

#endif
