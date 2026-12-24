#include "../../../../../include/libm_common.h"

typedef union {
	double value;
	struct {
		unsigned int lsw, msw;
	} parts;
} ieee_double_shape_type;

#define EXTRACT_WORDS(ix0,ix1,d) \
	do { \
		ieee_double_shape_type ew_u; \
		ew_u.value = (d); \
		(ix0) = ew_u.parts.msw; \
		(ix1) = ew_u.parts.lsw; \
	} while (0)

#define GET_HIGH_WORD(i,d) \
	do { \
		ieee_double_shape_type gh_u; \
		gh_u.value = (d); \
		(i) = gh_u.parts.msw; \
	} while (0)

#define SET_HIGH_WORD(d,v) \
	do { \
		ieee_double_shape_type sh_u; \
		sh_u.value = (d); \
		sh_u.parts.msw = (v); \
		(d) = sh_u.value; \
	} while (0)

/* In order: two54, twom54, huge, tiny, then the tiny and huge that scalbn reads. */
static const double factors[] __attribute__((section(".rodata"))) = {
	1.80143985094819840000e+16, 5.55111512312578270212e-17, 1.0e+300, 1.0e-300, 1.0e-300, 1.0e+300
};

double scalbn(double x, int n)
{
	int k, hx, lx;
	double big, small;

	EXTRACT_WORDS(hx, lx, x);
	k = (hx & 0x7ff00000) >> 20;
	if (k == 0) {
		if ((lx | (hx & 0x7fffffff)) == 0)
			return x;
		/* Normalize a subnormal input before adjusting its exponent. */
		x *= 1.80143985094819840000e+16;
		GET_HIGH_WORD(hx, x);
		k = ((hx & 0x7ff00000) >> 20) - 54;
		if (n < -50000)
			return x * factors[4];
	}
	if (k == 0x7ff)
		return x + x;
	k = k + n;
	if (k > 0x7fe) {
		big = factors[5];
		return copysign(big, x) * big;
	}
	if (k > 0) {
		SET_HIGH_WORD(x, (hx & 0x800fffff) | (k << 20));
		return x;
	}
	if (k <= -54) {
		if (n > 50000) {
			big = factors[5];
			return copysign(big, x) * big;
		}
		small = factors[4];
		return copysign(small, x) * small;
	}
	/* Build a normal value, then scale it into the subnormal range. */
	k += 54;
	SET_HIGH_WORD(x, (hx & 0x800fffff) | (k << 20));
	return x * 5.55111512312578270212e-17;
}
