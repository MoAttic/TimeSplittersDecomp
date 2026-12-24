#include "../../../../../include/locale.h"
/* The locale functions record the category and locale in the Newlib 1.8.2
 * reentrancy structure, as _current_category and _current_locale.
 * The whole structure is defined by newlib_reent.h, field by field
 * as the Newlib 1.8.2 of the PS2 EE lays it out. */
#include "../../../../../include/newlib_reent.h"

#define CHAR_MAX 127

/**
 * Number and money formatting conventions of the only supported locale.
 * @behavior lconv is constant; localeconv MUST return its address. Members set to CHAR_MAX are unspecified in this locale.
 */
struct lconv {
	/** Separator between integer and fraction digits, ".". */
	char *decimal_point;
	/** Digit group separator; empty. */
	char *thousands_sep;
	/** Digit group sizes; empty. */
	char *grouping;
	/** International currency symbol; empty. */
	char *int_curr_symbol;
	/** Local currency symbol; empty. */
	char *currency_symbol;
	/** Money decimal separator; empty. */
	char *mon_decimal_point;
	/** Money group separator; empty. */
	char *mon_thousands_sep;
	/** Money group sizes; empty. */
	char *mon_grouping;
	/** Sign of a nonnegative money value; empty. */
	char *positive_sign;
	/** Sign of a negative money value; empty. */
	char *negative_sign;
	/** International fraction digits; unspecified. */
	char int_frac_digits;
	/** Local fraction digits; unspecified. */
	char frac_digits;
	/** Symbol before a nonnegative value; unspecified. */
	char p_cs_precedes;
	/** Space after the symbol of a nonnegative value; unspecified. */
	char p_sep_by_space;
	/** Symbol before a negative value; unspecified. */
	char n_cs_precedes;
	/** Space after the symbol of a negative value; unspecified. */
	char n_sep_by_space;
	/** Sign position of a nonnegative value; unspecified. */
	char p_sign_posn;
	/** Sign position of a negative value; unspecified. */
	char n_sign_posn;
};


/**
 * Selects a locale for a reentrancy structure.
 * @behavior MUST accept only "C" or the empty name and record it with the category; a null name only queries.
 * @hazard The name pointer is stored, not copied.
 * @param r reentrancy structure to update.
 * @param category locale category, stored without checking.
 * @param locale locale name, or null.
 * @return "C", or null for any other name.
 */
char *_setlocale_r(struct _reent *r, int category, const char *locale)
{
	if (locale) {
		if (strcmp(locale, locale_c) && strcmp(locale, locale_empty))
			return 0;
		r->_current_category = category;
		r->_current_locale = locale;
	}
	return locale_c;
}

/**
 * Returns the formatting conventions.
 * @behavior MUST return the constant table for every reentrancy structure.
 * @param r unused.
 * @return the "C" locale conventions.
 */
struct lconv *_localeconv_r(struct _reent *r)
{
	return &lconv;
}

/**
 * Selects a locale for the program.
 * @behavior MUST forward to _setlocale_r with the global reentrancy structure.
 * @param category locale category.
 * @param locale locale name, or null to query.
 * @return "C", or null for an unsupported name.
 */
char *setlocale(int category, const char *locale)
{
	return _setlocale_r(_impure_ptr, category, locale);
}

/**
 * Returns the formatting conventions of the program locale.
 * @behavior MUST forward to _localeconv_r with the global reentrancy structure.
 * @return the "C" locale conventions.
 */
struct lconv *localeconv(void)
{
	return _localeconv_r(_impure_ptr);
}

int __mb_cur_max __attribute__((section(".data"))) = 1;
static char lc_ctype[8] __attribute__((section(".data"))) = "C";
static char last_lc_ctype[8] __attribute__((section(".data"))) = "C";

/* us-2.0 keeps the locale strings in a second read only input section. */
#ifdef VERSION_US_2_0
#define LOCALE_STRINGS __attribute__((section(".rodata.p1")))
#else
#define LOCALE_STRINGS __attribute__((section(".rodata")))
#endif

static char decimal_point_text[8] LOCALE_STRINGS;

struct lconv lconv __attribute__((section(".rodata"))) = {
	decimal_point_text, locale_empty, locale_empty, locale_empty, locale_empty,
	locale_empty, locale_empty, locale_empty, locale_empty, locale_empty,
	CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX
};

char locale_empty[8] LOCALE_STRINGS = "";
static char decimal_point_text[8] LOCALE_STRINGS = ".";
char locale_c[8] LOCALE_STRINGS = "C";
