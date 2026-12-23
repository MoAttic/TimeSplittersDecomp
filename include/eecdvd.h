#ifndef EECDVD_H
#define EECDVD_H

struct cd_file;
struct read_mode;

void cd_callback(void *arg);
void _Cdvd_cbLoop(void);
int sceCdInitEeCB(int priority, void *stack, int size);
void cd_read_intr(void *arg);
void cmd_sem_init(void);
void cdvd_exit(void);
unsigned char *sceCdIntToPos(int sector, unsigned char *pos);
int sceCdPosToInt(const unsigned char *pos);
int PowerOffCB(void);
int sceCdSearchFile(struct cd_file *out, const char *name);
int ncmd_prechk(int command);
int sceCdNcmdDiskReady(void);
unsigned int sceCdGetReadPos(void);
int sceCdReadChain(unsigned int *blocks, struct read_mode *source);
int sceCdRead(unsigned int sector, unsigned int count, void *destination, struct read_mode *mode);
int sceCdReadIOPm(unsigned int sector, unsigned int count, void *buffer, struct read_mode *mode);
int sceCdGetToc(void *output);
int sceCdSeek(unsigned int sector);
int sceCdStandby(void);
int sceCdStop(void);
int sceCdPause(void);
int sceCdSync(int mode);
int sceCdSyncS(int mode);
int scmd_prechk(int command);
int sceCdInit(int requested);
int sceCdDiskReady(int requested);
int sceCdBreak(void);
int sceCdGetDiskType(void);
int sceCdStatus(void);
int sceCdGetError(void);
int _sceCdRI(void *data, int *status);
int _sceCdRM(void *data, int *status);
int sceCdMmode(int mode);
int sceCdReadClock(void *clock);
int sceCdTrayReq(int mode, unsigned int *count);
int sceCdStInit(unsigned int size, unsigned int banks, void *buf);
int sceCdStStart(unsigned int sector, struct read_mode *mode);
int sceCdStSeek(unsigned int sector);
int sceCdStStop(void);
unsigned int sceCdStRead(unsigned int wanted, unsigned char *buffer, int mode, unsigned int *error);
int sceCdStPause(void);
int sceCdStResume(void);
int sceCdStStat(void);
int sceCdStream(unsigned int start, unsigned int size, void *buf, int cmd, struct read_mode *mode);

#endif
