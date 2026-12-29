#ifndef UNGETC_LAYOUT_H
#define UNGETC_LAYOUT_H

#include "newlib_layout.h"

/**
 * Newlib reentrancy structure seen for the stdio initialised flag.
 * @behavior ungetc reaches it through a stream's data pointer or _impure_ptr and calls __sinit on it when needed. Owned
 * by the C library.
 */
struct UngetcReent {
	/** The errno value. */
	int err;
	/** Standard streams and locale members. */
	struct __reent_streams streams;
	/** Nonzero once the standard streams have been set up. */
	int sdidinit;
};

/**
 * Newlib stdio stream record as used to push characters back onto an input stream.
 * @behavior Stream records belong to the stdio library. ungetc either steps the read pointer back or switches to a
 * separate pushback buffer, first ubuf and then a heap block grown by __submore.
 */
typedef struct {
	/** Next read position in the active buffer. */
	unsigned char *p;
	/** Characters left to read in the active buffer. */
	int r;
	/** Space left for writing; cleared when a stream switches to reading. */
	int w;
	/** Newlib flag bits: 0x4 reading, 0x8 writing, 0x10 read and write, 0x20 end of file. */
	short flags;
	/** File descriptor. */
	short file;
	/** Start of the stream buffer. */
	unsigned char *base;
	/** Size of the stream buffer in bytes. */
	int size;
	/** Line buffering size; cleared on the switch to reading. */
	int lbfsize;
	/** Argument for the I/O functions. */
	void *cookie;
	/** Read function of the stream. */
	int (*read)(void *, char *, int);
	/** Write function of the stream. */
	int (*write)(void *, const char *, int);
	/** Seek function of the stream. */
	long (*seek)(void *, long, int);
	/** Close function of the stream. */
	int (*close)(void *);
	/** Pushback buffer in use: null, ubuf, or a heap block. */
	unsigned char *ubase;
	/** Capacity of the pushback buffer. */
	int usize;
	/** Read position saved while pushback is active. */
	unsigned char *up;
	/** Read count saved while pushback is active. */
	int ur;
	/** Built in three byte pushback buffer, filled from the end. */
	unsigned char ubuf[3];
	/** One byte fallback buffer; not used by ungetc. */
	unsigned char nbuf[1];
	/** Line buffer for line reads; not used by ungetc. */
	unsigned char *lbase;
	/** Size of the line buffer. */
	int lsize;
	/** Preferred block size of the file; not used by ungetc. */
	int blksize;
	/** Current file position; not used by ungetc. */
	int offset;
	/** Reentrancy structure owning the stream; set from _impure_ptr when null. */
	struct UngetcReent *data;
} ungetcFILE;

struct UngetcReent;
extern struct UngetcReent *_impure_ptr __attribute__((section(".data")));

#endif
