#include "../../../../../include/glue.h"

struct _reent { int _errno; };

int _read_r(struct _reent *ptr, int fd, void *buf, int cnt)
{
	int ret;

	readrErrno = 0;
	if ((ret = read(fd, buf, cnt)) == -1 && readrErrno != 0)
		ptr->_errno = readrErrno;
	return ret;
}
