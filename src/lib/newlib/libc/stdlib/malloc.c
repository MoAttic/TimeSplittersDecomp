#include "../../../../../include/malloc.h"

void *malloc(unsigned long n)
{
	return malloc_malloc_r(malloc_impure_ptr, n);
}

void free(void *p)
{
	malloc_free_r(malloc_impure_ptr, p);
}
