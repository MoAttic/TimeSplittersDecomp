#include "../../../../../include/assert.h"
#include "../../../../../include/libc_stdio.h"
#include "../../../../../include/libc_stdlib.h"
struct _reent { int a; int b; int c; void *err; };


void __assert(const char *file, int line, const char *failedexpr)
{
	fiprintf(assert_impure_ptr->err, "assertion \"%s\" failed: file \"%s\", line %d\n", failedexpr, file, line);
	abort();
}
