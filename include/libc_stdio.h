#ifndef LIBC_STDIO_H
#define LIBC_STDIO_H

#include "fflush_layout.h"
#include "sscanf_layout.h"

unsigned int fread(void *buf, unsigned int size, unsigned int count, FILE *fp);
int ungetc(int c, FILE *fp);
int __srefill(FILE *fp);
void __smakebuf(FILE *fp);
int __swsetup(FILE *fp);
int __svfscanf(SscanfFILE *fp, const char *fmt, char *ap);
int vsprintf(char *str, const char *fmt, char *ap);

int fflush(FILE *fp);
int fiprintf(void *fp, const char *fmt, ...);
int printf(const char *fmt, ...);
int sscanf(const char *str, const char *fmt, ...);
const char *__sccl(char *table, const char *format);

#endif
