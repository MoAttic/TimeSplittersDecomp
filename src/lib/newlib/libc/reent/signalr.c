#include "../../../../../include/glue.h"

struct _reent { int _errno; };

int _kill_r(struct _reent *ptr, int pid, int sig)
{
	int ret;

	signalrErrno = 0;
	if ((ret = kill(pid, sig)) == -1 && signalrErrno != 0)
		ptr->_errno = signalrErrno;
	return ret;
}

int _getpid_r(struct _reent *ptr)
{
	return getpid();
}
