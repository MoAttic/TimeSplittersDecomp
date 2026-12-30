struct MakebufReent;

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
	struct MakebufReent *data;
} FILE;

#include "../../../../../include/makebuf_layout.h"
#include "../../../../../include/glue_layout.h"
#include "../../../../../include/glue.h"
#include "../../../../../include/stdio.h"

#include "../../../../../include/libc_reent.h"
#include "../../../../../include/mallocr.h"
#include "../../../../../include/findfp.h"

void __smakebuf(FILE *fp)
{
	unsigned int size, couldbetty;
	char *p;
	struct stat st;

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
