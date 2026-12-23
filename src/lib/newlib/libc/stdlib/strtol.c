#include "../../../../../include/libc_stdlib.h"
struct _reent { int error; };
extern const unsigned char _ctype_[];
extern struct _reent *_impure_ptr __attribute__((section(".data")));
extern long _strtol_r(struct _reent *reent, const char *s, char **end, int base);

long _strtol_r(struct _reent *r, const char *text, char **end, int base)
{
	const char *s = text;
	unsigned long value, limit;
	int c, negative = 0, any, last;

	do {
		c = *s++;
	} while ((_ctype_ + 1)[c] & 8);
	if (c == '-') {
		negative = 1;
		c = *s++;
	} else if (c == '+')
		c = *s++;
	if ((!base || base == 16) && c == '0' && (*s == 'x' || *s == 'X')) {
		c = s[1];
		s += 2;
		base = 16;
	}
	if (!base)
		base = c == '0' ? 8 : 10;
	limit = negative ? 1UL << 63 : ~0UL >> 1;
	last = limit % base;
	limit /= base;
	for (value = 0, any = 0; ; c = *s++) {
		if ((_ctype_ + 1)[c] & 4)
			c -= '0';
		else if ((_ctype_ + 1)[c] & 3)
			c -= ((_ctype_ + 1)[c] & 1) ? 'A' - 10 : 'a' - 10;
		else
			break;
		if (c >= base)
			break;
		if (any < 0 || value > limit || (value == limit && c > last))
			any = -1;
		else {
			any = 1;
			value *= base;
			value += c;
		}
	}
	if (any < 0) {
		value = negative ? 1UL << 63 : ~0UL >> 1;
		r->error = 34;
	} else if (negative)
		value = -value;
	if (end)
		*end = (char *)(any ? s - 1 : text);
	return value;
}

long strtol(const char *s, char **end, int base)
{
	return _strtol_r(_impure_ptr, s, end, base);
}

__asm__(".text\n.align 3");
