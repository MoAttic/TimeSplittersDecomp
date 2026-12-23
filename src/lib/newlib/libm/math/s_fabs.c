#include "../../../../../include/libm_math.h"
double fabs(double x)
{
	union {
		double value;
		struct { int low, high; } word;
		unsigned long long bits;
	} a, result;
	register double copy __asm__("$2") = x;
	register int high __asm__("$2");
	register unsigned int mask __asm__("$3");
	register unsigned long long low __asm__("$5");
	register unsigned long long lowMask __asm__("$4");
	register unsigned long long combined __asm__("$4");

	__asm__ volatile("" : "+r"(copy));
	a.value = copy;
	high = a.word.high;
	__asm__ volatile("" : "+r"(high));
	a.value = x;
	low = a.bits;
	__asm__ volatile("" : "+r"(low));
	mask = 0x7fffffff;
	lowMask = 0xffffffffULL;
	__asm__ volatile("" : "+r"(lowMask), "+r"(mask));
	low &= lowMask;
	__asm__("" : "+r"(low));
	high &= mask;
	combined = low | ((unsigned long long)high << 32);
	__asm__("" : "+r"(combined));
	result.bits = combined;
	return result.value;
}

__asm__(".text\n.align 3");
