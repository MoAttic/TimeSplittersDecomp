#ifndef SDR_MAIN_H
#define SDR_MAIN_H

int sceSdRemoteInit(void);
int sceSdTransToIOP(void *src, void *dst, int size, int wait);
int sceSdRemote(int wait, ...);
extern char gCd[40];
extern const char sdBindError[];
int sceSifDmaStat(int id);
extern int sbuff[16];

typedef void (*sdrMainCallback)(void *);
struct sd_transfer {
	void *source;
	void *destination;
	int size;
	int attr;
};

struct sd_transfer;
extern sdrMainCallback gEnd_func __attribute__((section(".data")));
extern struct sd_transfer transData __asm__("transData.6");
extern int sdrMainSceSifSetDma(struct sd_transfer *transfer, int count) __asm__("sceSifSetDma");
extern void (*sdrMain_sce_sdr_gDMA0CB)(void) __asm__("_sce_sdr_gDMA0CB") __attribute__((section(".data")));
extern void (*sdrMain_sce_sdr_gDMA1CB)(void) __asm__("_sce_sdr_gDMA1CB") __attribute__((section(".data")));
extern void (*sdrMain_sce_sdr_gIRQCB)(void) __asm__("_sce_sdr_gIRQCB") __attribute__((section(".data")));
extern void (*sdrMain_sce_sdr_transIntr0Hdr)(int, void *) __asm__("_sce_sdr_transIntr0Hdr") __attribute__((section(".data")));
extern void (*sdrMain_sce_sdr_transIntr1Hdr)(int, void *) __asm__("_sce_sdr_transIntr1Hdr") __attribute__((section(".data")));
extern void (*sdrMain_sce_sdr_spu2IntrHdr)(int, void *) __asm__("_sce_sdr_spu2IntrHdr") __attribute__((section(".data")));
extern void *sdrMain_sce_sdr_transIntr0Arg __asm__("_sce_sdr_transIntr0Arg") __attribute__((section(".data")));
extern void *sdrMain_sce_sdr_transIntr1Arg __asm__("_sce_sdr_transIntr1Arg") __attribute__((section(".data")));
extern void *sdrMain_sce_sdr_spu2IntrArg __asm__("_sce_sdr_spu2IntrArg") __attribute__((section(".data")));

#endif
