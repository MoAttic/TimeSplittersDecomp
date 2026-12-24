#include "../../../../../include/libc_string.h"
void *memmove(void *dst, const void *src, unsigned long n);

void bcopy(const void *src, void *dst, unsigned long n)
{
	memmove(dst, src, n);
}
