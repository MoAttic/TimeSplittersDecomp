#include "../../../../../include/assert.h"
struct _reent { int a; int b; int c; void *err; };

extern struct _reent *_impure_ptr __attribute__((section(".data")));
extern int fiprintf(void *fp, const char *fmt, ...);
extern void abort(void);

void __assert(const char *file, int line, const char *failedexpr)
{
	fiprintf(_impure_ptr->err, "assertion \"%s\" failed: file \"%s\", line %d\n", failedexpr, file, line);
	abort();
}
