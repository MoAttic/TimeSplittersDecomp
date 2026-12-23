#include "../../../../../include/libm_common.h"
int finite(double x)
{
	union {
		double value;
		struct { int lo, hi; } word;
	} a;
	register unsigned int magnitude;
	register unsigned int mask;
	register unsigned int bias __asm__("$4");

	a.value = x;
	magnitude = a.word.hi;
	mask = 0x7fffffff;
	bias = 0x80100000U;
	__asm__ volatile("" : "+r"(bias));
	magnitude &= mask;
	magnitude = magnitude + bias;
	return magnitude >> 31;
}
