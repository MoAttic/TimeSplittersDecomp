#include "../../../../../include/libm_math.h"
extern int __ieee754_rem_pio2f(float x, float *remainder);
extern float __kernel_sinf(float x, float tail, int reduced);
extern float __kernel_cosf(float x, float tail);

float cosf(float x)
{
	float y[2];
	register int ix __asm__("$4");
	register int raw __asm__("$2");
	register int mask __asm__("$3");
	int quadrant;

	__asm__("mfc1 %0,%1" : "=r"(raw) : "f"(x));
	ix = raw;
	__asm__("" : "+r"(ix) : "r"(y));
	mask = 0x7fffffff;
	__asm__("" : "+r"(mask) : "r"(ix));
	ix &= mask;
	__asm__("" : "+r"(ix));
	if (ix <= 0x3f490fd8)
		return __kernel_cosf(x, 0.0f);
	if (ix >= 0x7f800000)
		return x - x;
	quadrant = __ieee754_rem_pio2f(x, y);
	switch (quadrant & 3) {
	case 0:
		return __kernel_cosf(y[0], y[1]);
	case 1:
		return -__kernel_sinf(y[0], y[1], 1);
	case 2:
		return -__kernel_cosf(y[0], y[1]);
	default:
		return __kernel_sinf(y[0], y[1], 1);
	}
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/newlib/libm/math/sf_cos.c.0/rodata.s\"");
