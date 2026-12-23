#include "../../../../../include/libm_common.h"
extern float copysignf(float magnitude, float sign);

float scalbnf(float x, int n)
{
	union { float value; int word; } bits;
	register float arg __asm__("$5");
	register int stack __asm__("$29");
	register int word __asm__("$6");
	register int exponent __asm__("$3");
	register int mask __asm__("$7");
	register int tmp __asm__("$2");
	register float scaled __asm__("$f1");
	register float factor __asm__("$f0");
	register float special __asm__("$f2");
	const float tiny = 1.0e-30f, huge = 1.0e30f;

	__asm__("mfc1 %0,%1" : "=r"(arg) : "f"(x), "r"(stack) : "$7");
	bits.value = arg;
	word = bits.word;
	mask = 0x7f800000;
	__asm__("" : "+r"(mask) : "r"(word));
	tmp = word & mask;
	exponent = tmp >> 23;
	if (!exponent) {
		tmp = word & 0x7fffffff;
		__asm__("" : "+r"(tmp));
		if (!tmp)
			return arg;
		__asm__(".align 3");
		factor = 33554432.0f;
		__asm__ volatile("" : "+f"(factor), "+r"(arg) : : "$2");
		scaled = arg;
		__asm__("" : "+f"(scaled));
		scaled *= factor;
		__asm__("" : "+f"(scaled));
		arg = scaled;
		__asm__ volatile("" : "+r"(arg) : : "$2");
		bits.value = arg;
		word = bits.word;
		__asm__("" : "+r"(word), "+r"(arg));
		bits.value = arg;
		exponent = bits.word & mask;
		__asm__ volatile("" : "+r"(exponent) : : "$2");
		tmp = 0xffff0000;
		exponent >>= 23;
		__asm__("" : "+r"(exponent), "+r"(tmp));
		tmp |= 0x3cb0;
		exponent -= 25;
		if (n < tmp)
			return tiny * scaled;
	}
	__asm__(".align 3");
	if (exponent == 255) {
		special = arg;
		__asm__("" : "+f"(special));
		return special + special;
	}
	exponent += n;
	if (exponent > 254)
		return huge * copysignf(huge, arg);
	if (exponent > 0) {
		tmp = word & 0x807fffff;
		bits.word = tmp | (exponent << 23);
		arg = bits.value;
		return arg;
	}
	__asm__(".align 3");
	if (exponent <= -25) {
		if (n > 50000)
			return huge * copysignf(huge, arg);
		return tiny * copysignf(tiny, arg);
	}
	exponent += 25;
	__asm__ volatile("" : "+r"(exponent) : : "$2");
	tmp = 0x807fffff;
	__asm__("" : "+r"(tmp), "+r"(exponent));
	exponent <<= 23;
	__asm__("" : "+r"(exponent), "+r"(tmp));
	tmp = word & tmp;
	__asm__("" : "+r"(tmp));
	bits.word = tmp | exponent;
	arg = bits.value;
	__asm__ volatile("" : "+r"(arg) : : "$f0");
	factor = 2.98023223876953125e-8f;
	__asm__("" : "+f"(factor), "+r"(arg));
	scaled = arg;
	__asm__("" : "+f"(scaled));
	factor = scaled * factor;
	__asm__(".align 3" : "+f"(factor));
	return factor;
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/newlib/libm/common/sf_scalbn.c.0/rodata.s\"");
