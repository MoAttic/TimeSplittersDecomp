#ifndef LIBC_STDIO_H
#define LIBC_STDIO_H

#include "fflush_layout.h"

int fflush(FILE *fp);
int fiprintf(void *fp, const char *fmt, ...);
int printf(const char *fmt, ...);
int sscanf(const char *str, const char *fmt, ...);
const char *__sccl(char *table, const char *format);

#endif
