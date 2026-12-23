#ifndef LIBC_STDLIB_H
#define LIBC_STDLIB_H

void abort(void);
double atof(const char *s);
int atoi(const char *s);
int _mbtowc_r(void *reent, int *out, const char *s, unsigned int n, int *state);
long strtol(const char *s, char **end, int base);
unsigned long strtoul(const char *s, char **end, int base);

#endif
