#include "../../../../../include/stdio.h"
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
	struct _reent *data;
} FILE;


int __sread(void *cookie, char *buf, int n)
{
	FILE *fp = cookie;
	int ret;

	ret = stdio_read_r(fp->data, fp->file, buf, n);
	if (ret >= 0)
		fp->offset += ret;
	else
		fp->flags &= ~0x1000;
	return ret;
}

int __swrite(void *cookie, const char *buf, int n)
{
	FILE *fp = cookie;

	if (fp->flags & 0x100)
		stdio_lseek_r(fp->data, fp->file, 0L, 2);
	fp->flags &= ~0x1000;
	return stdio_write_r(fp->data, fp->file, buf, n);
}

long __sseek(void *cookie, long offset, int whence)
{
	FILE *fp = cookie;
	long ret;

	ret = stdio_lseek_r(fp->data, fp->file, offset, whence);
	if (ret == -1L) {
		fp->flags &= ~0x1000;
	} else {
		fp->flags |= 0x1000;
		fp->offset = ret;
	}
	return ret;
}

int __sclose(void *cookie)
{
	FILE *fp = cookie;

	return stdio_close_r(fp->data, fp->file);
}
