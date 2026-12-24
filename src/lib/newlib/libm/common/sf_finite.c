#include "../../../../../include/libm_common.h"

typedef union {
	float value;
	unsigned int word;
} ieee_float_shape_type;

#define GET_FLOAT_WORD(i,d) \
	do { \
		ieee_float_shape_type gf_u; \
		gf_u.value = (d); \
		(i) = gf_u.word; \
	} while (0)

int finitef(float x)
{
	int ix;

	GET_FLOAT_WORD(ix, x);
	ix &= 0x7fffffff;
	return (unsigned int)(ix - 0x7f800000) >> 31;
}
