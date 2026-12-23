#include "../../../../../include/libm_common.h"
static const double offset[] __attribute__((section(".rodata"))) = {
	4503599627370496.0, -4503599627370496.0
};

/* In gp64 mode la expands to daddiu. The EE code uses a 32-bit address. */
#define OFFSET_ADDRESS(base, value) \
	__asm__("lui %0,%%hi(%1)\n\taddiu %0,%0,%%lo(%1)" \
	        : "=r"(base) : "i"(offset), "r"(value))

double rint(double x)
{
	union { double value; unsigned long long raw; } bits;
	unsigned int low, sign;
	int biased;
	unsigned int mask;
	double arg = x;
	register double copy __asm__("$2");
	register int high __asm__("$6"), exponent;
	double rounded;
	register unsigned long long low_mask __asm__("$17");
	register unsigned long long upper __asm__("$2");
	register const double *small_table __asm__("$4");
	register unsigned int temp __asm__("$2"), preserve __asm__("$3"), sticky;
	register double saved __asm__("$3");
	const double *table;
	double bias;
	double result;
	register unsigned long long bottom __asm__("$2"), top __asm__("$9");
	union { double value; unsigned long long raw; } packed;

	double scratch;

	__asm__ volatile("" : "=m"(scratch) : : "$2", "$3", "$16", "$17", "$18", "$19", "memory");
	copy = arg;
	__asm__("dsll %0,%1,32" : "=r"(low) : "r"(copy));
	__asm__("dsra %0,%1,32" : "+r"(low));
	__asm__("dsra %0,%1,32" : "=r"(high) : "r"(copy), "r"(low));
	temp = high >> 20;
	biased = temp & 2047;
	exponent = biased - 1023;
	sign = (unsigned int)high >> 31;
	if (exponent < 20) {
		if (exponent < 0) {
			if (!((high & 0x7fffffff) | low))
				return arg;
			/* Keep a sticky bit for fractions below one and restore the sign after rounding. */
			preserve = 0xfffe0000;
			sticky = 0x80000;
			temp = high & 0xfffff;
			low |= temp;
			high &= preserve;
			temp = -low;
			temp = ((low | temp) >> 12) & sticky;
			high |= temp;
			__asm__("" : "+r"(high) : : "$2", "$3", "$4", "memory");
			saved = arg;
			__asm__("" : "+r"(saved) : : "$17");
			low_mask = 0xffffffffULL;
			__asm__("" : "+r"(low_mask), "+r"(high));
			upper = (unsigned long long)high << 32;
			bits.value = saved;
			bits.raw = (bits.raw & low_mask) | upper;
			arg = bits.value;
			OFFSET_ADDRESS(small_table, arg);
			temp = sign << 3;
			bias = *(const double *)(temp + (unsigned int)small_table);
			rounded = bias + arg;
			arg = bias;
			__asm__("" : "+r"(arg));
			copy = rounded - arg;
			result = copy;
			__asm__("dsra %0,%1,32" : "=r"(high) : "r"(copy), "r"(result));
			preserve = high & 0x7fffffff;
			temp = sign << 31;
			__asm__("" : "+r"(preserve), "+r"(temp), "+r"(result));
			bits.value = result;
			bits.raw &= low_mask;
			result = bits.value;
			__asm__("" : "+r"(result), "+r"(temp));
			preserve |= temp;
			bits.value = result;
			bits.raw |= (unsigned long long)preserve << 32;
			result = bits.value;
			return result;
		}
		mask = 0xfffff >> exponent;
		if (!((high & mask) | low))
			return arg;
		mask >>= 1;
		if ((high & mask) | low) {
			if (exponent == 19)
				low = 0x40000000;
			else {
				register int base __asm__("$3") = high & ~mask;
				high = base | (0x20000 >> exponent);
			}
		}
	} else if (exponent > 51) {
		if (exponent == 1024)
			return arg + arg;
		return arg;
	} else {
		exponent = biased - 1043;
		mask = 0xffffffffU >> exponent;
		if (!(low & mask))
			return arg;
		mask >>= 1;
		if (low & mask) {
			int base = low & ~mask;
			low = base | (0x40000000 >> exponent);
		}
	}
	/* Adding and subtracting signed 2^52 rounds the adjusted mantissa. */
	bottom = low;
	__asm__("" : "+r"(bottom), "+r"(high));
	top = (unsigned long long)high << 32;
	packed.raw = top | bottom;
	arg = packed.value;
	OFFSET_ADDRESS(table, arg);
	__asm__("" : "+r"(table) : "r"(arg));
	temp = sign << 3;
	bias = *(const double *)(temp + (unsigned int)table);
	rounded = bias + arg;
	return rounded - bias;
}
