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

int isinf(double x)
{
	int hx, lx;

	EXTRACT_WORDS(hx, lx, x);
	hx &= 0x7fffffff;
	hx |= (unsigned int)(lx | (-lx)) >> 31;
	hx = 0x7ff00000 - hx;
	return 1 - (int)((unsigned int)(hx | (-hx)) >> 31);
}
