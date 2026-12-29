#ifndef DTOA_LAYOUT_H
#define DTOA_LAYOUT_H

#include "newlib_layout.h"

/**
 * Arbitrary-precision integer of the floating-point to string conversion, with a variable-length word array.
 * @behavior Allocated by _Balloc from the reentrancy structure's free lists and returned with _Bfree. _dtoa_r also uses
 * one such block as the buffer of the string it returns.
 * @hazard The returned digit string overwrites this header. _dtoa_r restores k and maxwds from DtoaReent.result_k
 * before freeing the block on its next call.
 */
struct DtoaBigint {
	/** Free list link. */
	struct DtoaBigint *next;
	/** Size class; the block holds 1 << k words. */
	int k;
	/** Capacity of x in words. */
	int maxwds;
	/** Set by __mdiff when the difference is negative. */
	int sign;
	/** Number of words of x in use. */
	int wds;
	/** Magnitude in 32-bit words, least significant first; extends past the declared single element. */
	unsigned int x[1];
};

/**
 * View of the newlib reentrancy structure giving the string buffer kept between _dtoa_r calls.
 * @behavior _dtoa_r frees the previous buffer on entry, then allocates a new one sized for the requested digits. The
 * returned string stays valid only until the next call with the same structure.
 * @hazard For infinity, NaN and zero, _dtoa_r returns a constant string instead of the buffer; callers MUST NOT write
 * to or free the result.
 */
struct DtoaReent {
	/** The errno value. */
	int err;
	/** Standard streams and locale members. */
	struct __reent_streams streams;
	/** Nonzero once __sinit has set up the standard streams. */
	int sdidinit;
	/** Exit cleanup function for the streams. */
	void (*cleanup)(struct DtoaReent *);
	/** Block holding the last returned digit string, or null. */
	struct DtoaBigint *result;
	/** Size class of result. */
	int result_k;
};

#endif
