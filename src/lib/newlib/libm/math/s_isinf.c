#include "../../../../../include/libm_math.h"
int isinf(double x)
{
	union {
		double value;
		struct { int lo, hi; } word;
	} a;
	register unsigned int low __asm__("$2");
	register unsigned int high __asm__("$4");
	register unsigned int mask __asm__("$3");
	register unsigned int neg __asm__("$5");
	register unsigned int infinity __asm__("$5");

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
	__asm__ volatile("" : "+r"(low), "+r"(high));
	infinity = 0x7ff00000;
	__asm__ volatile("" : "+r"(infinity));
	high |= low;
	high = infinity - high;
	__asm__("" : "+r"(high));
	return 1 - ((high | (0U - high)) >> 31);
}
