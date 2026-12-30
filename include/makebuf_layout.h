#ifndef MAKEBUF_LAYOUT_H
#define MAKEBUF_LAYOUT_H

#include "newlib_layout.h"

/**
 * View of the C library reentrancy structure that reaches its exit cleanup hook.
 * @behavior Reached through a stream's data pointer in __smakebuf.
 */
struct MakebufReent {
	/** The errno value. */
	int err;
	/** Standard streams and locale members. */
	struct __reent_streams streams;
	/** Nonzero once __sinit has set up the standard streams. */
	int sdidinit;
	/** Function run at exit; set to _cleanup_r once a buffer has been allocated. */
	void (*cleanup)(struct MakebufReent *);
};

#endif
