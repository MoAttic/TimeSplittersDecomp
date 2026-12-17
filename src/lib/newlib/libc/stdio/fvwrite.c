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

struct iovec {
	const char *base;
	unsigned int length;
};

struct uio {
	struct iovec *iov;
	int count;
	int residual;
};

extern int __swsetup(FILE *fp);
extern int fflush(FILE *fp);
extern void *memmove(void *dst, const void *src, unsigned int size);
extern void *memchr(const void *src, int c, unsigned int size);

int __sfvwrite(FILE *fp, struct uio *uio)
{
	struct iovec *iov;
	const char *p, *newline;
	unsigned int len;
	int written, amount, scanned, line;

	if (!(len = uio->residual))
		return 0;
	if ((!(fp->flags & 8) || !fp->base) && __swsetup(fp))
		return -1;
	iov = uio->iov;
	len = 0;
	if (fp->flags & 2) {
		do {
			while (!len) {
				p = iov->base;
				len = iov++->length;
			}
			written = fp->write(fp->cookie, p, len > 1024 ? 1024 : len);
			if (written <= 0)
				goto error;
			p += written;
			len -= written;
		} while ((uio->residual -= written) != 0);
	} else if (!(fp->flags & 1)) {
		do {
			while (!len) {
				p = iov->base;
				len = iov++->length;
			}
			written = fp->w;
			if (fp->flags & 0x200) {
				if (len < written)
					written = len;
				memmove(fp->p, p, written);
				fp->w -= written;
				fp->p += written;
				written = len;
			} else if (fp->p > fp->base && len > written) {
				memmove(fp->p, p, written);
				fp->p += written;
				if (fflush(fp))
					goto error;
			} else if (len >= (written = fp->size)) {
				written = fp->write(fp->cookie, p, written);
				if (written <= 0)
					goto error;
			} else {
				written = len;
				memmove(fp->p, p, written);
				fp->w -= written;
				fp->p += written;
			}
			p += written;
			len -= written;
		} while ((uio->residual -= written) != 0);
	} else {
		scanned = 0;
		do {
			while (!len) {
				scanned = 0;
				p = iov->base;
				len = iov++->length;
			}
			if (!scanned) {
				newline = memchr(p, '\n', len);
				line = newline ? newline + 1 - p : len + 1;
				scanned = 1;
			}
			amount = len < line ? len : line;
			written = fp->w + fp->size;
			if (fp->p > fp->base && amount > written) {
				memmove(fp->p, p, written);
				fp->p += written;
				if (fflush(fp))
					goto error;
			} else if (amount >= fp->size) {
				written = fp->write(fp->cookie, p, fp->size);
				if (written <= 0)
					goto error;
			} else {
				written = amount;
				memmove(fp->p, p, written);
				fp->w -= written;
				fp->p += written;
			}
			if (!(line -= written)) {
				if (fflush(fp))
					goto error;
				scanned = 0;
			}
			p += written;
			len -= written;
		} while ((uio->residual -= written) != 0);
	}
	return 0;
error:
	fp->flags |= 0x40;
	return -1;
}

__asm__(".text\n.align 3");
