#ifndef FP_BIT_H
#define FP_BIT_H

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

typedef struct {
	unsigned int category;
	int sign;
	int exponent;
	unsigned int fraction;
} fpBitParts;

extern float __pack_f(fpBitParts *value);
extern void __unpack_f(const float *value, fpBitParts *out);
extern int __fpcmp_parts_f(fpBitParts *left, fpBitParts *right);
extern double fpBit__make_dp(unsigned int category, int sign, int exponent, unsigned long long fraction) __asm__("__make_dp");

#endif
