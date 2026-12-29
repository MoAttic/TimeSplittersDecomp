#ifndef VFPRINTF_LAYOUT_H
#define VFPRINTF_LAYOUT_H

#include "newlib_layout.h"

/**
 * The leading members of a C library stream as the formatted output code uses them.
 * @behavior A view of a stream owned by stdio. __sbprintf also builds a temporary one on the stack with a 1024 byte
 * buffer to format into an unbuffered stream.
 * @hazard The temporary stream sets only the members __sbprintf needs; its read pointer and the words past write are
 * left uninitialised.
 */
typedef struct {
	/** Current position in the buffer. */
	unsigned char *p;
	/** Unread byte count; not used by output. */
	int r;
	/** Free space left in the buffer. */
	int w;
	/** Stream bits: 0x2 unbuffered, 0x8 writing, 0x10 read and write, 0x40 error. */
	short flags;
	/** File descriptor, or -1. */
	short file;
	/** Start of the buffer. */
	unsigned char *base;
	/** Buffer size in bytes. */
	int size;
	/** Line buffering threshold; 0 for the temporary stream. */
	int lbfsize;
	/** Argument for the I/O functions. */
	void *cookie;
	/** Read function of the stream. */
	int (*read)(void *, char *, int);
	/** Write function, used when the buffer is flushed. */
	int (*write)(void *, const char *, int);
	/** Members from _seek to _offset. */
	struct __sFILE_tail tail;
	/** Owning reentrancy structure; vfprintf fills it from _impure_ptr when null. */
	struct VfprintfReent *data;
} VfprintfFILE;

/**
 * View of the reentrancy structure that shows whether stdio has been initialised.
 * @behavior Reached through a stream's data pointer by vfprintf, which calls __sinit when the flag is clear.
 */
struct VfprintfReent {
	/** The errno value. */
	int err;
	/** Standard streams and locale members. */
	struct __reent_streams streams;
	/** Nonzero once the standard streams are set up. */
	int sdidinit;
};

#endif
