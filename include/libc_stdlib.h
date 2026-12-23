#ifndef LIBC_STDLIB_H
#define LIBC_STDLIB_H

void abort(void);
double atof(const char *s);
int atoi(const char *s);
int _mbtowc_r(void *reent, int *out, const char *s, unsigned int n, int *state);
long strtol(const char *s, char **end, int base);
unsigned long strtoul(const char *s, char **end, int base);
struct _reent;

extern const unsigned char _ctype_[];
long _strtol_r(struct _reent *reent, const char *s, char **end, int base);
unsigned long _strtoul_r(struct _reent *reent, const char *s, char **end, int base);

typedef struct {
	unsigned char *_p;
	int _r, _w;
	short _flags, _file;
	unsigned char *_base;
} vfscanfFILE;

struct _reent;
extern unsigned int vfscanfFread(void *, unsigned int, unsigned int, vfscanfFILE *) __asm__("fread");
extern int vfscanfUngetc(int, vfscanfFILE *) __asm__("ungetc");
extern int vfscanf__srefill(vfscanfFILE *) __asm__("__srefill");
extern struct _reent *strtol_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));
extern struct _reent *strtoul_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));

#endif
