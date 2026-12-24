#ifndef FP_BIT_H
#define FP_BIT_H
#include "dp_bit.h"

float fpadd(float x, float y);
float fpsub(float x, float y);
float fpmul(float x, float y);
float fpdiv(float x, float y);
int fpcmp(float x, float y);
float sitofp(int value);
int fptosi(float value);
unsigned int fptoui(float value);
float __negsf2(float x);
float __make_fp(unsigned int category, int sign, int exponent, unsigned int fraction);
double fptodp(float x);

/**
 * Unpacked single precision value used by the software floating point routines.
 * @behavior Callers build it on the stack, fill it with __unpack_f or by hand, do arithmetic on the parts and repack
 * with __pack_f. The multiply, divide and add helpers MAY modify an operand in place and return a pointer to it, to the
 * result, or to the shared static not_number.
 * @note __unpack_f leaves some members unset: exponent is written only for finite nonzero values, and fraction only for
 * finite nonzero and NaN values.
 * @hazard A returned pointer MAY alias an input operand, so it MUST NOT outlive the operands.
 */
typedef struct {
	/**
	 * Value class: 0 or 1 for NaN (1 when fraction bit 0x100000 is set), 2 for zero, 3 for a finite number, 4 for
	 * infinity. Denormal inputs unpack as zero.
	 */
	unsigned int category;
	/** 1 for negative, 0 for positive. */
	int sign;
	/** Unbiased binary exponent; meaningful for category 3. */
	int exponent;
	/** For category 3, the mantissa with its leading one at bit 30. For NaN, the raw 23 bit payload. */
	unsigned int fraction;
} fpBitParts;

extern float __pack_f(fpBitParts *value);
extern void __unpack_f(const float *value, fpBitParts *out);
extern int __fpcmp_parts_f(fpBitParts *left, fpBitParts *right);

#endif
