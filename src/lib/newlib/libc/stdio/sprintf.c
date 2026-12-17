typedef char *va_list;

typedef struct {
	char *p;
	int r;
	int w;
	short flags;
	short file;
	char *base;
	int size;
	char pad[60];
	void *data;
} FILE;

extern int *_impure_ptr __attribute__((section(".data")));
extern int vfprintf(FILE *fp, const char *fmt, va_list ap);

int _sprintf_r(int *reent, char *str, const char *fmt, ...)
{
	int ret;
	va_list ap;
	FILE f;

	f.flags = 0x208;
	f.p = str;
	f.base = str;
	f.w = 0x7fffffff;
	f.size = 0x7fffffff;
	f.data = reent;
	ap = (char *)__builtin_next_arg(fmt) - 40;
	ret = vfprintf(&f, fmt, ap);
	*f.p = 0;
	return ret;
}

int sprintf(char *str, const char *fmt, ...)
{
	int ret;
	va_list ap;
	FILE f;

	f.flags = 0x208;
	f.p = str;
	f.base = str;
	f.w = 0x7fffffff;
	f.size = 0x7fffffff;
	f.data = _impure_ptr;
	ap = (char *)__builtin_next_arg(fmt) - 48;
	ret = vfprintf(&f, fmt, ap);
	*f.p = 0;
	return ret;
}
