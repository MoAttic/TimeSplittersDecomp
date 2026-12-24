#include "../../../../../include/glue.h"

/**
 * The leading member of the C library reentrancy structure, as the system call wrappers use it.
 * @behavior Overlays the newlib structure; a wrapper MUST write only _errno, the error number of the failed call.
 */
struct _reent { int _errno; };

/**
 * Moves the program break on behalf of a reentrancy structure.
 * @behavior MUST clear errno, call sbrk, and copy a nonzero errno into ptr only when sbrk fails.
 * @param ptr reentrancy structure that receives the error number.
 * @param incr bytes to add to the break; MAY be negative or zero.
 * @return the previous break, or (char *)-1 on failure.
 */
char *_sbrk_r(struct _reent *ptr, int incr)
{
	char *ret;

	errno = 0;
	if ((ret = sbrk(incr)) == (char *)-1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}

/* The library errno lives in the small data of this unit. */
int errno __attribute__((section(".sbss"))) = 0;
