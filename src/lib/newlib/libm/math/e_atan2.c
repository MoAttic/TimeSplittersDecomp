#include "../../../../../include/libm_math.h"
extern double atan(double x);
extern double absolute(double x) __asm__("fabs");

/* Only us-2.0 splits the constant pool into two sections. */
static const double constants[] __attribute__((section(".rodata"))) = {
	1.0e-300, 0.0, 0.7853981633974483, 1.5707963267948966,
	3.141592653589793, 1.2246467991473532e-16
};

#ifdef VERSION_US_2_0
#define ANGLE_SECTION ".rodata.p1"
#else
#define ANGLE_SECTION ".rodata"
#endif

static const double special[] __attribute__((section(ANGLE_SECTION))) = {
	-0.0, 1.5707963267948966, -1.5707963267948966,
	0.7853981633974483, -0.7853981633974483,
	2.356194490192345, -2.356194490192345,
	3.141592653589793, -3.141592653589793,
	1.5707963267948966, -1.5707963267948966, 1.5707963267948966,
	1.2246467991473532e-16, 3.141592653589793,
	1.2246467991473532e-16, 3.141592653589793
};

static inline double angle(const double *p)
{
	double value;
	__asm__(".set push\n\t.set noat\n\tlui $1,%%hi(%1)\n\tld %0,%%lo(%1)($1)\n\t.set pop" : "=r"(value) : "i"(p));
	return value;
}

double __ieee754_atan2(double input, double x)
{
	register int hx __asm__("$12"), hy __asm__("$9"), ix __asm__("$10"), iy __asm__("$8");
	register unsigned int lx __asm__("$7"), ly __asm__("$6");
	register double copy __asm__("$2");
	int quadrant;
	register unsigned int ysign __asm__("$4");
	register int gap __asm__("$2");
	register double result __asm__("$2");
	register unsigned int mask __asm__("$3"), temp __asm__("$2");
	register double z __asm__("$3"), delta __asm__("$5"), pi_value __asm__("$4");
	register unsigned long long lower __asm__("$5");
	register unsigned int flip __asm__("$4");
	union { double value; unsigned long long raw; } data;

	register double y __asm__("$11") = input;

	/* Extract the soft-float words and the unsigned high halves together. */
	__asm__("" : "+r"(y) : : "$2");
	__asm__("daddu %2,%8,$0\n\tdsll %0,%2,32\n\tdsra %0,%0,32\n\tdsra %1,%2,32\n\t"
	        "lui %3,0x7fff\n\tori %3,%3,0xffff\n\tand %4,%1,%3\n\t"
	        "daddu %2,%9,$0\n\tdsll %5,%2,32\n\tdsra %5,%5,32\n\tdsra %6,%2,32\n\t"
	        "and %7,%6,%3"
	        : "=r"(lx), "=r"(hx), "=r"(copy), "=r"(mask), "=r"(ix),
	          "=r"(ly), "=r"(hy), "=r"(iy) : "r"(x), "r"(y) : "$31");

	/* Fold nonzero low words into the NaN comparisons. */
	temp = -lx;
	mask = 0x7ff00000;
	temp = ix | ((lx | temp) >> 31);
	if (temp > mask)
		goto nan;
	temp = -ly;
	__asm__("" : "+r"(temp));
	temp = iy | ((ly | temp) >> 31);
	__asm__("" : "+r"(temp));
	if (temp > mask) {
nan:
		__asm__("" : "+r"(y) : "r"(x) : "$4");
		return x + y;
	}
	temp = (unsigned int)hx - 0x3ff00000;
	if (!(temp | lx))
		return atan(y);
	ysign = (unsigned int)hy >> 31;
	quadrant = ysign | ((hx >> 30) & 2);
	mask = iy | ly;
	if (!mask) {
		switch (quadrant) {
		case 0:
		case 1: return y;
		case 2: return angle(&special[7]);
		case 3: return angle(&special[8]);
		}
	}
	temp = ix | lx;
	if (!temp) {
		result = angle(&special[1]);
		__asm__("" : "+r"(result));
		if (hy < 0)
			result = angle(&special[2]);
		return result;
	}
	if (ix == 0x7ff00000) {
		if (iy == ix) {
			switch (quadrant) {
			case 0: return angle(&special[3]);
			case 1: return angle(&special[4]);
			case 2: return angle(&special[5]);
			case 3: return angle(&special[6]);
			}
		} else {
			switch (quadrant) {
			case 0: return 0.0;
			case 1: return special[0];
			case 2: return angle(&special[7]);
			case 3: return angle(&special[8]);
			}
		}
	}
	if (iy == 0x7ff00000) {
		result = angle(&special[9]);
		__asm__("" : "+r"(result));
		if (hy < 0)
			result = angle(&special[10]);
		return result;
	}

	/* Avoid division when the exponent gap already determines the angle. */
	gap = (iy - ix) >> 20;
	mask = gap < 61;
	__asm__("" : "+r"(mask));
	if (!mask)
		z = angle(&special[11]);
	else if (hx < 0 && gap < -60)
		z = 0.0;
	else
		z = atan(absolute(y / x));
	switch (quadrant) {
	case 0: return z;
	case 1:
		copy = z;
		__asm__("" : "+r"(copy));
		__asm__("dsra %0,%1,32" : "=r"(temp) : "r"(copy) : "$4", "$5");
		flip = 0x80000000;
		lower = 0xffffffffULL;
		__asm__("" : "+r"(flip), "+r"(lower));
		temp ^= flip;
		data.value = z;
		data.raw = (data.raw & lower) | ((unsigned long long)temp << 32);
		z = data.value;
		__asm__("" : "+r"(z));
		return z;
	case 2:
		delta = angle(&special[12]);
		__asm__("" : "+r"(delta), "+r"(z));
		result = z - delta;
		__asm__("" : "+r"(result));
		pi_value = angle(&special[13]);
		__asm__("" : "+r"(pi_value), "+r"(result));
		return pi_value - result;
	default:
		delta = angle(&special[14]);
		__asm__("" : "+r"(delta), "+r"(z));
		result = z - delta;
		__asm__("" : "+r"(result));
		delta = angle(&special[15]);
		__asm__("" : "+r"(delta), "+r"(result));
		return result - delta;
	}
}

__asm__(".text\n.align 3");
