#ifndef SDR_CB_H
#define SDR_CB_H

int sceSdRemoteCallbackInit(int priority);
void _sdrCBThread(void);
void *_sdrCB(int function, void *data, int size);

#endif
