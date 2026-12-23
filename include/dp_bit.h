#ifndef DP_BIT_H
#define DP_BIT_H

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

#endif
