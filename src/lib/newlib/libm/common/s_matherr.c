#include "../../../../../include/s_matherr.h"
/**
 * Math error record in the SVID style.
 *
 * @behavior The view of an error record that `matherr` reads. It has no `err` member.
 * @hazard The wrappers pass a larger record with a trailing `err` and a
 * `const char *name`. The two layouts MUST keep the same leading members.
 */
struct exception {
	/** Error class code set by the caller. */
	int type;
	/** Name of the failing function, a NUL-terminated string. */
	char *name;
	/** First argument of the failing call. */
	double param1;
	/** Second argument of the failing call. */
	double param2;
	/** Value the failing call is to return. */
	double retval;
};

/**
 * Default math error handler, which leaves every error unhandled.
 *
 * @behavior Returns 0 for every record, so the calling wrapper sets `errno` itself. It
 * compares `param1` with itself for a NaN, but both paths return 0. The record
 * is not written.
 * @param x error record, MUST NOT be null
 * @return 0 always
 */
int matherr(struct exception *x)
{
	int n = 0;

	if (x->param1 != x->param1)
		return 0;
	return n;
}
