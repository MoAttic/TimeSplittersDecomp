#include "../../../../../include/libm_math.h"
float __ieee754_sqrtf(float x)
{
	union { float value; int word; } bits;
	register int word __asm__("$5");
	register int exponent __asm__("$6");
	register int root __asm__("$4");
	register int sum __asm__("$7");
	register int trial __asm__("$3");
	register int scale __asm__("$8");
	unsigned int bit;
	register int shift __asm__("$4");
	register int raw __asm__("$2");
	register int mask __asm__("$3");

	__asm__("mfc1 %0,%1" : "=r"(raw) : "f"(x));
	word = raw;
	__asm__("" : "+r"(word));
	__asm__("lui %0,0x7f80" : "=r"(mask) : "r"(word));
	if ((word & mask) == mask)
		return x * x + x;
	__asm__(".align 3" : "+r"(word));
	if (word <= 0) {
		raw = word & 0x7fffffff;
		__asm__("" : "+r"(raw), "+f"(x));
		{
			register float result __asm__("$f0") = x;
			if (raw) {
				if (word >= 0)
					goto positive;
				result = (x - x) / (x - x);
			}
			__asm__("" : "+f"(result));
			return result;
		}
	}
positive:
	exponent = word >> 23;
	if (!exponent) {
		__asm__("" : "+r"(exponent));
		raw = word & 0x00800000;
		__asm__ volatile("" : "+r"(raw) : : "$4");
		shift = 0;
		if (!raw) {
			mask = 1;
			__asm__("" : "+r"(mask), "+r"(shift));
			do {
				word <<= 1;
				__asm__("lui %0,0x80" : "=r"(raw) : "r"(word));
				raw = word & raw;
				__asm__("" : "+r"(raw), "+r"(shift));
				shift++;
			} while (!raw);
			exponent = mask - shift;
		} else {
			__asm__("li %0,1" : "=r"(mask), "+r"(shift));
			exponent = mask - shift;
		}
	}
	raw = 0x007f0000;
	__asm__("" : "+r"(raw), "+r"(exponent));
	exponent -= 127;
	raw |= 0xffff;
	root = exponent & 1;
	__asm__("" : "+r"(raw), "+r"(root));
	__asm__("lui %0,0x80" : "=r"(mask), "+r"(raw), "+r"(exponent) : "r"(root));
	raw = word & raw;
	__asm__("" : "+r"(raw));
	exponent >>= 1;
	word = raw | mask;
	__asm__("" : "+r"(word), "+r"(exponent));
	word <<= root;
	__asm__("" : "+r"(word), "+r"(exponent));

	/* Extract the root one bit at a time, keeping a guard bit. */
	scale = (unsigned int)exponent << 23;
	word <<= 1;
	__asm__ volatile("" : "+r"(word), "+r"(scale) : : "$7", "$4");
	root = sum = 0;
	__asm__("" : "+r"(sum), "+r"(root), "+r"(word), "+r"(scale));
	for (bit = 0x01000000; bit; bit >>= 1) {
		trial = sum + bit;
		__asm__("" : "+r"(trial));
		if (trial <= word) {
			sum = trial + bit;
			word -= trial;
			root += bit;
		}
		word <<= 1;
	}
	if (word)
		root += root & 1;
	root >>= 1;
	__asm__("" : "+r"(root));
	mask = 0x3f000000;
	__asm__("" : "+r"(mask));
	word = root + mask;
	__asm__("" : "+r"(word));
	raw = word + scale;
	__asm__("" : "+r"(raw));
	bits.word = raw;
	return bits.value;
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/newlib/libm/math/ef_sqrt.c.0/rodata.s\"");
