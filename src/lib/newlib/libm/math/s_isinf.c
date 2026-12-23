#include "../../../../../include/libm_math.h"
int isinf(double x)
{
	union {
		double value;
		struct { int lo, hi; } word;
	} a;
	unsigned int low;
	unsigned int high;
	register unsigned int mask __asm__("$3");
	register unsigned int neg __asm__("$5");
	unsigned int infinity;

	a.value = x;
	low = a.word.lo;
	__asm__ volatile("" : "+r"(low));
	high = a.word.hi;
	__asm__ volatile("" : "+r"(high));
	mask = 0x7fffffff;
	neg = 0U - low;
	__asm__ volatile("" : "+r"(mask), "+r"(neg));
	low |= neg;
	high &= mask;
	low >>= 31;
	infinity = 0x7ff00000;
	high |= low;
	high = infinity - high;
	return 1 - ((high | (0U - high)) >> 31);
}
