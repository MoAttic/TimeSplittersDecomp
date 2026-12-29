#ifndef IMPURE_LAYOUT_H
#define IMPURE_LAYOUT_H

#include "newlib_layout.h"

/**
 * Head link of the stdio stream block chain as embedded in the static C library state.
 * @behavior Exists only as the sglue member of impure_data, zero initialised there. The stream code accesses the same
 * bytes through its own glue types and fills them in __sinit.
 */
struct ImpureGlue {
	/** Next stream block, or null. */
	struct ImpureGlue *next;
	/** Number of stream records in the block. */
	int niobs;
	/** Stream record array of the block; typed as bytes here. */
	char *iobs;
};

/**
 * Layout used to define impure_data, the single static newlib reentrancy state of the program.
 * @behavior impure.c initialises it statically and points _impure_ptr at it; it lives for the whole run. Other library
 * units access it through their own partial views of the newlib structure.
 */
struct reent {
	/** The errno value. */
	int err;
	/** Standard input stream; initially the first slot of sf. */
	char *in;
	/** Standard output stream; initially the second slot of sf. */
	char *out;
	/** Standard error stream; initially the third slot of sf. */
	char *errp;
	/** Newlib _inc member; initially 0 and not accessed through this type. */
	int inc;
	/** Newlib emergency buffer; not accessed through this type. */
	char emergency[25];
	/** Last category passed to setlocale. */
	int category;
	/** Current locale name, initially "C"; setlocale replaces the pointer. */
	const char *locale;
	/** The members from __sdidinit to _cvtbuf. */
	struct __reent_state state;
	/**
	 * The members from _new to _sig_func. The first word, _new._reent._unused_rand, starts as 1. Packed, because the
	 * 8 byte alignment of the tail would round impure_data up by 4 bytes.
	 */
	struct __reent_tail tail __attribute__((packed));
	/** First link of the stream block chain. */
	struct ImpureGlue sglue;
	/** Storage for the three standard streams, 88 bytes each. */
	char sf[3][88];
};

#endif
