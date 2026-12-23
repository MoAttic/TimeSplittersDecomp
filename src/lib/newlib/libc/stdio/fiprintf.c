#include "../../../../../include/libc_stdio.h"
typedef char *va_list;
/* The eabi saves a2 to t3 in front of the stack arguments, so the list starts six words earlier. */
#define va_start(ap, last) ((ap) = (char *)__builtin_next_arg(last) - 48)
#define va_end(ap)

extern int vfiprintf(void *fp, const char *fmt, va_list ap);

int fiprintf(void *fp, const char *fmt, ...)
{
	int ret;
	va_list ap;

	va_start(ap, fmt);
	ret = vfiprintf(fp, fmt, ap);
	va_end(ap);
	return ret;
}
