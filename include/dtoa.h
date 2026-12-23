#ifndef DTOA_H
#define DTOA_H

struct DtoaBigint;
struct DtoaReent;

int quorem(struct DtoaBigint *b, struct DtoaBigint *s);
char *_dtoa_r(struct DtoaReent *ptr, double _d, int mode, int ndigits, int *decpt, int *sign, char **rve);
extern const double __mprec_tens[];
extern const double __mprec_bigtens[];

#endif
