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

/**
 * Tests a double for infinity with integer operations only.
 * @behavior Folds the low word into the high word without the sign and compares the result with the infinity
 *     pattern without a branch. It raises no floating point exception and writes no memory.
 * @param x any double
 * @return 1 when x is positive or negative infinity, else 0
 */
int isinf(double x)
{
	int hx, lx;

	EXTRACT_WORDS(hx, lx, x);
	hx &= 0x7fffffff;
	hx |= (unsigned int)(lx | (-lx)) >> 31;
	hx = 0x7ff00000 - hx;
	return 1 - (int)((unsigned int)(hx | (-hx)) >> 31);
}
