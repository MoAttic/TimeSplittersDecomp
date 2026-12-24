#include "../../../../../include/libm_math.h"

typedef union {
	double value;
	struct {
		unsigned int low, high;
	} word;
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

double fabs(double x)
{
	unsigned int high;

	GET_HIGH_WORD(high, x);
	SET_HIGH_WORD(x, high & 0x7fffffff);
	return x;
}
