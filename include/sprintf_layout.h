#ifndef SPRINTF_LAYOUT_H
#define SPRINTF_LAYOUT_H

/**
 * A temporary string output stream that lets sprintf drive vfprintf into a caller's buffer.
 * @behavior A stack local of the two functions in sprintf.c, passed to vfprintf as its file argument and discarded on
 * return. Only the members that string output needs are set; the terminator is written at p afterwards.
 * @hazard No length limit is applied (w and size are 0x7fffffff), so the destination MUST be large enough for the whole
 * result.
 */
typedef struct {
	/** Next write position in the destination; advanced by vfprintf. */
	char *p;
	/** Read count of the stream layout; left unset. */
	int r;
	/** Write space left; set to 0x7fffffff. */
	int w;
	/** Stream flags; 0x208 marks a writable string stream. */
	short flags;
	/** File descriptor slot; left unset. */
	short file;
	/** Start of the destination buffer. */
	char *base;
	/** Buffer size; set to 0x7fffffff. */
	int size;
	/** Other members of the library file structure; left uninitialised. */
	char pad[60];
	/** Reentrancy structure used by the stream: the caller's in the reentrant form, otherwise _impure_ptr. */
	void *data;
} SprintfFILE;

#endif
