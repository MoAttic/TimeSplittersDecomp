#include "../../../../../include/libc_stdlib.h"
int _mbtowc_r(void *reent, int *out, const char *s, unsigned int n, int *state)
{
	int temp;

	if (!out)
		out = &temp;
	if (s) {
		if (!n)
			return -1;
	} else
		return 0;
	*out = (unsigned char)*s;
	return (unsigned char)*s != 0;
}
