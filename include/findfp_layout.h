#ifndef FINDFP_LAYOUT_H
#define FINDFP_LAYOUT_H

#include "newlib_layout.h"

/**
 * newlib stdio stream record as initialised and allocated by findfp.c.
 * @behavior The three standard streams live in the reentrancy structure and further ones in glue blocks. std and __sfp
 * initialise a record; a record with flags 0 is free.
 */
typedef struct {
	/** Current position in the buffer. */
	unsigned char *p;
	/** Bytes left to read from the buffer. */
	int r;
	/** Space left for buffered writing. */
	int w;
	/**
	 * Stream mode bits: 0 free; std uses 4 (read), 9 (line-buffered write) and 10 (unbuffered write); __sfp sets 1 to
	 * claim the record.
	 */
	short flags;
	/** File descriptor; -1 for a record fresh from __sfp. */
	short file;
	/** Start of the stream buffer; 0 until one is attached. */
	unsigned char *base;
	/** Buffer size in bytes. */
	int size;
	/** Line buffering threshold; initialised to 0. */
	int lbfsize;
	/** Argument for the I/O callbacks; std points it at the record itself. */
	void *cookie;
	/** Read callback, __sread for std streams. */
	int (*read)(void *, char *, int);
	/** Write callback, __swrite for std streams. */
	int (*write)(void *, const char *, int);
	/** Seek callback, __sseek for std streams. */
	long (*seek)(void *, long, int);
	/** Close callback, __sclose for std streams. */
	int (*close)(void *);
	/** Pushback buffer used by ungetc; cleared by __sfp. */
	unsigned char *ubase;
	/** Pushback buffer size; cleared by __sfp. */
	int usize;
	/** Saved position during pushback; not accessed by findfp.c. */
	unsigned char *up;
	/** Saved read count during pushback; not accessed by findfp.c. */
	int ur;
	/** Built-in pushback bytes; not accessed by findfp.c. */
	unsigned char ubuf[3];
	/** One-byte fallback buffer; not accessed by findfp.c. */
	unsigned char nbuf[1];
	/** Line reading buffer; cleared by __sfp. */
	unsigned char *lbase;
	/** Line reading buffer size; cleared by __sfp. */
	int lsize;
	/** File block size; not accessed by findfp.c. */
	int blksize;
	/** File offset; not accessed by findfp.c. */
	int offset;
	/** Reentrancy structure that owns the stream. */
	struct FindfpReent *data;
} FindfpFILE;

/**
 * Link in the list of stdio stream arrays of a reentrancy structure.
 * @behavior The first link is embedded in FindfpReent and describes the three standard streams. __sfp appends 4 more
 * streams with __sfmoreglue when none is free; each added block holds the link and its records in one allocation that
 * findfp.c never frees.
 */
struct glue {
	/** Next block, or null. */
	struct glue *next;
	/** Number of records at iobs. */
	int niobs;
	/** First stream record of the block. */
	FindfpFILE *iobs;
};

/**
 * View of the newlib reentrancy structure covering stdio initialisation and its streams.
 * @behavior __sinit fills the standard streams and the first glue link; __sfp calls it on first use while sdidinit is
 * 0.
 */
struct FindfpReent {
	/** errno value; __sfp stores 12 (out of memory) when it cannot grow the stream list. */
	int err;
	/** Standard streams and locale members. */
	struct __reent_streams streams;
	/** Nonzero once __sinit has run. */
	int sdidinit;
	/** Exit-time cleanup hook; __sinit sets _cleanup_r, which flushes every stream. */
	void (*cleanup)(struct FindfpReent *);
	/** Number conversion members. */
	struct __reent_conversion conversion;
	/** Helper state, exit functions and signal table. */
	struct __reent_tail tail;
	/** First link of the stream list. */
	struct glue sglue;
	/** Standard input, output and error streams, on descriptors 0, 1 and 2. */
	FindfpFILE sf[3];
};

#endif
