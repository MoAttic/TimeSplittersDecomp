#include "../../../../../include/libm_math.h"
extern double absolute(double x) __asm__("fabs");

static const double high[] __attribute__((section(".rodata"))) = {
	4.63647609000806094e-1,
	7.85398163397448279e-1,
	9.82793723247329054e-1,
	1.57079632679489656e+0
};
static const double low[] __attribute__((section(".rodata"))) = {
	2.26987774529616871e-17,
	3.06161699786838302e-17,
	1.39033110312309985e-17,
	6.12323399573676604e-17
};
static const double a[] __attribute__((section(".rodata"))) = {
	3.33333333333329318e-1,
	-1.99999999998764832e-1,
	1.42857142725034664e-1,
	-1.11111104054623558e-1,
	9.09088713343650656e-2,
	-7.69187620504482999e-2,
	6.66107313738753121e-2,
	-5.83357013379057349e-2,
	4.97687799461593236e-2,
	-3.65315727442169155e-2,
	1.62858201153657824e-2
};
static const double one[] __attribute__((section(".rodata"))) = {
	1.00000000000000000e+0
};
static double huge[] __attribute__((section(".rodata"))) = {
	1.00000000000000005e+300, 1.00000000000000005e+300
};

double atan(double x)
{
	union { double value; unsigned int words[2]; } bits;
	register int word __asm__("$22");
	register int mask __asm__("$3");
	register int limit __asm__("$2");
	int magnitude, id;
	double z, w, odd, even;
	register double copy __asm__("$2");
	__asm__("" : "+r"(x) : : "$31");
	__asm__ volatile("" ::: "$2", "$3", "$16", "$17", "$18", "$19", "$21", "$22", "memory");
	copy = x;
	__asm__("" : "+r"(copy));
	__asm__("dsra %0,%1,32" : "=r"(word) : "r"(copy) : "$3");
	mask = 0x7fffffff;
	__asm__("" : "+r"(mask) : : "$2");
	limit = 0x440f0000;
	__asm__("" : "+r"(limit), "+r"(mask));
	magnitude = word & mask;
	limit |= 0xffff;
	if (magnitude > limit) {
		register unsigned int low_word __asm__("$3");
		register int infinity __asm__("$4");
		copy = x;
		__asm__("" : "+r"(copy));
		bits.value = copy;
		low_word = bits.words[0];
		__asm__("" : "+r"(low_word) : : "$4");
		infinity = 0x7ff00000;
		if (magnitude > infinity || (magnitude == infinity && low_word))
			return x + x;
		if (word > 0)
			return high[3] + low[3];
		return -high[3] - low[3];
	}
	if (magnitude < 0x3fdc0000) {
		if (magnitude < 0x3e200000 && x + huge[1] > 1.0)
			return x;
		id = -1;
	} else {
		x = absolute(x);
		if (magnitude < 0x3ff30000) {
			if (magnitude < 0x3fe60000) {
				id = 0;
				x = (2.0 * x - 1.0) / (2.0 + x);
			} else {
				id = 1;
				x = (x - 1.0) / (x + 1.0);
			}
		} else if (magnitude < 0x40038000) {
			id = 2;
			x = (x - 1.5) / (1.0 + 1.5 * x);
		} else {
			id = 3;
			x = -1.0 / x;
		}
	}
	z = x * x;
	w = z * z;
	odd = z * (a[0] + w * (a[2] + w * (a[4] + w * (a[6] + w * (a[8] + w * a[10])))));
	even = w * (a[1] + w * (a[3] + w * (a[5] + w * (a[7] + w * a[9]))));
	if (id < 0)
		return x - x * (odd + even);
	z = high[id] - ((x * (odd + even) - low[id]) - x);
	return word < 0 ? -z : z;
}

__asm__(".text\n.align 3");
