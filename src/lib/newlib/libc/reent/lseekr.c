struct _reent { int _errno; };
#include "../../../../../include/glue.h"

int _lseek_r(struct _reent *ptr, int fd, int pos, int whence)
{
	int ret;

	lseekrErrno = 0;
	if ((ret = lseek(fd, pos, whence)) == -1 && lseekrErrno != 0)
		ptr->_errno = lseekrErrno;
	return ret;
}
