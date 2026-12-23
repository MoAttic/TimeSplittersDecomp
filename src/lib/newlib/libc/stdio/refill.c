struct RefillReent;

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
	long (*seek)(void *, long, int);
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
	struct RefillReent *data;
} FILE;

#include "../../../../../include/refill_layout.h"

extern struct RefillReent *_impure_ptr __attribute__((section(".data")));
extern void __sinit(struct RefillReent *r);
extern void _free_r(struct RefillReent *r, void *p);
extern void __smakebuf(FILE *fp);
extern int fflush(FILE *fp);
extern int _fwalk(struct RefillReent *r, int (*fn)(FILE *));

static int lflush(FILE *fp)
{
	return fflush(fp);
}

int __srefill(FILE *fp)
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
