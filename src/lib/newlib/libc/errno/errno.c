
#include "../../../../../include/libc_reent.h"
int *__errno(void)
{
	return _impure_ptr;
}
