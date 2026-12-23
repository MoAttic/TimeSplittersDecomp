#ifndef LIBM_MATH_H
#define LIBM_MATH_H

double __ieee754_atan2(double input, double x);
double __ieee754_pow(double x, double y);
double __ieee754_sqrt(double input);
float __ieee754_acosf(float x);
float __ieee754_asinf(float x);
float __ieee754_atan2f(float input, float x);
float __ieee754_powf(float x, float y);
int __ieee754_rem_pio2f(float x, float *out);
float __ieee754_sqrtf(float x);
float __kernel_cosf(float x, float tail);
int __kernel_rem_pio2f(float *x, float *y, int e0, int nx, int prec, const int *digits);
float __kernel_sinf(float x, float tail, int reduced);
float __kernel_tanf(float x, float tail, int mode);
double atan(double x);
double fabs(double x);
double floor(double x);
int isinf(double x);
int isnan(double x);
float atanf(float x);
float cosf(float x);
float fabsf(float x);
float floorf(float x);
int isnanf(float x);
float sinf(float x);
float tanf(float x);
double atan2(double y, double x);
double pow(double x, double y);
double sqrt(double x);
float acosf(float x);
float asinf(float x);
float atan2f(float y, float x);
float powf(float x, float y);
float sqrtf(float x);
extern const int npio2_hw[], two_over_pi[];
extern const int init_jk[];
extern const float PIo2[];
extern const float T[];

extern double absolute(double x) __asm__("fabs");
extern float efAsinAbsolute(float x) __asm__("fabsf");
extern float efAtan2Absolute(float x) __asm__("fabsf");
extern float efRemPio2Absolute(float) __asm__("fabsf");
extern float integral(float) __asm__("floorf");
extern float kfTanAbsolute(float x) __asm__("fabsf");
extern double sAtanAbsolute(double x) __asm__("fabs");
extern float sfAtanAbsolute(float x) __asm__("fabsf");
extern const int __fdlib_version __attribute__((section(".rodata")));
extern const int wPow__fdlib_version __asm__("__fdlib_version") __attribute__((section(".rodata")));
extern const double wPow__infinity __asm__("__infinity") __attribute__((section(".rodata")));
extern const int wSqrt__fdlib_version __asm__("__fdlib_version") __attribute__((section(".rodata")));
extern const int wfAcos__fdlib_version __asm__("__fdlib_version") __attribute__((section(".rodata")));
extern float wfAcosAbsolute(float x) __asm__("fabsf");
extern const int wfAsin__fdlib_version __asm__("__fdlib_version") __attribute__((section(".rodata")));
extern float wfAsinAbsolute(float x) __asm__("fabsf");
extern const int wfAtan2__fdlib_version __asm__("__fdlib_version") __attribute__((section(".rodata")));
extern const int wfPow__fdlib_version __asm__("__fdlib_version") __attribute__((section(".rodata")));
extern const double wfPow__infinity __asm__("__infinity") __attribute__((section(".rodata")));
extern const int wfSqrt__fdlib_version __asm__("__fdlib_version") __attribute__((section(".rodata")));

#endif
