struct WsetupReent;

typedef struct {
	unsigned char *p;
	int r;
	int w;
	short flags;
	short file;
	unsigned char *base;
	int size;
	int lbfsize;
	void *cookie;
	int (*read)(void *, char *, int);
	int (*write)(void *, const char *, int);
	int (*seek)(void *, int, int);
	int (*close)(void *);
	unsigned char *ubase;
	int usize;
	unsigned char *up;
	int ur;
	unsigned char ubuf[3];
	unsigned char nbuf[1];
	unsigned char *lbase;
	int lsize;
	int blksize;
	int offset;
	struct WsetupReent *data;
} FILE;

#include "../../../../../include/wsetup_layout.h"

extern struct WsetupReent *_impure_ptr __attribute__((section(".data")));
extern void __sinit(struct WsetupReent *r);
extern void _free_r(struct WsetupReent *r, void *p);
extern void __smakebuf(FILE *fp);

int __swsetup(FILE *fp)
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
