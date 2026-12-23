#include "../../../../../include/locale.h"
struct _reent {
	char reserved[48];
	int category;
	const char *locale;
};
struct lconv;

extern struct _reent *_impure_ptr __attribute__((section(".data")));
extern struct lconv lconv;
extern char *_setlocale_r(struct _reent *r, int category, const char *locale);

extern int strcmp(const char *, const char *);

/* The locale strings follow lconv even when split into a second input section. */
extern char empty[] __asm__("locale_empty");
extern char c_locale[] __asm__("locale_c");
__asm__(".set locale_empty,lconv+48\n.set locale_c,lconv+64");

char *_setlocale_r(struct _reent *r, int category, const char *locale)
{
	if (locale) {
		if (strcmp(locale, c_locale) && strcmp(locale, empty))
			return 0;
		r->category = category;
		r->locale = locale;
	}
	return c_locale;
}

struct lconv *_localeconv_r(struct _reent *r)
{
	return &lconv;
}

char *setlocale(int category, const char *locale)
{
	return _setlocale_r(_impure_ptr, category, locale);
}

struct lconv *localeconv(void)
{
	return _localeconv_r(_impure_ptr);
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/newlib/libc/locale/locale.c.0/data.s\"");
__asm__(".include \"asm/data/lib/newlib/libc/locale/locale.c.0/rodata.s\"");
#ifdef VERSION_US_2_0
__asm__(".include \"asm/data/lib/newlib/libc/locale/locale.c.0/rodata.p1.s\"");
#endif
