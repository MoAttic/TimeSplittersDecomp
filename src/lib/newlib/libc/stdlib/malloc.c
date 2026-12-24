#include "../../../../../include/malloc.h"
void _free_r(int *reent, void *p);
void *_malloc_r(int *reent, unsigned long n);

void *malloc(unsigned long n)
{
	return _malloc_r(_impure_ptr, n);
}

void free(void *p)
{
	_free_r(_impure_ptr, p);
}
