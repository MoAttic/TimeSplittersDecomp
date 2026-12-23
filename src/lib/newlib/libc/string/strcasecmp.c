#include "../../../../../include/libc_string.h"
extern const unsigned char _ctype_[];

static inline int lower(int c)
{
	return ((_ctype_ + 1)[c] & 1) ? c + 32 : c;
}

int strcasecmp(const char *a, const char *b)
{
	while (*a && lower(*a) == lower(*b)) {
		a++;
		b++;
	}
	return lower((unsigned char)*a) - lower((unsigned char)*b);
}
