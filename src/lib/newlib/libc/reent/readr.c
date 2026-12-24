#include "../../../../../include/glue.h"

struct _reent { int _errno; };

int _read_r(struct _reent *ptr, int fd, void *buf, int cnt)
{
	int ret;

	errno = 0;
	if ((ret = read(fd, buf, cnt)) == -1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}
