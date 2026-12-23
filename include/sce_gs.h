#ifndef SCE_GS_H
#define SCE_GS_H

/* The Graphics Synthesizer environment routines. */

typedef unsigned long long gs_word;

struct gs_params;

extern struct gs_params *sceGsGetGParam(void);
extern void sceGsSetDefDispEnv(gs_word *env, int format, int width, int height, int x, int y);
extern int sceGsSetDefDrawEnv(gs_word *env, int format, int width, int height, int test, int depth);
extern int sceGsSetDefClear(gs_word *env, int test, int x, int y, int width, int height,
			    unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned int depth);
extern int sceGszbufaddr(int format, int width, int height);

#endif
