struct RefillReent;


#include "../../../../../include/refill_layout.h"

#include "../../../../../include/findfp.h"
#include "../../../../../include/mallocr.h"
#include "../../../../../include/menu.h"
int fflush(refillFILE *fp);
void __smakebuf(refillFILE *fp);

static int lflush(refillFILE *fp)
{
	return fflush(fp);
}

int __srefill(refillFILE *fp)
{
	if (fp->data == 0)
		fp->data = _impure_ptr;
	if (!fp->data->sdidinit)
		__sinit(fp->data);
	fp->r = 0;
	if (fp->flags & 0x20)
		return -1;
	if ((fp->flags & 0x4) == 0) {
		if ((fp->flags & 0x10) == 0)
			return -1;
		if (fp->flags & 0x8) {
			if (fflush(fp))
				return -1;
			fp->flags &= ~0x8;
			fp->w = 0;
			fp->lbfsize = 0;
		}
		fp->flags |= 0x4;
	} else {
		if (fp->ubase != 0) {
			if (fp->ubase != fp->ubuf)
				_free_r(fp->data, fp->ubase);
			fp->ubase = 0;
			if ((fp->r = fp->ur) != 0) {
				fp->p = fp->up;
				return 0;
			}
		}
	}
	if (fp->base == 0)
		__smakebuf(fp);
	if (fp->flags & (0x1 | 0x2))
		_fwalk(fp->data, lflush);
	fp->p = fp->base;
	fp->r = (*fp->read)(fp->cookie, (char *)fp->p, fp->size);
	fp->flags &= ~0x2000;
	if (fp->r <= 0) {
		if (fp->r == 0) {
			fp->flags |= 0x20;
		} else {
			fp->r = 0;
			fp->flags |= 0x40;
		}
		return -1;
	}
	return 0;
}
