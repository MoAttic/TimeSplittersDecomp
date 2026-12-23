#include "../../../../../include/glue.h"

struct _reent { int _errno; };

char *_sbrk_r(struct _reent *ptr, int incr)
{
	char *ret;

	sbrkrErrno = 0;
	if ((ret = sbrk(incr)) == (char *)-1 && sbrkrErrno != 0)
		ptr->_errno = sbrkrErrno;
	return ret;
}

/* The program holds sbrkrErrno in sbss after this unit. */
__asm__(".section .sbss,\"aw\",@nobits\n.globl errno\nerrno: .space 4\n.previous");
