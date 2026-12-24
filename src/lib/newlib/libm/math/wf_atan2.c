#include "../../../../../include/libm_math.h"
#include "../../../../../include/libc_reent.h"
#include "../../../../../include/s_matherr.h"
/**
 * Math error record in the SVID style.
 *
 * @behavior Carries one detected math error to `matherr`. The wrapper fills it on its
 * stack, then returns `retval` and applies `err` after the handler runs.
 */
struct exception {
	/** Error class: 1 domain, 3 overflow, 4 underflow. */
	int type;
	/** Name of the failing function, a NUL-terminated string. */
	const char *name;
	/** First argument of the failing call. */
	double param1;
	/** Second argument, or a copy of the only argument. */
	double param2;
	/** Value the failing call returns. A handler MAY replace it. */
	double retval;
	/** When non-zero after the handler, stored to `errno`. */
	int err;
};


/**
 * Single-precision angle of the point (x, y), with error reporting for the origin.
 *
 * @behavior Returns `__ieee754_atan2f(y, x)`.
 * When `__fdlib_version` is -1 (IEEE) or an argument is NaN, returns the kernel
 * result. When both arguments are zero, reports a domain error with result 0.0:
 * `errno` is set to EDOM (33) in POSIX mode (2) or when `matherr` returns 0.
 * A non-zero `err` in the record then overrides `errno`.
 * @param y ordinate, any float
 * @param x abscissa, any float
 * @return the angle in [-pi, pi], or the error record's `retval` at the origin
 */
float atan2f(float y, float x)
{
	static const char name[] __attribute__((section(".rodata"), aligned(8))) = "atan2f";
	struct exception error;
	float result = __ieee754_atan2f(y, x);

	if (__fdlib_version == -1 || isnanf(x) || isnanf(y))
		return result;
	if (x == 0.0f && y == 0.0f) {
		error.param1 = y;
		error.param2 = x;
		error.type = 1;
		error.name = name;
		error.err = 0;
		error.retval = 0.0;
		if (__fdlib_version == 2 || !matherr(&error))
			*__errno() = 33;
		if (error.err)
			*__errno() = error.err;
		return error.retval;
	}
	return result;
}
