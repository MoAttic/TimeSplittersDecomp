#include "../../../../../include/libm_math.h"
float fabsf(float x)
{
	union {
		float value;
		unsigned int word;
	} a;

	a.value = x;
	__asm__ volatile("" : "+r"(a.word));
	a.word = a.word & 0x7fffffff;
	return a.value;
}

__asm__(".text\n.align 3");
