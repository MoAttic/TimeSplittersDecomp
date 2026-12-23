#ifndef SDR_MAIN_H
#define SDR_MAIN_H

int sceSdRemoteInit(void);
int sceSdTransToIOP(void *src, void *dst, int size, int wait);
int sceSdRemote(int wait, ...);
extern char gCd[40];
extern const char sdBindError[];
int sceSifDmaStat(int id);
extern int sbuff[16];

#endif
