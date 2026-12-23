#ifndef GRAPHDEV_H
#define GRAPHDEV_H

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

#endif
