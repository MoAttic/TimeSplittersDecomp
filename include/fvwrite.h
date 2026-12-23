#ifndef FVWRITE_H
#define FVWRITE_H

#include "fvwrite_layout.h"

struct uio;

int __sfvwrite(FvwriteFILE *fp, struct uio *uio);

extern void *memmove(void *dst, const void *src, unsigned int size);
extern void *memchr(const void *src, int c, unsigned int size);
#endif
