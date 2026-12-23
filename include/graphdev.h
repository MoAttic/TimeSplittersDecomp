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
#endif
