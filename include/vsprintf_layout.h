#ifndef VSPRINTF_LAYOUT_H
#define VSPRINTF_LAYOUT_H

/**
 * Stack stream that makes vfprintf write into a caller's string.
 * @behavior vsprintf builds it, runs vfprintf and terminates the string at p. It exists only for that call.
 * @hazard No output bound is applied (space is 0x7fffffff), so the destination MUST be large enough.
 */
typedef struct {
	/** Next byte to write. */
	char *p;
	/** Read count; not set. */
	int r;
	/** Write space left, set to 0x7fffffff. */
	int w;
	/** Stream flags, set to 0x208 (string write). */
	short flags;
	/** Descriptor number; not set. */
	short file;
	/** Start of the destination string. */
	char *base;
	/** Buffer size, set to 0x7fffffff. */
	int size;
	/** Stream members not set by vsprintf. */
	char pad[60];
	/** Reentrancy structure pointer. */
	void *data;
} VsprintfFILE;

extern int *_impure_ptr __attribute__((section(".data")));

#endif
