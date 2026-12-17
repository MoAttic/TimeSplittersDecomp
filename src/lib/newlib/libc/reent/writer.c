struct _reent { int _errno; };
extern int errno __attribute__((section(".bss")));
extern int write(int fd, void *buf, int cnt);

int _write_r(struct _reent *ptr, int fd, void *buf, int cnt)
{
	int ret;

	errno = 0;
	if ((ret = write(fd, buf, cnt)) == -1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}
