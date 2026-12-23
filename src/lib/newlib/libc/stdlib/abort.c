#include "../../../../../include/libc_stdlib.h"
extern int raise(int sig);
extern void _exit(int status);

void abort(void)
{
	for (;;) {
		raise(6);
		_exit(1);
	}
}
