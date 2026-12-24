#ifndef STDIO_H
#define STDIO_H

int __sread(void *cookie, char *buf, int n);
int __swrite(void *cookie, const char *buf, int n);
long __sseek(void *cookie, long offset, int whence);
int __sclose(void *cookie);

struct _reent;

#endif
