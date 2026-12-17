typedef struct {
	const char *p;
	int r;
	int w;
	short flags;
	short file;
	const char *base;
	int size;
	char pad[8];
	int (*read)(void *, char *, int);
	char reserved[12];
	char *unget;
	char unused[16];
	char *line;
	char tail[12];
	void *data;
} FILE;

extern void *_impure_ptr __attribute__((section(".data")));
extern unsigned int strlen(const char *s);
extern int __svfscanf(FILE *fp, const char *fmt, char *ap);

static int eofread(void *cookie, char *buf, int n)
{
	return 0;
}

int sscanf(const char *str, const char *fmt, ...)
{
	FILE f;
	char *ap;

	f.flags = 4;
	f.base = f.p = str;
	f.size = f.r = strlen(str);
	f.read = eofread;
	f.unget = 0;
	f.line = 0;
	f.data = _impure_ptr;
	ap = (char *)__builtin_next_arg(fmt) - 48;
	return __svfscanf(&f, fmt, ap);
}
