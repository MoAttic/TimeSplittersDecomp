#include "../../../../../include/libm_math.h"

typedef union {
	float value;
	int word;
} FloatShape;

#define GET_FLOAT_WORD(i, d) \
	do { \
		FloatShape shape; \
		shape.value = (d); \
		(i) = shape.word; \
	} while (0)

int isnanf(float x)
{
	int ix;

	GET_FLOAT_WORD(ix, x);
	ix &= 0x7fffffff;
	ix = 0x7f800000 - ix;
	return (int)((unsigned int)ix >> 31);
}
