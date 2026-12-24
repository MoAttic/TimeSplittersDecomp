#include "../../../../../include/malloc.h"

void *malloc(unsigned long n)
{
	return malloc_malloc_r(_impure_ptr, n);
}

void free(void *p)
{
	malloc_free_r(_impure_ptr, p);
}
