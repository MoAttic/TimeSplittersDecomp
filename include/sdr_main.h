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
/**
 * SIF DMA descriptor for copying sound data from the EE to IOP memory.
 * @behavior The single static transData is filled by sceSdTransToIOP and handed to sceSifSetDma for each transfer.
 * @hazard source is only borrowed; with wait other than 1 it MUST stay valid until the DMA finishes.
 */
struct sd_transfer {
	/** EE address of the data. */
	void *source;
	/** IOP address to copy to. */
	void *destination;
	/** Byte count. */
	int size;
	/** DMA attribute bits; always 0. */
	int attr;
};

struct sd_transfer;
extern sdrMainCallback gEnd_func __attribute__((section(".data")));
extern struct sd_transfer transData;
extern void (*_sce_sdr_gDMA0CB)(void) __attribute__((section(".data")));
extern void (*_sce_sdr_gDMA1CB)(void) __attribute__((section(".data")));
extern void (*_sce_sdr_gIRQCB)(void) __attribute__((section(".data")));
extern void (*_sce_sdr_transIntr0Hdr)(int, void *) __attribute__((section(".data")));
extern void (*_sce_sdr_transIntr1Hdr)(int, void *) __attribute__((section(".data")));
extern void (*_sce_sdr_spu2IntrHdr)(int, void *) __attribute__((section(".data")));
extern void *_sce_sdr_transIntr0Arg __attribute__((section(".data")));
extern void *_sce_sdr_transIntr1Arg __attribute__((section(".data")));
extern void *_sce_sdr_spu2IntrArg __attribute__((section(".data")));

#endif
