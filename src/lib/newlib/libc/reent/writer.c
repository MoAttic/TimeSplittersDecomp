struct _reent { int _errno; };
#include "../../../../../include/glue.h"

int _write_r(struct _reent *ptr, int fd, void *buf, int cnt)
{
	int ret;

	writerErrno = 0;
	if ((ret = write(fd, buf, cnt)) == -1 && writerErrno != 0)
		ptr->_errno = writerErrno;
	return ret;
}
