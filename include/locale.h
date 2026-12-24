#ifndef LOCALE_H
#define LOCALE_H

struct lconv;

char *setlocale(int category, const char *locale);
struct lconv *localeconv(void);
struct _reent;

extern struct lconv lconv;
char *_setlocale_r(struct _reent *r, int category, const char *locale);

extern char locale_empty[];
extern char locale_c[];

struct _reent;
extern struct _reent *_impure_ptr __attribute__((section(".data")));

#endif
