#ifndef FILESTUB_H
#define FILESTUB_H

struct iob;

struct iob *new_iob(void);
struct iob *get_iob(int fd);
int sceFsInit(void);
int sceFsReset(void);
int sceOpen(const char *path, int flags);
int sceClose(int fd);
int sceLseek(int fd, int offset, int origin);
void fs_read_intr(void *arg);
int sceRead(int fd, void *data, int size);
int sceWrite(int fd, void *data, int size);
int sceIoctl(int fd, int command, int *result);

#endif
