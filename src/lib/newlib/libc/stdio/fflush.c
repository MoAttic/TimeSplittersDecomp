struct _reent;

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
	char pad[44];
	struct _reent *data;
} FILE;

struct _reent {
	char pad[56];
	int sdidinit;
};

extern struct _reent *_impure_ptr __attribute__((section(".data")));
extern int _fwalk(struct _reent *r, int (*fn)(FILE *));
extern void __sinit(struct _reent *r);

int fflush(FILE *fp)
{
	unsigned char *p;
	int n, t;

	if (fp == 0)
		return _fwalk(_impure_ptr, fflush);
	if (fp->data == 0)
		fp->data = _impure_ptr;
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
