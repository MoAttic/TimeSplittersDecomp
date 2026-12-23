#include "../../../../../include/libm_math.h"
extern int __ieee754_rem_pio2f(float x, float *remainder);
extern float __kernel_tanf(float x, float tail, int sign);

float tanf(float x)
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
	if (ix <= 0x3f490fda)
		return __kernel_tanf(x, 0.0f, 1);
	if (ix >= 0x7f800000)
		return x - x;
	quadrant = __ieee754_rem_pio2f(x, y);
	return __kernel_tanf(y[0], y[1], 1 - ((quadrant & 1) << 1));
}
