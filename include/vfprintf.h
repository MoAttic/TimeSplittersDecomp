#ifndef VFPRINTF_H
#define VFPRINTF_H

#include "vfprintf_layout.h"

struct VfprintfReent;
struct uio;

int __sprint(VfprintfFILE *fp, struct uio *uio);
int __sbprintf(VfprintfFILE *fp, const char *format, char *args);
char *cvt(struct VfprintfReent *r, double value, int digits, int flags, char *sign, int *decimal, int format, int *length);
int exponent(char *start, int value, int marker);
extern int isinf(double), isnan(double);

#if (defined(OBJECT_0) && !defined(VERSION_US_1_1))
extern int vfiprintf(VfprintfFILE *fp, const char *format, char *args);
#endif
#if !((defined(OBJECT_0) && !defined(VERSION_US_1_1)))
extern int vfprintf(VfprintfFILE *fp, const char *format, char *args);
#endif
#endif
