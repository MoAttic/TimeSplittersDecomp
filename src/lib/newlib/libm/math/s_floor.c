#include "../../../../../include/libm_math.h"

typedef union {
	double value;
	struct {
		unsigned int low, high;
	} word;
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
