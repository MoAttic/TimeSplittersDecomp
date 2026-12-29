#ifndef REFILL_LAYOUT_H
#define REFILL_LAYOUT_H

#include "newlib_layout.h"

/**
 * View of the newlib reentrancy structure exposing whether standard I/O has been initialised.
 * @behavior A stream's data member points to it, defaulting to _impure_ptr; __srefill calls __sinit when needed.
 * Streams do not own it.
 */
struct RefillReent {
	/** The errno value. */
	int err;
	/** Standard streams and locale members. */
	struct __reent_streams streams;
	/** Nonzero once __sinit has set up the standard streams. */
	int sdidinit;
};

/**
 * The newlib stdio stream structure as __srefill uses it to refill the read buffer.
 * @behavior Streams are created and freed by the rest of the stdio library. __srefill updates the buffer state in
 * place, allocating the buffer with __smakebuf on first use and freeing a heap ungetc buffer.
 * @invariant While an ungetc buffer is active, up and ur keep the position and count of the normal buffer.
 */
typedef struct {
	/** Next byte to read in the buffer. */
	unsigned char *p;
	/** Bytes left to read at p. */
	int r;
	/** Write space left; set to 0 when the stream switches from writing to reading. */
	int w;
	/**
	 * Stream bits: 0x1 line buffered, 0x2 unbuffered, 0x4 reading, 0x8 writing, 0x10 read and write, 0x20 end of file,
	 * 0x40 error; 0x2000 is cleared before each read.
	 */
	short flags;
	/** File descriptor; not accessed through this type. */
	short file;
	/** Start of the buffer, or null before the first refill. */
	unsigned char *base;
	/** Buffer capacity in bytes. */
	int size;
	/** Line buffer write threshold; set to 0 when switching to reading. */
	int lbfsize;
	/** Argument passed to the read function. */
	void *cookie;
	/** Function that fills the buffer and returns the byte count, 0 at end of file or a negative value on error. */
	int (*read)(void *, char *, int);
	/** Write function; not accessed through this type. */
	int (*write)(void *, const char *, int);
	/** Seek function; not accessed through this type. */
	long (*seek)(void *, long, int);
	/** Close function; not accessed through this type. */
	int (*close)(void *);
	/** Start of the ungetc buffer, or null; freed with _free_r unless it is ubuf. */
	unsigned char *ubase;
	/** Ungetc buffer size; not accessed through this type. */
	int usize;
	/** Saved read position while ungetc data is consumed. */
	unsigned char *up;
	/** Saved read count while ungetc data is consumed. */
	int ur;
	/** Built in three byte ungetc buffer. */
	unsigned char ubuf[3];
	/** One byte buffer for unbuffered streams; not accessed through this type. */
	unsigned char nbuf[1];
	/** Line reading buffer pointer; not accessed through this type. */
	unsigned char *lbase;
	/** Line reading buffer size; not accessed through this type. */
	int lsize;
	/** Preferred block size; not accessed through this type. */
	int blksize;
	/** Current file position; not accessed through this type. */
	int offset;
	/** Owning reentrancy structure; set to _impure_ptr when null. */
	struct RefillReent *data;
} refillFILE;

struct RefillReent;
extern struct RefillReent *_impure_ptr __attribute__((section(".data")));

#endif
