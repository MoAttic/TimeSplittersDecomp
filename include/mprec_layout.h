#ifndef MPREC_LAYOUT_H
#define MPREC_LAYOUT_H

#include "newlib_layout.h"

/**
 * The variable length big number block that mprec.c allocates, computes with and recycles.
 * @behavior _Balloc takes a block from the free list of size class k or calloc's one, with sign and wds cleared; _Bfree
 * pushes it back. Blocks are never returned to the heap by these routines. dtoa.c also rebuilds k and maxwds on its
 * result string buffer to free it.
 * @hazard _multadd replaces the block when it outgrows maxwds and does not check the new allocation for null; its
 * argument MUST NOT be used after the call.
 */
struct MprecBigint {
	/** Next block on a free list, or the next higher power in the powers of five chain. */
	struct MprecBigint *next;
	/** Size class and free list index. */
	int k;
	/** Capacity in words, 1 << k. */
	int maxwds;
	/** Sign flag of a difference; zero on allocation. */
	int sign;
	/** Number of significant words. */
	int wds;
	/** Magnitude words, least significant first; the block is over-allocated past this one element. */
	unsigned int x[1];
};

/**
 * View of the C library reentrancy structure exposing the two caches of the big number routines.
 * @behavior Overlays struct _reent; the pointer is passed in by the conversion functions. mprec.c creates both caches
 * on first use and they persist with the reentrancy structure.
 * @hazard The free list array has 16 entries and _Balloc and _Bfree do not check k against it.
 */
struct MprecReent {
	/** The errno value. */
	int err;
	/** Standard streams and locale members. */
	struct __reent_streams streams;
	/** Nonzero once __sinit has set up the standard streams. */
	int sdidinit;
	/** Exit cleanup function for the streams. */
	void (*cleanup)(struct MprecReent *);
	/** Last number to text result. */
	struct MprecBigint *result;
	/** Size class of result. */
	int result_k;
	/** Chain of cached powers 625, 625 squared and so on, built by _pow5mult; null until first needed. */
	struct MprecBigint *powers;
	/** Array of 16 free block lists indexed by size class, calloc'ed by the first _Balloc; null before that. */
	struct MprecBigint **freelist;
};

struct MprecReent;
extern const double __mprec_tens[];

#endif
