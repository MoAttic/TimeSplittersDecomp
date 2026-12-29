#ifndef WSETUP_LAYOUT_H
#define WSETUP_LAYOUT_H

#include "newlib_layout.h"

/**
 * View of the newlib reentrancy record that exposes the stdio initialised flag.
 * @behavior Reached from a stream or _impure_ptr; __swsetup calls __sinit when the flag is clear.
 */
struct WsetupReent {
	/** The errno value. */
	int err;
	/** Standard streams and locale members. */
	struct __reent_streams streams;
	/** Non-zero once the standard streams have been initialised. */
	int sdidinit;
};

/**
 * View of the newlib stdio stream object as used to prepare a stream for writing.
 * @behavior __swsetup receives a library-owned stream, releases any pushback buffer and allocates the stream buffer
 * when there is none. The layout MUST match the library stream object.
 */
typedef struct {
	/** Current position in the buffer. */
	unsigned char *p;
	/** Bytes left for reading; cleared when switching from reading. */
	int r;
	/** Space left for writing; 0 for unbuffered and line-buffered streams. */
	int w;
	/** 1 line buffered, 2 unbuffered, 4 reading, 8 writing, 0x10 read and write, 0x20 end of file. */
	short flags;
	/** Not accessed by __swsetup. */
	short file;
	/** Start of the buffer; allocated by __smakebuf when null. */
	unsigned char *base;
	/** Buffer size in bytes. */
	int size;
	/** Set to minus the size for line-buffered streams. */
	int lbfsize;
	/** Not accessed by __swsetup. */
	void *cookie;
	/** Not called by __swsetup. */
	int (*read)(void *, char *, int);
	/** Not called by __swsetup. */
	int (*write)(void *, const char *, int);
	/** Not called by __swsetup. */
	int (*seek)(void *, int, int);
	/** Not called by __swsetup. */
	int (*close)(void *);
	/** Pushback buffer; freed unless it is ubuf, then nulled, when switching to writing. */
	unsigned char *ubase;
	/** Not accessed by __swsetup. */
	int usize;
	/** Not accessed by __swsetup. */
	unsigned char *up;
	/** Not accessed by __swsetup. */
	int ur;
	/** Built-in pushback buffer. */
	unsigned char ubuf[3];
	/** Not accessed by __swsetup. */
	unsigned char nbuf[1];
	/** Not accessed by __swsetup. */
	unsigned char *lbase;
	/** Not accessed by __swsetup. */
	int lsize;
	/** Not accessed by __swsetup. */
	int blksize;
	/** Not accessed by __swsetup. */
	int offset;
	/** Reentrancy record; taken from _impure_ptr when null. */
	struct WsetupReent *data;
} wsetupFILE;

struct WsetupReent;
extern struct WsetupReent *_impure_ptr __attribute__((section(".data")));

#endif
