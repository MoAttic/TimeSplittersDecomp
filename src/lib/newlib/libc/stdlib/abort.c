#include "../../../../../include/libc_stdlib.h"
#include "../../../../../include/libgcc2.h"
#include "../../../../../include/signal.h"

void abort(void)
{
	for (;;) {
		raise(6);
		_exit(1);
	}
}
