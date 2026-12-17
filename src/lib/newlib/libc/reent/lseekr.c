struct _reent { int _errno; };
extern int errno __attribute__((section(".bss")));
extern int lseek(int fd, int pos, int whence);

int _lseek_r(struct _reent *ptr, int fd, int pos, int whence)
{
	int ret;

	errno = 0;
	if ((ret = lseek(fd, pos, whence)) == -1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}
