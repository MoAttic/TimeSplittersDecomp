struct FflushReent;

#include "../../../../../include/fflush_layout.h"
#include "../../../../../include/libc_stdio.h"


#include "../../../../../include/menu.h"
#include "../../../../../include/findfp.h"

int fflush(FILE *fp)
{
	unsigned char *p;
	int n, t;

	if (fp == 0)
		return _fwalk(fflush_impure_ptr, fflush);
	if (fp->data == 0)
		fp->data = fflush_impure_ptr;
	if (!fp->data->sdidinit)
		__sinit(fp->data);
	t = fp->flags;
	if ((t & 0x8) == 0)
		return 0;
	if ((p = fp->base) == 0)
		return 0;
	n = fp->p - p;
	fp->p = p;
	fp->w = t & 0x3 ? 0 : fp->size;
	while (n > 0) {
		t = (*fp->write)(fp->cookie, (char *)p, n);
		if (t <= 0) {
			fp->flags |= 0x40;
			return -1;
		}
		p += t;
		n -= t;
	}
	return 0;
}
