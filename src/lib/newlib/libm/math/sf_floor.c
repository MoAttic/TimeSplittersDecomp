#include "../../../../../include/libm_math.h"
static const float huge __attribute__((section(".rodata"))) = 1.0e30f;

float floorf(float x)
{
	union { float value; int word; } bits;
	register int word __asm__("$4");
	int exponent;
	int mask;
	register float result __asm__("$f12");

	bits.value = x;
	word = bits.word;
	__asm__("" : "+r"(word));
	exponent = ((word >> 23) & 255) - 127;
	__asm__("" : "+r"(word));
	if (exponent < 23) {
		if (exponent < 0) {
			if (huge + x > 0.0f) {
				if (word >= 0)
					word = 0;
				else {
					register unsigned int nonzero __asm__("$2") = word & 0x7fffffff;
					register int minus_one __asm__("$3") = 0xbf800000;

					__asm__("" : "+r"(nonzero), "+r"(minus_one));
					if (nonzero)
						word = minus_one;
				}
			}
		} else {
			mask = 0x007fffff >> exponent;
			if (!(word & mask)) {
integral:
				__asm__ volatile("");
				return x;
			}
			if (huge + x > 0.0f) {
				if (word < 0)
					word += 0x00800000 >> exponent;
				word &= ~mask;
			}
		}
	} else if (exponent == 128)
		return x + x;
	else
		goto integral;
	__asm__("mtc1 %1,%0" : "=f"(result) : "r"(word));
	return result;
}

__asm__(".text\n.align 3");
