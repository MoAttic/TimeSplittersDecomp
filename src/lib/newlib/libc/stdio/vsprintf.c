#include "../../../../../include/libc_stdio.h"
typedef char *va_list;

#include "../../../../../include/vsprintf_layout.h"

#include "../../../../../include/vfprintf.h"

int vsprintf(char *str, const char *fmt, va_list ap)
{
	int ret;
	VsprintfFILE f;

	f.flags = 0x208;
	f.p = str;
	f.base = str;
	f.w = 0x7fffffff;
	f.size = 0x7fffffff;
	f.data = vsprintf_impure_ptr;
	ret = vfprintf(&f, fmt, ap);
	*f.p = 0;
	return ret;
}

/* The program pads the end of the unit to eight bytes. */
