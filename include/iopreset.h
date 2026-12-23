#ifndef IOPRESET_H
#define IOPRESET_H

int sceSifResetIop(const char *args, int mode);
int sceSifIsAliveIop(void);
int sceSifSyncIop(void);
int sceSifRebootIop(const char *args);
int sceSifGetReg(int reg);
void sceSifStopDma(void);

#endif
