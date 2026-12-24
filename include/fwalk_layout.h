#ifndef FWALK_LAYOUT_H
#define FWALK_LAYOUT_H

/**
 * Stdio stream record as the stream walker sees it: only the flag word, with the full record size preserved.
 * @behavior _fwalk steps through arrays of these inside each FwalkGlue block and passes every stream in use to its
 * callback. The records belong to the stdio library.
 * @invariant The size MUST stay equal to the full newlib FILE record, because _fwalk indexes arrays by it.
 */
typedef struct {
	/** Stream members before the flags; not accessed. */
	char pad[12];
	/** Newlib stream flags; zero means the slot is free and is skipped. */
	short flags;
	/** Remaining stream members; not accessed. */
	char pad2[74];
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
	/** Reentrancy members before the stream chain; not accessed through this type. */
	char pad[472];
	/** First block of the stream chain. */
	struct FwalkGlue sglue;
};

#endif
