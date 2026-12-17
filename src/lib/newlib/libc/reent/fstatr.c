struct _reent { int _errno; };
extern int errno __attribute__((section(".bss")));
extern int fstat(int fd, void *pstat);

int _fstat_r(struct _reent *ptr, int fd, void *pstat)
{
	int ret;

	errno = 0;
	if ((ret = fstat(fd, pstat)) == -1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}
