#ifndef SDR_CB_H
#define SDR_CB_H

int sceSdRemoteCallbackInit(int priority);
void _sdrCBThread(void);
void *_sdrCB(int function, void *data, int size);
extern char _gp[];
extern const char sdThreadError[];
extern int gEECBData[];

extern void (*_sce_sdr_gDMA0CB)(void) __attribute__((section(".data")));
extern void (*_sce_sdr_gDMA1CB)(void) __attribute__((section(".data")));
extern void (*_sce_sdr_gIRQCB)(void) __attribute__((section(".data")));
extern void (*_sce_sdr_transIntr0Hdr)(int, void *) __attribute__((section(".data")));
extern void (*_sce_sdr_transIntr1Hdr)(int, void *) __attribute__((section(".data")));
extern void (*_sce_sdr_spu2IntrHdr)(int, void *) __attribute__((section(".data")));
extern void *_sce_sdr_transIntr0Arg __attribute__((section(".data")));
extern void *_sce_sdr_transIntr1Arg __attribute__((section(".data")));
extern void *_sce_sdr_spu2IntrArg __attribute__((section(".data")));
extern char stack[] __asm__("stack.3");

#endif
