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

#define GET_HIGH_WORD(i, d) \
	do { \
		DoubleShape shape; \
		shape.value = (d); \
		(i) = shape.word.high; \
	} while (0)

#define SET_HIGH_WORD(d, v) \
	do { \
		DoubleShape shape; \
		shape.value = (d); \
		shape.word.high = (v); \
		(d) = shape.value; \
	} while (0)

/**
 * Magnitude of a double.
 * @behavior Clears the sign bit of the high word and changes no other bit, so -0 gives +0 and a NaN keeps its
 *     payload. It writes no memory.
 * @param x any double
 * @return x with the sign bit clear
 */
double fabs(double x)
{
	unsigned int high;

	GET_HIGH_WORD(high, x);
	SET_HIGH_WORD(x, high & 0x7fffffff);
	return x;
}
