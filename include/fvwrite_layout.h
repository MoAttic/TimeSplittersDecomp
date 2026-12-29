#ifndef FVWRITE_LAYOUT_H
#define FVWRITE_LAYOUT_H

#include "newlib_layout.h"

/**
 * View of the newlib stdio stream object as the buffered vector write routine uses it.
 * @behavior __sfvwrite receives a caller-owned stream, usually the FILE behind vfprintf, and updates its buffer
 * position and error flag. The layout MUST match the library stream object.
 */
typedef struct {
	/** Next free position in the stream buffer. */
	unsigned char *p;
	/** Not accessed by __sfvwrite. */
	int r;
	/** Space left for writing in the buffer. */
	int w;
	/** Stream flags: 1 line buffered, 2 unbuffered, 8 writing, 0x40 error, 0x200 writes into a string. */
	short flags;
	/** Not accessed by __sfvwrite. */
	short file;
	/** Start of the buffer; null makes __sfvwrite call __swsetup first. */
	unsigned char *base;
	/** Buffer size in bytes. */
	int size;
	/** Not accessed by __sfvwrite. */
	int lbfsize;
	/** Opaque argument passed to write. */
	void *cookie;
	/** Read callback; not called by __sfvwrite. */
	int (*read)(void *, char *, int);
	/** Write callback; a result of 0 or less sets the error flag. */
	int (*write)(void *, const char *, int);
	/** Members from _seek to _offset. */
	struct __sFILE_tail tail;
	/** Reentrancy record of the stream; not accessed through this type. */
	struct _reent *data;
} FvwriteFILE;

#endif
