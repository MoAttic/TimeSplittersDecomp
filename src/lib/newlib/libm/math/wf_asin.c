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
 * Arc sine in radians, with domain checking.
 *
 * @behavior Returns `__ieee754_asinf(x)`.
 * When `__fdlib_version` is -1 (IEEE) or an argument is NaN, returns the kernel
 * result. When |x| > 1, reports a domain error with result 0.0 in every other
 * mode: `errno` is set to EDOM (33) in POSIX mode (2) or when `matherr`
 * returns 0. A non-zero `err` in the record then overrides `errno`.
 * @param x value in [-1, 1]; others are domain errors
 * @return the angle in [-pi/2, pi/2], or the error record's `retval` on a domain error
 */
float asinf(float x)
{
	static const char name[] __attribute__((section(".rodata"), aligned(8))) = "asinf";
	struct exception error;
	float result = __ieee754_asinf(x);

	if (__fdlib_version == -1 || isnanf(x))
		return result;
	if (fabsf(x) > 1.0f) {
		error.type = 1;
		error.name = name;
		error.err = 0;
		error.param1 = error.param2 = x;
		error.retval = 0.0;
		if (__fdlib_version == 2 || !matherr(&error))
			*__errno() = 33;
		if (error.err)
			*__errno() = error.err;
		return error.retval;
	}
	return result;
}
