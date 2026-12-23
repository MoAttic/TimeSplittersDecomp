#include "../../../../../include/locale.h"
/* The locale functions record the category and locale in the Newlib 1.8.2
 * reentrancy structure, as _current_category and _current_locale.
 * The whole structure is defined by newlib_reent.h, field by field
 * as the Newlib 1.8.2 of the PS2 EE lays it out. */
#include "../../../../../include/newlib_reent.h"
struct lconv;


#include "../../../../../include/mm_files.h"

/* The locale strings follow lconv even when split into a second input section. */
__asm__(".set locale_empty,lconv+48\n.set locale_c,lconv+64");

char *_setlocale_r(struct _reent *r, int category, const char *locale)
{
	if (locale) {
		if (strcmp(locale, c_locale) && strcmp(locale, empty))
			return 0;
		r->_current_category = category;
		r->_current_locale = locale;
	}
	return c_locale;
}

struct lconv *_localeconv_r(struct _reent *r)
{
	return &lconv;
}

char *setlocale(int category, const char *locale)
{
	return _setlocale_r(locale_impure_ptr, category, locale);
}

struct lconv *localeconv(void)
{
	return _localeconv_r(locale_impure_ptr);
}

__asm__(".include \"asm/data/lib/newlib/libc/locale/locale.c.0/data.s\"");
__asm__(".include \"asm/data/lib/newlib/libc/locale/locale.c.0/rodata.s\"");
#ifdef VERSION_US_2_0
__asm__(".include \"asm/data/lib/newlib/libc/locale/locale.c.0/rodata.p1.s\"");
#endif
