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

int vsprintf(char *str, const char *fmt, va_list ap)
{
	int ret;
	FILE f;

	f.flags = 0x208;
	f.p = str;
	f.base = str;
	f.w = 0x7fffffff;
	f.size = 0x7fffffff;
	f.data = _impure_ptr;
	ret = vfprintf(&f, fmt, ap);
	*f.p = 0;
	return ret;
}

/* The program pads the end of the unit to eight bytes. */
__asm__(".text\n.align 3");
