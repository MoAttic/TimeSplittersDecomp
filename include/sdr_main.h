#ifndef SDR_MAIN_H
#define SDR_MAIN_H

int sceSdRemoteInit(void);
int sceSdTransToIOP(void *src, void *dst, int size, int wait);
int sceSdRemote(int wait, ...);

#endif
