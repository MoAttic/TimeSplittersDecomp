#include "../../../../../include/libm_math.h"
struct exception {
	int type;
	const char *name;
	double param1;
	double param2;
	double retval;
	int err;
};

extern const int __fdlib_version __attribute__((section(".rodata")));
extern int matherr(struct exception *error);
extern int *__errno(void);
extern int isnanf(float x);
extern float __ieee754_sqrtf(float x);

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

__asm__(".text\n.align 3");
__asm__(".section .rodata\n.align 3\n.previous");
