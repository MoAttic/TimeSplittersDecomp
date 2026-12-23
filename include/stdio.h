#ifndef STDIO_H
#define STDIO_H

int __sread(void *cookie, char *buf, int n);
int __swrite(void *cookie, const char *buf, int n);
long __sseek(void *cookie, long offset, int whence);
int __sclose(void *cookie);

struct _reent;
extern long stdio_read_r(struct _reent *r, int fd, void *buf, unsigned long n) __asm__("_read_r");
extern long stdio_write_r(struct _reent *r, int fd, const void *buf, unsigned long n) __asm__("_write_r");
extern long stdio_lseek_r(struct _reent *r, int fd, long off, int whence) __asm__("_lseek_r");
extern int stdio_close_r(struct _reent *r, int fd) __asm__("_close_r");

#endif
