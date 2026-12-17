typedef struct {
	unsigned char *p;
	int r;
} FILE;

extern void *memcpy(void *dst, const void *src, unsigned int n);
extern int __srefill(FILE *fp);

unsigned int fread(void *buf, unsigned int size, unsigned int count, FILE *fp)
{
	unsigned int resid;
	char *p;
	int r;
	unsigned int total;

	if ((resid = count * size) == 0)
		return 0;
	if (fp->r < 0)
		fp->r = 0;
	total = resid;
	p = buf;
	while (resid > (r = fp->r)) {
		memcpy((void *)p, (void *)fp->p, (unsigned int)r);
		fp->p += r;
		p += r;
		resid -= r;
		if (__srefill(fp))
			return (total - resid) / size;
	}
	memcpy((void *)p, (void *)fp->p, resid);
	fp->r -= resid;
	fp->p += resid;
	return count;
}
