#include "../../../../../include/libc_stdlib.h"
extern double strtod(const char *s, char **end);

double atof(const char *s)
{
	return strtod(s, 0);
}
