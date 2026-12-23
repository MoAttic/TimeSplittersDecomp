#include "../../../../../include/sprintf.h"
typedef char *va_list;

#include "../../../../../include/sprintf_layout.h"

extern int *_impure_ptr __attribute__((section(".data")));
extern int vfprintf(SprintfFILE *fp, const char *fmt, va_list ap);

int _sprintf_r(int *reent, char *str, const char *fmt, ...)
{
	int ret;
	va_list ap;
	SprintfFILE f;

	f.flags = 0x208;
	f.p = str;
	f.base = str;
	f.w = 0x7fffffff;
	f.size = 0x7fffffff;
	f.data = reent;
	ap = (char *)__builtin_next_arg(fmt) - 40;
	ret = vfprintf(&f, fmt, ap);
	*f.p = 0;
	return ret;
}

int sprintf(char *str, const char *fmt, ...)
{
	int ret;
	va_list ap;
	SprintfFILE f;

	f.flags = 0x208;
	f.p = str;
	f.base = str;
	f.w = 0x7fffffff;
	f.size = 0x7fffffff;
	f.data = _impure_ptr;
	ap = (char *)__builtin_next_arg(fmt) - 48;
	ret = vfprintf(&f, fmt, ap);
	*f.p = 0;
	return ret;
}
