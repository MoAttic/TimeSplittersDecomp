struct _reent { int _errno; };
#include "../../../../../include/glue.h"

int _fstat_r(struct _reent *ptr, int fd, void *pstat)
{
	int ret;

	fstatrErrno = 0;
	if ((ret = fstat(fd, pstat)) == -1 && fstatrErrno != 0)
		ptr->_errno = fstatrErrno;
	return ret;
}
