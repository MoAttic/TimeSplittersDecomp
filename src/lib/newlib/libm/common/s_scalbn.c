#include "../../../../../include/libm_common.h"
extern double copysign(double magnitude, double sign);

static double factors[] __attribute__((section(".rodata"))) = {
	1.8014398509481984e16, 5.5511151231257827e-17, 1.0e300, 1.0e-300, 1.0e-300, 1.0e300
};

double scalbn(double x, int n)
{
	union { unsigned long long raw; double value; struct { int low, high; } words; } bits;
	register int high __asm__("$6");
	register int exponent __asm__("$3");
	register double arg __asm__("$4") = x;
	register double copy __asm__("$2");
	register double sign __asm__("$5");
	register double factor __asm__("$16");
	register double local __asm__("$3");
	register unsigned long long low_mask __asm__("$3");
	register int limit __asm__("$2");
	register int exp_mask __asm__("$17");
	register int new_high __asm__("$2");
	register int field_bits __asm__("$5");
	register int low __asm__("$5");

	__asm__("" : "+r"(n) : : "$31");
	__asm__ volatile("" ::: "$2", "$3", "$17", "memory");

	copy = arg;
	__asm__("" : "+r"(copy));
	__asm__("dsra %0,%1,32" : "=r"(high) : "r"(copy));
	__asm__("dsll %0,%1,32" : "=r"(low) : "r"(copy), "r"(high));
	__asm__("dsra %0,%1,32" : "+r"(low));
	__asm__("" : "+r"(low), "+r"(high) : : "$17");
	exp_mask = 0x7ff00000;
	__asm__("" : "+r"(exp_mask));
	{
		register int field __asm__("$2") = high & exp_mask;
		__asm__("" : "+r"(field));
		exponent = field >> 20;
	}
	if (!exponent) {
		register int magnitude __asm__("$2") = 0x7fffffff;
		__asm__("" : "+r"(magnitude));
		magnitude = low | (high & magnitude);
		__asm__("" : "+r"(magnitude));
		if (!magnitude)
			return arg;
		/* Normalize a subnormal input before adjusting its exponent. */
		sign = 1.8014398509481984e16;
		__asm__(".align 2" : "+r"(sign));
		copy = arg * sign;
		__asm__("" : "+r"(copy));
		arg = copy;
		__asm__("dsra %0,%1,32" : "=r"(high) : "r"(copy), "r"(arg));
		exponent = high & exp_mask;
		__asm__("" : "+r"(exponent) : : "$2");
		exponent >>= 20;
		limit = -50000;
		__asm__("" : "+r"(limit), "+r"(exponent));
		exponent -= 54;
		if (n < limit)
			return arg * factors[4];
	}
	if (exponent == 2047)
		return arg + arg;
	exponent += n;
	if (exponent > 2046) {
		sign = arg;
		__asm__("" : "+r"(sign));
		factor = factors[5];
		return copysign(factor, sign) * factor;
	}
	if (exponent > 0) {
		field_bits = exponent << 20;
		__asm__("" : "+r"(field_bits));
		new_high = 0x800fffff;
		__asm__("" : "+r"(new_high));
		local = arg;
		__asm__("" : "+r"(local));
		bits.value = local;
		new_high = (high & new_high) | field_bits;
		__asm__("" : "+r"(new_high));
		bits.words.high = new_high;
		arg = bits.value;
		__asm__("" : "+r"(arg));
		return arg;
	}
	__asm__(".align 3");
	if (exponent <= -54) {
		if (n > 50000) {
			sign = arg;
			__asm__("" : "+r"(sign));
			factor = factors[5];
			return copysign(factor, sign) * factor;
		}
		sign = arg;
		__asm__("" : "+r"(sign));
		factor = factors[4];
		return copysign(factor, sign) * factor;
	}
	/* Build a normal value, then scale it into the subnormal range. */
	exponent += 54;
	__asm__("" : "+r"(exponent) : : "$2");
	new_high = 0x800fffff;
	__asm__("" : "+r"(new_high) : : "$5");
	field_bits = exponent << 20;
	__asm__("" : "+r"(field_bits), "+r"(new_high));
	new_high = high & new_high;
	__asm__("" : "+r"(new_high) : : "$3");
	low_mask = 0xffffffffULL;
	__asm__("" : "+r"(low_mask), "+r"(new_high));
	new_high |= field_bits;
	bits.value = arg;
	bits.raw &= low_mask;
	arg = bits.value;
	__asm__("" : "+r"(arg), "+r"(new_high));
	bits.value = arg;
	bits.raw |= (unsigned long long)new_high << 32;
	arg = bits.value;
	__asm__("" : "+r"(arg) : : "$5");
	sign = 5.5511151231257827e-17;
	__asm__(".align 2" : "+r"(sign) : "r"(arg));
	return arg * sign;
}

__asm__(".text\n.align 3");
