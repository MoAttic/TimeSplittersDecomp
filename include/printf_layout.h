#ifndef PRINTF_LAYOUT_H
#define PRINTF_LAYOUT_H

#include "newlib_layout.h"

/**
 * The printf front end's view of a stdio stream, exposing only its owning reentrancy pointer.
 * @behavior printf stores _impure_ptr into the standard output stream before calling vfprintf; _printf_r only passes
 * the stream on. The stream is owned by the C library.
 */
typedef struct {
	/** Current position in the buffer. */
	unsigned char *p;
	/** Unread bytes left for reading. */
	int r;
	/** Free space left for writing. */
	int w;
	/** Stream state bits. */
	short flags;
	/** File descriptor. */
	short file;
	/** Start of the stream buffer. */
	unsigned char *base;
	/** Buffer size in bytes. */
	int size;
	/** Negated buffer size of a line buffered stream. */
	int lbfsize;
	/** Argument of the stream functions. */
	void *cookie;
	/** Read function. */
	int (*read)(void *, char *, int);
	/** Write function. */
	int (*write)(void *, const char *, int);
	/** Members from _seek to _offset. */
	struct __sFILE_tail tail;
	/** Reentrancy structure of the stream. */
	void *data;
} PrintfFILE;

typedef char *va_list;

struct _reent;
extern struct _reent *_impure_ptr __attribute__((section(".data")));

#endif
