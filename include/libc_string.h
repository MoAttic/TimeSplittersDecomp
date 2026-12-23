#ifndef LIBC_STRING_H
#define LIBC_STRING_H

void bcopy(const void *src, void *dst, unsigned long n);
int strcasecmp(const char *a, const char *b);
extern const unsigned char _ctype_[];

extern void *bcopyMemmove(void *dst, const void *src, unsigned long n) __asm__("memmove");

#endif
