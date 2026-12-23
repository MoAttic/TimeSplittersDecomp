#ifndef LIBM_COMMON_H
#define LIBM_COMMON_H

double copysign(double x, double y);
int finite(double x);
double rint(double x);
double scalbn(double x, int n);
float copysignf(float x, float y);
int finitef(float x);
float scalbnf(float x, int n);

#endif
