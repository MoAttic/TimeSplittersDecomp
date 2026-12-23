#include "../../../../../include/s_matherr.h"
struct exception {
	int type;
	char *name;
	double param1;
	double param2;
	double retval;
};

int matherr(struct exception *x)
{
	int n = 0;

	if (x->param1 != x->param1)
		return 0;
	return n;
}
