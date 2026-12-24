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
 * Square root with domain checking for negative input.
 *
 * @behavior Returns `__ieee754_sqrtf(x)`.
 * When `__fdlib_version` is -1 (IEEE) or an argument is NaN, returns the kernel
 * result. When `x` is below zero (-0 is not), reports a domain error whose
 * result is 0.0 in SVID mode (0) and NaN otherwise. `errno` is set to EDOM (33)
 * in POSIX mode (2) or when `matherr` returns 0. A non-zero `err` in the record then overrides `errno`.
 * @param x radicand, any float; negative values are domain errors
 * @return the square root, or the error record's `retval` on a domain error
 */
float sqrtf(float x)
{
	static const char name[] __attribute__((section(".rodata"), aligned(8))) = "sqrtf";
	static double invalid __attribute__((section(".rodata"), aligned(8))) = 0.0 / 0.0;
	struct exception error;
	float result = __ieee754_sqrtf(x);

	if (__fdlib_version == -1 || isnanf(x))
		return result;
	if (x < 0.0f) {
		error.type = 1;
		error.name = name;
		error.err = 0;
		error.param1 = error.param2 = x;
		if (__fdlib_version == 0)
			error.retval = 0.0;
		else
			error.retval = invalid;
		if (__fdlib_version == 2 || !matherr(&error))
			*__errno() = 33;
		if (error.err)
			*__errno() = error.err;
		return error.retval;
	}
	return result;
}
