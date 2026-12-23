#ifndef GLUE_H
#define GLUE_H

struct mem_info;
struct stat;

void VSync(void);
long long VSync2(void);
int write(int fd, const void *buf, int len);
int read(int fd, void *buf, int len);
int open(const char *path, int flags, int mode);
int close(int fd);
int ioctl(int fd, int request, void *arg);
int lseek(int fd, int offset, int whence);
char *sbrk(int incr);
int isatty(int fd);
int fstat(int fd, struct stat *st);
int getpid(void);
int kill(int pid, int sig);
int stat(const char *path, struct stat *st);
int unlink(const char *path);
void putnum(unsigned int value);
void get_mem_info(struct mem_info *info);
void Exit(int status);
void print(const char *s);
void SetVSyncFlag(volatile int *flag, volatile long long *count);
char *EndOfHeap(void);

extern int errno __attribute__((section(".bss")));
extern int fstatrErrno __asm__("errno") __attribute__((section(".bss")));
extern int lseekrErrno __asm__("errno") __attribute__((section(".bss")));
extern int readrErrno __asm__("errno") __attribute__((section(".bss")));
extern int sbrkrErrno __asm__("errno") __attribute__((section(".bss")));
extern int signalrErrno __asm__("errno") __attribute__((section(".bss")));
extern int writerErrno __asm__("errno") __attribute__((section(".bss")));
extern int ttyinit __attribute__((section(".data")));
extern char *heap_ptr __asm__("heap_ptr.27") __attribute__((section(".data")));

#endif
