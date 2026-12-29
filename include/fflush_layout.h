#ifndef FFLUSH_LAYOUT_H
#define FFLUSH_LAYOUT_H

#include "newlib_layout.h"

/**
 * Newlib stdio stream as fflush sees it: buffer position, mode flags, buffer extent and the write callback that drains
 * it.
 * @behavior fflush recovers the pending byte count as p minus base, rewinds p, resets the free space and calls write
 * until the buffer is drained. This repo only reads and updates existing streams through this type; it never creates
 * one. The buffer and cookie are not owned by fflush.
 * @note The layout MUST match the other views of the same stream, notably PrintfFILE, whose data member aliases the one
 * here.
 */
typedef struct {
	/** Current position in the buffer; fflush rewinds it to base before writing. */
	unsigned char *p;
	/** Newlib read count. Not read or written through this type; keeps later fields at their offsets. */
	int r;
	/**
	 * Free space left for writing. fflush sets it to size, or to 0 when flag bit 0x1 or 0x2 (line buffered or unbuffered)
	 * is set.
	 */
	int w;
	/**
	 * Stream mode bits. fflush does nothing unless 0x8 (writing) is set, and sets 0x40 (error) when write returns 0 or
	 * less.
	 */
	short flags;
	/** Newlib file descriptor. Not read or written through this type; keeps later fields at their offsets. */
	short file;
	/** Start of the buffer; null means there is nothing to flush. */
	unsigned char *base;
	/** Buffer size in bytes, used to restore w. */
	int size;
	/** Newlib line buffer size. Not read or written through this type; keeps later fields at their offsets. */
	int lbfsize;
	/** Opaque first argument passed to write. */
	void *cookie;
	/** Read callback. Not called through this type; keeps later fields at their offsets. */
	int (*read)(void *, char *, int);
	/** Callback that writes up to the given number of bytes and returns the count written, or 0 or less on failure. */
	int (*write)(void *, const char *, int);
	/** Members from _seek to _offset. */
	struct __sFILE_tail tail;
	/**
	 * Owning reentrancy structure. fflush fills it with fflush_impure_ptr when null, then runs __sinit if that structure
	 * is not initialised.
	 */
	struct FflushReent *data;
} FILE;

/**
 * The part of newlib's reentrancy structure that fflush needs: whether stdio has been initialised for it.
 * @behavior The single instance is reached through fflush_impure_ptr (the symbol _impure_ptr). fflush passes it to
 * _fwalk to flush every stream and to __sinit on first use. It is never allocated or freed through this type.
 */
struct FflushReent {
	/** The errno value. */
	int err;
	/** Standard streams and locale members. */
	struct __reent_streams streams;
	/** Nonzero once __sinit has set up the standard streams. */
	int sdidinit;
};

struct FflushReent;
extern struct FflushReent *fflush_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));

#endif
