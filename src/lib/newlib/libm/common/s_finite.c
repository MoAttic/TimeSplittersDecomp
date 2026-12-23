#include "../../../../../include/libm_common.h"
int finite(double x)
{
	union {
		double value;
		struct { int lo, hi; } word;
	} a;
	register unsigned int magnitude __asm__("$2");
	register unsigned int mask __asm__("$3");
	register unsigned int bias __asm__("$4");

	a.value = x;
	magnitude = a.word.hi;
	__asm__ volatile("" : "+r"(magnitude));
	mask = 0x7fffffff;
	__asm__ volatile("" : "+r"(mask));
	bias = 0x80100000U;
	__asm__ volatile("" : "+r"(bias));
	magnitude &= mask;
	magnitude = magnitude + bias;
	__asm__("" : "+r"(magnitude));
	return magnitude >> 31;
}
