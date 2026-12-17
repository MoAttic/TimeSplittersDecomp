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

struct _reent {
	char pad[60];
	void (*cleanup)(struct _reent *);
};

extern int _fstat_r(struct _reent *r, int fd, void *st);
extern void *_malloc_r(struct _reent *r, unsigned int n);
extern int isatty(int fd);
extern long __sseek(void *cookie, long off, int whence);
extern void _cleanup_r(struct _reent *r);

void __smakebuf(FILE *fp)
{
	unsigned int size, couldbetty;
	char *p;
	struct {
		int dev;
		int mode;
		char pad[104];
	} st;

	if (fp->flags & 0x2) {
		fp->base = fp->p = fp->nbuf;
		fp->size = 1;
		return;
	}
	if (fp->file < 0 || _fstat_r(fp->data, fp->file, &st) < 0) {
		couldbetty = 0;
		size = 1024;
		fp->flags |= 0x800;
	} else {
		couldbetty = (st.mode & 0xf000) == 0x2000;
		size = 1024;
		if ((st.mode & 0xf000) == 0x8000 && fp->seek == __sseek) {
			fp->flags |= 0x400;
			fp->blksize = size;
		} else {
			fp->flags |= 0x800;
		}
	}
	if ((p = _malloc_r(fp->data, size)) == 0) {
		fp->flags |= 0x2;
		fp->base = fp->p = fp->nbuf;
		fp->size = 1;
	} else {
		fp->data->cleanup = _cleanup_r;
		fp->flags |= 0x80;
		fp->base = fp->p = (unsigned char *)p;
		fp->size = size;
		if (couldbetty && isatty(fp->file))
			fp->flags |= 0x1;
	}
}
