#ifndef IOPRESET_H
#define IOPRESET_H

int sceSifResetIop(const char *args, int mode);
int sceSifIsAliveIop(void);
int sceSifSyncIop(void);
int sceSifRebootIop(const char *args);
int sceSifGetReg(unsigned int reg);
void sceSifStopDma(void);

struct dma_transfer;
extern int sceSifSetReg(int reg, int value);
extern int sceSifSetDma(struct dma_transfer *transfer, int count);

#endif
