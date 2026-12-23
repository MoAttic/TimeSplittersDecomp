#include "../../../../../include/glue.h"

struct _reent { int _errno; };
extern int errno __attribute__((section(".bss")));

char *_sbrk_r(struct _reent *ptr, int incr)
{
	char *ret;

	errno = 0;
	if ((ret = sbrk(incr)) == (char *)-1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}

/* The program holds errno in sbss after this unit. */
__asm__(".section .sbss,\"aw\",@nobits\n.globl errno\nerrno: .space 4\n.previous");
