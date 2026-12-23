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
extern int isnan(double x);
extern int finite(double x);
extern double __ieee754_pow(double x, double y);
extern const double __infinity __attribute__((section(".rodata")));
extern double rint(double);

static const char name[] __attribute__((section(".rodata"), aligned(8))) = "pow";
static double invalid __attribute__((section(".rodata"), aligned(8))) = 0.0 / 0.0;

static inline void init(struct exception *error, int type, double x, double y)
{
	error->type = type;
	error->name = name;
	error->err = 0;
	error->param1 = x;
	error->param2 = y;
}

double pow(double x, double y)
{
	struct exception error;
	register double result __asm__("$17") = __ieee754_pow(x, y);

	if (__fdlib_version == -1 || isnan(y))
		goto normal;
	if (isnan(x)) {
		if (y != 0.0)
			goto normal;
		init(&error, 1, x, y);
		error.retval = x;
		if (__fdlib_version == 2) {
one:
			error.retval = 1.0;
			goto exception;
		} else if (!matherr(&error))
			*__errno() = 33;
	} else if (x == 0.0) {
		if (y == 0.0) {
			init(&error, 1, x, y);
			error.retval = 0.0;
			__asm__ volatile("" ::: "memory");
			if (__fdlib_version != 0)
				goto one;
			else if (!matherr(&error))
				*__errno() = 33;
		} else if (finite(y) && y < 0.0) {
			init(&error, 1, x, y);
			if (__fdlib_version == 0)
				error.retval = 0.0;
			else {
				error.retval = 0.0 - __infinity;
				__asm__ volatile("" ::: "memory");
			}
			if (__fdlib_version == 2 || !matherr(&error))
				*__errno() = 33;
		} else
			goto normal;
	} else if (!finite(result) && finite(x) && finite(y)) {
		if (isnan(result)) {
			init(&error, 1, x, y);
			if (__fdlib_version == 0)
				error.retval = 0.0;
			else
				error.retval = invalid;
			if (__fdlib_version == 2 || !matherr(&error))
				*__errno() = 33;
		} else {
			init(&error, 3, x, y);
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
		}
	} else if (result == 0.0 && finite(x) && finite(y)) {
		init(&error, 4, x, y);
		error.retval = 0.0;
		if (__fdlib_version == 2 || !matherr(&error))
			*__errno() = 34;
	} else
		goto normal;
exception:
	if (error.err)
		*__errno() = error.err;
	return error.retval;
normal:
	return result;
}

__asm__(".text\n.align 3");
