#include "../../../../../include/libm_common.h"
double copysign(double x, double y)
{
	union {
		double value;
		struct { int low, high; } word;
		unsigned long long bits;
	} a, b, result;
	register double copy __asm__("$2") = x;
	int high;
	unsigned int mask;
	unsigned long long low;
	register unsigned long long lowMask __asm__("$4");
	register unsigned long long combined __asm__("$4");
	register int sign __asm__("$5");
	unsigned int signMask;

	__asm__ volatile("" : "+r"(copy));
	a.value = copy;
	high = a.word.high;
	b.value = y;
	sign = b.word.high;
	a.value = x;
	low = a.bits;
	__asm__ volatile("" : "+r"(low));
	mask = 0x7fffffff;
	signMask = 0x80000000;
	sign &= signMask;
	high &= mask;
	__asm__ volatile("" : "+r"(sign), "+r"(high));
	lowMask = 0xffffffffULL;
	__asm__ volatile("" : "+r"(lowMask));
	low &= lowMask;
	high |= sign;
	combined = low | ((unsigned long long)high << 32);
	__asm__("" : "+r"(combined));
	result.bits = combined;
	return result.value;
}
