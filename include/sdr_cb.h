#ifndef SDR_CB_H
#define SDR_CB_H

int sceSdRemoteCallbackInit(int priority);
void _sdrCBThread(void);
void *_sdrCB(int function, void *data, int size);
extern char _gp[];
extern const char sdThreadError[];
extern int gEECBData[];

#endif
