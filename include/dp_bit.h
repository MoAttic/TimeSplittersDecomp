#ifndef DP_BIT_H
#define DP_BIT_H

#include "dp_bit_layout.h"

parts *_fpadd_parts(parts *a, parts *b, parts *result);
double dpadd(double x, double y);
double dpsub(double x, double y);
double dpmul(double x, double y);
double dpdiv(double x, double y);
int dpcmp(double x, double y);
double litodp(int value);
int dptoli(double value);
unsigned int dptoul(double value);
double __negdf2(double x);
double __make_dp(unsigned int category, int sign, int exponent, unsigned long long fraction);
float dptofp(double x);

extern double __pack_d(parts *value);
extern void __unpack_d(const double *value, parts *out);
extern int __fpcmp_parts_d(parts *left, parts *right);

#endif
