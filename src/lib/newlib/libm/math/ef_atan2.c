#include "../../../../../include/libm_math.h"
extern float atanf(float x);
extern float absolute(float x) __asm__("fabsf");

static float tiny_data __attribute__((section(".rodata"))) = 1.0000000032e-30f;
static float zero_data __attribute__((section(".rodata"))) = 0.0f;
static float quarter_data __attribute__((section(".rodata"))) = 7.8539818525e-1f;
static float half_data __attribute__((section(".rodata"))) = 1.5707963705e+0f;
static float pi_data __attribute__((section(".rodata"))) = 3.1415925026e+0f;
static float tail_data __attribute__((section(".rodata"))) = 1.5099578832e-7f;
static float negative_zero __attribute__((section(".rodata"))) = -0.0f;

float __ieee754_atan2f(float input, float x)
{
	union { float value; int word; } bits;
	const float tiny = 1.0000000032e-30f, quarter = 7.8539818525e-1f;
	const float half = 1.5707963705e+0f, pi = 3.1415925026e+0f, tail = 1.5099578832e-7f;
	register int hx __asm__("$7"), hy __asm__("$6");
	register int ix __asm__("$5"), iy __asm__("$4");
	register int mask __asm__("$2"), raw __asm__("$3");
	int quadrant;
	register int gap __asm__("$2");
	register float z __asm__("$3");

	register float arg __asm__("$8");
	float y;

	/* Keep the signed words and clear their sign bits for magnitude comparisons. */
	__asm__("mfc1 %0,%2\n\tmov.s %1,%3" : "=r"(arg), "=f"(y) : "f"(x), "f"(input));
	__asm__("daddu %3,%6,$0\n\tlui %0,0x7fff\n\tori %0,%0,0xffff\n\t"
	        "and %1,%3,%0\n\tmfc1 %2,%7\n\tdaddu %4,%2,$0\n\tand %5,%4,%0"
	        : "=r"(mask), "=r"(ix), "=r"(raw), "=r"(hx), "=r"(hy), "=r"(iy) : "r"(arg), "f"(y) : "$31");

	raw = 0x7f800000;
	if (ix > raw)
		goto nan;
	__asm__("" : "+r"(iy) : "r"(raw) : "$2");
	mask = iy > raw;
	__asm__("" : "+r"(mask));
	if (mask)
nan:
		return arg + y;
	if (hx == 0x3f800000)
		return atanf(y);
	/* The low bit holds the sign of y and the next bit the sign of x. */
	quadrant = ((unsigned int)hy >> 31) | ((hx >> 30) & 2);
	if (!iy) {
		switch (quadrant) {
		case 0:
		case 1: return y;
		case 2: return pi + tiny;
		case 3: return -pi - tiny;
		}
	}
	if (!ix)
		return hy < 0 ? -half - tiny : half + tiny;
	if (ix == 0x7f800000) {
		if (iy == ix) {
			switch (quadrant) {
			case 0: return quarter + tiny;
			case 1: return -quarter - tiny;
			case 2: return 3.0f * quarter + tiny;
			case 3: return -3.0f * quarter - tiny;
			}
		} else {
			switch (quadrant) {
			case 0: return 0.0f;
			case 1: return negative_zero;
			case 2: return pi + tiny;
			case 3: return -pi - tiny;
			}
		}
	}
	if (iy == 0x7f800000)
		return hy < 0 ? -half - tiny : half + tiny;

	/* Avoid division when the exponent gap already determines the angle. */
	gap = (iy - ix) >> 23;
	raw = gap < 61;
	__asm__("" : "+r"(raw));
	if (!raw) {
		__asm__ volatile("" ::: "$3");
		raw = 0x3fc90fdc;
		__asm__("" : "=r"(z) : "0"(raw));
	} else if (hx < 0 && gap < -60)
		z = 0.0f;
	else {
		register float divisor __asm__("$f2") = arg;
		__asm__("" : "+f"(divisor));
		z = atanf(absolute(y / divisor));
	}
	switch (quadrant) {
	case 0: return z;
	case 1:
		__asm__("" : "=r"(raw) : "0"(z));
		bits.word = raw ^ 0x80000000;
		return bits.value;
	case 2: {
		register float residual __asm__("$f0") = tail;
		register float angle __asm__("$f2"), circle __asm__("$f1");
		__asm__("" : "+f"(residual) : : "$f2");
		angle = z;
		__asm__("" : "+f"(angle), "+f"(residual) : : "$f1");
		circle = pi;
		__asm__("" : "+f"(circle), "+f"(angle), "+f"(residual));
		return circle - (angle - residual);
	}
	default: {
		register float residual __asm__("$f0") = tail;
		register float angle __asm__("$f2"), circle __asm__("$f1");
		__asm__("" : "+f"(residual) : : "$f2");
		angle = z;
		__asm__("" : "+f"(angle), "+f"(residual) : : "$f1");
		circle = pi;
		__asm__("" : "+f"(circle), "+f"(angle), "+f"(residual));
		return (angle - residual) - circle;
	}
	}
}

__asm__(".text\n.align 3");
