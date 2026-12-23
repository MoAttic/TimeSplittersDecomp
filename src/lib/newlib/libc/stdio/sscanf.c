#include "../../../../../include/libc_stdio.h"
#include "../../../../../include/sscanf_layout.h"

extern void *_impure_ptr __attribute__((section(".data")));
extern unsigned int strlen(const char *s);
extern int __svfscanf(SscanfFILE *fp, const char *fmt, char *ap);

static int eofread(void *cookie, char *buf, int n)
{
	return 0;
}

int sscanf(const char *str, const char *fmt, ...)
{
	SscanfFILE f;
	char *ap;

	f.flags = 4;
	f.base = f.p = str;
	f.size = f.r = strlen(str);
	f.read = eofread;
	f.unget = 0;
	f.line = 0;
	f.data = _impure_ptr;
	ap = (char *)__builtin_next_arg(fmt) - 48;
	return __svfscanf(&f, fmt, ap);
}
