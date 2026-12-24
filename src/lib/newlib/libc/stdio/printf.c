#include "../../../../../include/libc_stdio.h"
#define va_start(ap, last) ((ap) = (char *)__builtin_next_arg(last) - 48)
#define va_end(ap)

#include "../../../../../include/printf_layout.h"
struct _reent { int errno_; int stdin_; PrintfFILE *stdout_; };

#include "../../../../../include/vfprintf.h"
int _vfprintf_r(struct VfprintfReent *r, VfprintfFILE *fp, const char *format, char *args);

int _printf_r(struct _reent *ptr, const char *fmt, ...)
{
	int ret;
	va_list ap;

	va_start(ap, fmt);
	ret = _vfprintf_r((struct VfprintfReent *)ptr, (VfprintfFILE *)ptr->stdout_, fmt, ap);
	va_end(ap);
	return ret;
}

int printf(const char *fmt, ...)
{
	int ret;
	va_list ap;

	ap = (char *)__builtin_next_arg(fmt) - 56;
	_impure_ptr->stdout_->data = _impure_ptr;
	ret = vfprintf(_impure_ptr->stdout_, fmt, ap);
	va_end(ap);
	return ret;
}
