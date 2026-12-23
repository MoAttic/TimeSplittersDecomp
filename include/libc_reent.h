#ifndef LIBC_REENT_H
#define LIBC_REENT_H

struct _reent;

int *__errno(void);
int _close_r(struct _reent *ptr, int fd);
int _fstat_r(struct _reent *ptr, int fd, void *pstat);
int _lseek_r(struct _reent *ptr, int fd, int pos, int whence);
int _read_r(struct _reent *ptr, int fd, void *buf, int cnt);
char *_sbrk_r(struct _reent *ptr, int incr);
int _kill_r(struct _reent *ptr, int pid, int sig);
int _getpid_r(struct _reent *ptr);
int _write_r(struct _reent *ptr, int fd, void *buf, int cnt);

extern int *_impure_ptr __attribute__((section(".data")));

#endif
