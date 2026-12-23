#include "../../../../../include/libc_stdio.h"
#define va_start(ap, last) ((ap) = (char *)__builtin_next_arg(last) - 48)
#define va_end(ap)

#include "../../../../../include/printf_layout.h"
struct _reent { int errno_; int stdin_; PrintfFILE *stdout_; };

#include "../../../../../include/vfprintf.h"

int _printf_r(struct _reent *ptr, const char *fmt, ...)
{
	int ret;
	va_list ap;

	va_start(ap, fmt);
	ret = printf_vfprintf_r(ptr, ptr->stdout_, fmt, ap);
	va_end(ap);
	return ret;
}

int printf(const char *fmt, ...)
{
	int ret;
	va_list ap;

	ap = (char *)__builtin_next_arg(fmt) - 56;
	printf_impure_ptr->stdout_->data = printf_impure_ptr;
	ret = vfprintf(printf_impure_ptr->stdout_, fmt, ap);
	va_end(ap);
	return ret;
}
