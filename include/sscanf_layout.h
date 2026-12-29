#ifndef SSCANF_LAYOUT_H
#define SSCANF_LAYOUT_H

/**
 * Temporary read-only stream over a string, built by sscanf for __svfscanf.
 * @behavior A stack object of sscanf, valid only during that call. The input string is borrowed and not copied or
 * modified.
 */
typedef struct {
	/** Current read position in the string. */
	const char *p;
	/** Bytes left, initially the string length. */
	int r;
	/** Not set by sscanf. */
	int w;
	/** Set to 4, a read stream. */
	short flags;
	/** Not set by sscanf. */
	short file;
	/** Start of the input string. */
	const char *base;
	/** Input length. */
	int size;
	/** Line buffering size of a FILE; not set by sscanf. */
	int lbfsize;
	/** Stream function argument of a FILE; not set by sscanf. */
	void *cookie;
	/** Set to eofread, which returns 0 so that running out of string is end of file. */
	int (*read)(void *, char *, int);
	/** Write function; not set. */
	int (*write)(void *, const char *, int);
	/** Seek function; not set. */
	long (*seek)(void *, long, int);
	/** Close function; not set. */
	int (*close)(void *);
	/** Pushback buffer pointer (FILE ubase), initially null. */
	char *unget;
	/** Pushback buffer size; not set. */
	int ungetSize;
	/** Saved position during pushback; not set. */
	char *up;
	/** Saved read count during pushback; not set. */
	int ur;
	/** Small pushback buffer; not set. */
	unsigned char ubuf[3];
	/** One byte buffer; not set. */
	unsigned char nbuf[1];
	/** Line buffer pointer (FILE lbase), initially null. */
	char *line;
	/** Line buffer size; not set. */
	int lineSize;
	/** Block size; not set. */
	int blksize;
	/** File offset; not set. */
	int offset;
	/** Current reentrancy structure. */
	void *data;
} SscanfFILE;

extern void *sscanf_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));

#endif
