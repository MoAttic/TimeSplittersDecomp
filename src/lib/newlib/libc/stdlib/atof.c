#include "../../../../../include/libc_stdlib.h"
#include "../../../../../include/strtod.h"

double atof(const char *s)
{
	return strtod(s, 0);
}
