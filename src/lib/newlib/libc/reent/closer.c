#include "../../../../../include/glue.h"

struct _reent { int _errno; };
extern int errno __attribute__((section(".bss")));

int _close_r(struct _reent *ptr, int fd)
{
	int ret;

	errno = 0;
	if ((ret = close(fd)) == -1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}
