#include "../../../../../include/malloc.h"
extern int *_impure_ptr __attribute__((section(".data")));
extern void *_malloc_r(int *reent, unsigned long n);
extern void _free_r(int *reent, void *p);

void *malloc(unsigned long n)
{
	return _malloc_r(_impure_ptr, n);
}

void free(void *p)
{
	_free_r(_impure_ptr, p);
}
