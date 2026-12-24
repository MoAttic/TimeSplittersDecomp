#include "../../../../../include/libm_math.h"
#include "../../../../../include/libc_reent.h"
#include "../../../../../include/libm_common.h"
#include "../../../../../include/s_matherr.h"
struct exception {
	int type;
	const char *name;
	double param1;
	double param2;
	double retval;
	int err;
};


static const char name[] __attribute__((section(".rodata"), aligned(8))) = "powf";
static double invalid __attribute__((section(".rodata"), aligned(8))) = 0.0 / 0.0;

float powf(float x, float y)
{
	struct exception error;
	float result = __ieee754_powf(x, y);

	if (__fdlib_version == -1 || isnanf(y))
		return result;
	if (isnanf(x)) {
		if (y == 0.0f) {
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
	if (x == 0.0f) {
		if (y == 0.0f) {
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
		if (finitef(y) && y < 0.0f) {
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
	if (!finitef(result)) {
		if (finitef(x) && finitef(y)) {
			if (isnanf(result)) {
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
	if (result == 0.0f && finitef(x) && finitef(y)) {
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
