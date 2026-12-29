#ifndef FWALK_LAYOUT_H
#define FWALK_LAYOUT_H

#include "newlib_layout.h"

/**
 * Stdio stream record as the stream walker sees it: only the flag word, with the full record size preserved.
 * @behavior _fwalk steps through arrays of these inside each FwalkGlue block and passes every stream in use to its
 * callback. The records belong to the stdio library.
 * @invariant The size MUST stay equal to the full newlib FILE record, because _fwalk indexes arrays by it.
 */
typedef struct {
	/** Current position in the buffer. */
	unsigned char *p;
	/** Unread bytes left for reading. */
	int r;
	/** Free space left for writing. */
	int w;
	/** Newlib stream flags; zero means the slot is free and is skipped. */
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
	/** Owning reentrancy structure. */
	void *data;
} FwalkFILE;

/**
 * Link in the chain of stdio stream blocks walked by _fwalk.
 * @behavior The first link is embedded in the reentrancy structure (set up by __sinit for the three standard streams);
 * further blocks are heap allocated by __sfmoreglue. _fwalk only reads them.
 */
struct FwalkGlue {
	/** Next block, or null at the end of the chain. */
	struct FwalkGlue *next;
	/** Number of stream records in iobs. */
	int niobs;
	/** Array of niobs stream records. */
	FwalkFILE *iobs;
};

/**
 * View of the newlib reentrancy structure that reaches only its stream block chain.
 * @behavior The argument type of _fwalk, called by the stdio flush and cleanup routines. Owns nothing.
 */
struct FwalkReent {
	/** The errno value. */
	int err;
	/** Standard streams and locale members. */
	struct __reent_streams streams;
	/** Nonzero once __sinit has set up the standard streams. */
	int sdidinit;
	/** Exit cleanup function for the streams. */
	void (*cleanup)(struct FwalkReent *);
	/** Number conversion members. */
	struct __reent_conversion conversion;
	/** Helper state, exit functions and signal table. */
	struct __reent_tail tail;
	/** First block of the stream chain. */
	struct FwalkGlue sglue;
};

#endif
