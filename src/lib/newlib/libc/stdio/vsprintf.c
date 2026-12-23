#include "../../../../../include/libc_stdio.h"
typedef char *va_list;

#include "../../../../../include/vsprintf_layout.h"

extern int *_impure_ptr __attribute__((section(".data")));
extern int vfprintf(VsprintfFILE *fp, const char *fmt, va_list ap);

int vsprintf(char *str, const char *fmt, va_list ap)
{
	int ret;
	VsprintfFILE f;

	f.flags = 0x208;
	f.p = str;
	f.base = str;
	f.w = 0x7fffffff;
	f.size = 0x7fffffff;
	f.data = _impure_ptr;
	ret = vfprintf(&f, fmt, ap);
	*f.p = 0;
	return ret;
}

/* The program pads the end of the unit to eight bytes. */
__asm__(".text\n.align 3");
