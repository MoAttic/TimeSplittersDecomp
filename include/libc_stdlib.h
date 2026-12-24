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

/**
 * Leading fields of a newlib FILE, the only part of the stream that the input formatter reads directly.
 * @behavior __svfscanf takes the stream through this view and passes it on to __srefill, ungetc and fread. The stream
 * is owned by the C library and the fields MUST stay at the FILE offsets.
 */
typedef struct {
	/** Next unread byte in the stream buffer; advanced as input is consumed. */
	unsigned char *_p;
	/**
	 * Unread bytes left in the buffer; refilled with __srefill when it drops to 0. _w, declared with it, is not used by
	 * the formatter.
	 */
	int _r, _w;
	/** Stream flags of the FILE; neither this nor _file is accessed by the formatter. */
	short _flags, _file;
	/** Buffer start of the FILE; not accessed by the formatter. */
	unsigned char *_base;
} vfscanfFILE;

struct _reent;
extern struct _reent *_impure_ptr __attribute__((section(".data")));
extern struct _reent *_impure_ptr __attribute__((section(".data")));

#endif
