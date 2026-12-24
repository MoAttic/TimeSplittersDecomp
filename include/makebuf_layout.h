#ifndef MAKEBUF_LAYOUT_H
#define MAKEBUF_LAYOUT_H

/**
 * View of the C library reentrancy structure that reaches its exit cleanup hook.
 * @behavior Reached through a stream's data pointer in __smakebuf.
 */
struct MakebufReent {
	/** Not accessed through this view; keeps cleanup at byte 60. */
	char pad[60];
	/** Function run at exit; set to _cleanup_r once a buffer has been allocated. */
	void (*cleanup)(struct MakebufReent *);
};

/**
 * File status block as stream buffer setup needs it: only the file mode.
 * @behavior Stack buffer filled by _fstat_r in __smakebuf.
 */
typedef struct {
	/** Not read; first word of the status block. */
	int dev;
	/** File mode; the type bits 0xf000 distinguish a character device (0x2000) from a regular file (0x8000). */
	int mode;
	/** Not read; room for the rest of the status block that _fstat_r writes. */
	char pad[104];
} MakebufStat;

#endif
