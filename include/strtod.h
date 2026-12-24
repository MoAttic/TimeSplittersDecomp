#ifndef STRTOD_H
#define STRTOD_H

struct _reent;

double _strtod_r(struct _reent *ptr, const char *s00, char **se);
double strtod(const char *s, char **end);
float strtodf(const char *s, char **end);

struct _reent;
extern struct _reent *_impure_ptr __attribute__((section(".data")));

#endif
