#include "../../../../../include/libm_math.h"

/**
 * Overlay that reads or writes the IEEE 754 binary64 bit pattern of a double as two words.
 * @behavior Both members share the same 64 bits of storage, low word first (little endian). A store to one
 *     member and a load of the other reinterprets the bits with no numeric conversion.
 */
typedef union {
	double value; /**< The number as a double. */
	/** The same bits as two 32 bit words. */
	struct {
		unsigned int low, high; /**< low: fraction bits 31 to 0. high: sign, exponent, fraction bits 51 to 32. */
	} word; /**< Word view of the number. */
} DoubleShape;

#define EXTRACT_WORDS(high_word, low_word, d) \
	do { \
		DoubleShape shape; \
		shape.value = (d); \
		(high_word) = shape.word.high; \
		(low_word) = shape.word.low; \
	} while (0)

#define INSERT_WORDS(d, high_word, low_word) \
	do { \
		DoubleShape shape; \
		shape.word.high = (high_word); \
		shape.word.low = (low_word); \
		(d) = shape.value; \
	} while (0)

static const double huge[] __attribute__((section(".rodata"))) = { 1.0e300, 1.0e300 };

/**
 * Largest integral double that is not greater than x.
 * @behavior Rounds toward negative infinity by editing the bit pattern. A value in (0, 1) gives +0, a value in
 *     (-1, 0) gives -1, and zeros keep their sign. An integral value and an infinity come back unchanged and a NaN
 *     stays NaN. It writes no memory.
 * @param x any double
 * @return x rounded down
 */
double floor(double x)
{
	int i0, i1, j0;
	unsigned int i, j;
	/* The stack frame of the original holds two words that no statement uses. */
	int unused[2];

	EXTRACT_WORDS(i0, i1, x);
	j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
	if (j0 < 20) {
		if (j0 < 0) {
			if (x + huge[1] > 0.0) {
				if (i0 >= 0)
					i0 = i1 = 0;
				else if (((i0 & 0x7fffffff) | i1) != 0) {
					i0 = 0xbff00000;
					i1 = 0;
				}
			}
		} else {
			i = 0x000fffff >> j0;
			if (((i0 & i) | i1) == 0)
				return x;
			if (x + huge[1] > 0.0) {
				if (i0 < 0)
					i0 += 0x00100000 >> j0;
				i0 &= ~i;
				i1 = 0;
			}
		}
	} else if (j0 > 51) {
		if (j0 == 0x400)
			return x + x;
		else
			return x;
	} else {
		i = 0xffffffffU >> (j0 - 20);
		if ((i1 & i) == 0)
			return x;
		if (x + huge[1] > 0.0) {
			if (i0 < 0) {
				if (j0 == 20)
					i0 += 1;
				else {
					j = i1 + (1 << (52 - j0));
					if (j < i1)
						i0 += 1;
					i1 = j;
				}
			}
			i1 &= ~i;
		}
	}
	INSERT_WORDS(x, i0, i1);
	return x;
}
