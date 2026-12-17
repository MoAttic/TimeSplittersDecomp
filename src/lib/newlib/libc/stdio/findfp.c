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
	struct _reent *data;
} FILE;

struct glue {
	struct glue *next;
	int niobs;
	FILE *iobs;
};

struct _reent {
	int err;
	char pad[52];
	int sdidinit;
	void (*cleanup)(struct _reent *);
	char pad2[408];
	struct glue sglue;
	FILE sf[3];
};

extern struct _reent *_impure_ptr __attribute__((section(".data")));
extern int __sread(void *cookie, char *buf, int n);
extern int __swrite(void *cookie, const char *buf, int n);
extern long __sseek(void *cookie, long off, int whence);
extern int __sclose(void *cookie);
extern void __sinit(struct _reent *r);
extern void *_malloc_r(struct _reent *r, unsigned int n);
extern void *memset(void *p, int c, unsigned long n);
extern int fflush(FILE *fp);
extern int _fwalk(struct _reent *r, int (*fn)(FILE *));

void std(FILE *ptr, int flags, int file, struct _reent *data)
{
	ptr->data = data;
	ptr->flags = flags;
	ptr->file = file;
	ptr->read = __sread;
	ptr->write = __swrite;
	ptr->seek = __sseek;
	ptr->close = __sclose;
	ptr->r = 0;
	ptr->w = 0;
	ptr->base = 0;
	ptr->lbfsize = 0;
	ptr->cookie = ptr;
	ptr->p = 0;
}

struct glue *__sfmoreglue(struct _reent *d, int n)
{
	struct glue *g;
	FILE *p;
	int size = n * sizeof(FILE);

	g = (struct glue *)_malloc_r(d, sizeof(struct glue) + size);
	if (g == 0)
		return 0;
	p = (FILE *)(g + 1);
	g->next = 0;
	g->niobs = n;
	g->iobs = p;
	memset(p, 0, size);
	return g;
}

FILE *__sfp(struct _reent *d)
{
	FILE *fp;
	int n;
	struct glue *g;

	if (d->sdidinit == 0)
		__sinit(d);
	for (g = &d->sglue;; g = g->next) {
		for (fp = g->iobs, n = g->niobs; --n >= 0; fp++)
			if (fp->flags == 0)
				goto found;
		if (g->next == 0 && (g->next = __sfmoreglue(d, 4)) == 0)
			break;
	}
	d->err = 12;
	return 0;
found:
	fp->flags = 1;
	fp->file = -1;
	fp->data = d;
	fp->p = 0;
	fp->w = 0;
	fp->r = 0;
	fp->base = 0;
	fp->size = 0;
	fp->lbfsize = 0;
	fp->ubase = 0;
	fp->usize = 0;
	fp->lbase = 0;
	fp->lsize = 0;
	return fp;
}

void _cleanup_r(struct _reent *d)
{
	_fwalk(d, fflush);
}

void _cleanup(void)
{
	_cleanup_r(_impure_ptr);
}

void __sinit(struct _reent *s)
{
	s->cleanup = _cleanup_r;
	s->sdidinit = 1;
	std(&s->sf[0], 4, 0, s);
	std(&s->sf[1], 9, 1, s);
	std(&s->sf[2], 10, 2, s);
	s->sglue.next = 0;
	s->sglue.niobs = 3;
	s->sglue.iobs = &s->sf[0];
}
