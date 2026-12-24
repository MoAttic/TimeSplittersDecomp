#ifndef LIBC_STRING_H
#define LIBC_STRING_H

void bcopy(const void *src, void *dst, unsigned long n);
int strcasecmp(const char *a, const char *b);
extern const unsigned char _ctype_[];


#endif
