struct WsetupReent;


#include "../../../../../include/wsetup_layout.h"

#include "../../../../../include/findfp.h"
#include "../../../../../include/mallocr.h"
void __smakebuf(wsetupFILE *fp);

int __swsetup(wsetupFILE *fp)
{
	if (fp->data == 0)
		fp->data = _impure_ptr;
	if (!fp->data->sdidinit)
		__sinit(fp->data);
	if ((fp->flags & 0x8) == 0) {
		if ((fp->flags & 0x10) == 0)
			return -1;
		if (fp->flags & 0x4) {
			if (fp->ubase != 0) {
				if (fp->ubase != fp->ubuf)
					_free_r(fp->data, fp->ubase);
				fp->ubase = 0;
			}
			fp->flags &= ~(0x4 | 0x20);
			fp->r = 0;
			fp->p = fp->base;
		}
		fp->flags |= 0x8;
	}
	if (fp->base == 0)
		__smakebuf(fp);
	if (fp->flags & 0x1) {
		fp->w = 0;
		fp->lbfsize = -fp->size;
	} else {
		fp->w = fp->flags & 0x2 ? 0 : fp->size;
	}
	return 0;
}
