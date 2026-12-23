#include "../../../../../include/libc_string.h"

void bcopy(const void *src, void *dst, unsigned long n)
{
	bcopyMemmove(dst, src, n);
}
