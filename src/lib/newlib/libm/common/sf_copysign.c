#include "../../../../../include/libm_common.h"
float copysignf(float x, float y)
{
	union { float value; unsigned int word; } a, b;
	register float left __asm__("$5") = x;
	register float right __asm__("$4") = y;
	register unsigned int sign __asm__("$3");
	register unsigned int mask __asm__("$2");
	register unsigned int high __asm__("$4");
	register unsigned int result __asm__("$5");

	__asm__ volatile("" : "+r"(right), "+r"(left));
	a.value = left;
	b.value = right;
	sign = b.word;
	__asm__ volatile("" : "+r"(sign));
	mask = 0x7fffffff;
	__asm__ volatile("" : "+r"(mask));
	high = 0x80000000;
	__asm__ volatile("" : "+r"(mask), "+r"(high));
	result = a.word & mask;
	sign &= high;
	result |= sign;
	__asm__("" : "+r"(result));
	a.word = result;
	return a.value;
}
