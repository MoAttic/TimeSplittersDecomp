#ifndef LOCALE_H
#define LOCALE_H

struct lconv;

char *setlocale(int category, const char *locale);
struct lconv *localeconv(void);
struct _reent;

extern struct lconv lconv;
char *_setlocale_r(struct _reent *r, int category, const char *locale);

extern char empty[] __asm__("locale_empty");
extern char c_locale[] __asm__("locale_c");

struct _reent;
extern struct _reent *locale_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));

#endif
