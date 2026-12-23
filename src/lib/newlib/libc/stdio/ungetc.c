struct UngetcReent;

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
	struct UngetcReent *data;
} FILE;

#include "../../../../../include/ungetc_layout.h"

extern struct UngetcReent *_impure_ptr __attribute__((section(".data")));
extern void __sinit(struct UngetcReent *r);
extern void *_malloc_r(struct UngetcReent *r, unsigned int n);
extern void *_realloc_r(struct UngetcReent *r, void *p, unsigned int n);
extern void *memcpy(void *dst, const void *src, unsigned long n);
extern int fflush(FILE *fp);

int __submore(FILE *fp)
{
	int i;
	unsigned char *p;

	if (fp->ubase == fp->ubuf) {
		p = (unsigned char *)_malloc_r(fp->data, 1024);
		if (p == 0)
			return -1;
		fp->ubase = p;
		fp->usize = 1024;
		p += 1024 - sizeof(fp->ubuf);
		for (i = sizeof(fp->ubuf); --i >= 0;)
			p[i] = fp->ubuf[i];
		fp->p = p;
		return 0;
	}
	i = fp->usize;
	p = (unsigned char *)_realloc_r(fp->data, (void *)fp->ubase, i << 1);
	if (p == 0)
		return -1;
	memcpy((void *)(p + i), (void *)p, (unsigned long)i);
	fp->p = p + i;
	fp->ubase = p;
	fp->usize = i << 1;
	return 0;
}

int ungetc(int c, FILE *fp)
{
	if (c == -1)
		return -1;
	if (fp->data == 0)
		fp->data = _impure_ptr;
	if (!fp->data->sdidinit)
		__sinit(fp->data);
	fp->flags &= ~0x20;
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
	}
	c = (unsigned char)c;
	if (fp->ubase != 0) {
		if (fp->r >= fp->usize && __submore(fp))
			return -1;
		*--fp->p = c;
		fp->r++;
		return c;
	}
	if (fp->base != 0 && fp->p > fp->base && fp->p[-1] == c) {
		fp->p--;
		fp->r++;
		return c;
	}
	fp->ur = fp->r;
	fp->up = fp->p;
	fp->ubase = fp->ubuf;
	fp->usize = sizeof(fp->ubuf);
	fp->ubuf[sizeof(fp->ubuf) - 1] = c;
	fp->p = &fp->ubuf[sizeof(fp->ubuf) - 1];
	fp->r = 1;
	return c;
}
