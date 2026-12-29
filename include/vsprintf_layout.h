#ifndef VSPRINTF_LAYOUT_H
#define VSPRINTF_LAYOUT_H

#include "newlib_layout.h"

/**
 * Stack stream that makes vfprintf write into a caller's string.
 * @behavior vsprintf builds it, runs vfprintf and terminates the string at p. It exists only for that call.
 * @hazard No output bound is applied (space is 0x7fffffff), so the destination MUST be large enough.
 */
typedef struct {
	/** Next byte to write. */
	char *p;
	/** Read count; not set. */
	int r;
	/** Write space left, set to 0x7fffffff. */
	int w;
	/** Stream flags, set to 0x208 (string write). */
	short flags;
	/** Descriptor number; not set. */
	short file;
	/** Start of the destination string. */
	char *base;
	/** Buffer size, set to 0x7fffffff. */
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
	/** Reentrancy structure pointer. */
	void *data;
} VsprintfFILE;

extern int *_impure_ptr __attribute__((section(".data")));

#endif
