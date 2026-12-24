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
	/** Line buffering size and cookie of a FILE; not set by sscanf. */
	char pad[8];
	/** Set to eofread, which returns 0 so that running out of string is end of file. */
	int (*read)(void *, char *, int);
	/** Write, seek and close callbacks of a FILE; not set. */
	char reserved[12];
	/** Pushback buffer pointer (FILE ubase), initially null. */
	char *unget;
	/** Other pushback state; not set by sscanf. */
	char unused[16];
	/** Line buffer pointer (FILE lbase), initially null. */
	char *line;
	/** Line buffer size, block size and offset of a FILE; not set. */
	char tail[12];
	/** Current reentrancy structure. */
	void *data;
} SscanfFILE;

extern void *sscanf_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));

#endif
