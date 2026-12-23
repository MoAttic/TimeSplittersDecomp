#ifndef LOCALE_H
#define LOCALE_H

struct lconv;

char *setlocale(int category, const char *locale);
struct lconv *localeconv(void);

#endif
