#include "../../../../../include/libm_math.h"
#include "../../../../../include/libc_reent.h"
#include "../../../../../include/libm_common.h"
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


static const char name[] __attribute__((section(".rodata"), aligned(8))) = "pow";
static double invalid __attribute__((section(".rodata"), aligned(8))) = 0.0 / 0.0;

/**
 * Raises `x` to the power `y` and reports the SVID error cases.
 *
 * @behavior Starts from `__ieee754_pow(x, y)` and returns it unchanged in IEEE mode
 * (`__fdlib_version` -1), when `y` is NaN, and in every case not listed here.
 * Modes are SVID 0, XOPEN 1, POSIX 2.
 * - NaN ^ 0: POSIX returns 1.0; others report a domain error returning `x`.
 * - 0 ^ 0: SVID reports a domain error returning 0.0; others return 1.0.
 * - zero ^ finite negative: domain error returning 0.0 in SVID, else -infinity.
 * - NaN result from finite arguments: domain error returning 0.0 in SVID, else NaN.
 * - infinite result from finite arguments: overflow, 3.4028234663852886e38 in SVID, else
 *   infinity; negated when `x` < 0 and `y / 2` is not integral.
 * - zero result from finite arguments: underflow returning 0.0.
 * Domain errors set `errno` to EDOM (33), range errors to ERANGE (34), in POSIX
 * mode or when `matherr` returns 0. A non-zero `err` in the record then overrides `errno`.
 * @param x base, any double
 * @param y exponent, any double
 * @return the power, or the error record's `retval` for a reported case
 */
double pow(double x, double y)
{
	struct exception error;
	double result = __ieee754_pow(x, y);

	if (__fdlib_version == -1 || isnan(y))
		return result;
	if (isnan(x)) {
		if (y == 0.0) {
			error.type = 1;
			error.name = name;
			error.err = 0;
			error.param1 = x;
			error.param2 = y;
			error.retval = x;
			if (__fdlib_version == 2)
				error.retval = 1.0;
			else if (!matherr(&error))
				*__errno() = 33;
			if (error.err)
				*__errno() = error.err;
			return error.retval;
		}
		return result;
	}
	if (x == 0.0) {
		if (y == 0.0) {
			error.type = 1;
			error.name = name;
			error.err = 0;
			error.param1 = x;
			error.param2 = y;
			error.retval = 0.0;
			if (__fdlib_version != 0)
				error.retval = 1.0;
			else if (!matherr(&error))
				*__errno() = 33;
			if (error.err)
				*__errno() = error.err;
			return error.retval;
		}
		if (finite(y) && y < 0.0) {
			error.type = 1;
			error.name = name;
			error.err = 0;
			error.param1 = x;
			error.param2 = y;
			if (__fdlib_version == 0)
				error.retval = 0.0;
			else
				error.retval = 0.0 - __infinity;
			if (__fdlib_version == 2 || !matherr(&error))
				*__errno() = 33;
			if (error.err)
				*__errno() = error.err;
			return error.retval;
		}
		return result;
	}
	if (!finite(result)) {
		if (finite(x) && finite(y)) {
			if (isnan(result)) {
				error.type = 1;
				error.name = name;
				error.err = 0;
				error.param1 = x;
				error.param2 = y;
				if (__fdlib_version == 0)
					error.retval = 0.0;
				else
					error.retval = invalid;
				if (__fdlib_version == 2 || !matherr(&error))
					*__errno() = 33;
				if (error.err)
					*__errno() = error.err;
				return error.retval;
			} else {
				error.type = 3;
				error.name = name;
				error.err = 0;
				error.param1 = x;
				error.param2 = y;
				if (__fdlib_version == 0) {
					error.retval = 3.4028234663852886e38;
					y *= 0.5;
					if (x < 0.0 && rint(y) != y)
						error.retval = -3.4028234663852886e38;
				} else {
					error.retval = __infinity;
					y *= 0.5;
					if (x < 0.0 && rint(y) != y)
						error.retval = 0.0 - __infinity;
				}
				if (__fdlib_version == 2 || !matherr(&error))
					*__errno() = 34;
				if (error.err)
					*__errno() = error.err;
				return error.retval;
			}
		}
	}
	if (result == 0.0 && finite(x) && finite(y)) {
		error.type = 4;
		error.name = name;
		error.err = 0;
		error.param1 = x;
		error.param2 = y;
		error.retval = 0.0;
		if (__fdlib_version == 2 || !matherr(&error))
			*__errno() = 34;
		if (error.err)
			*__errno() = error.err;
		return error.retval;
	}
	return result;
}
