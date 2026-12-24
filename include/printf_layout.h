#ifndef PRINTF_LAYOUT_H
#define PRINTF_LAYOUT_H

/**
 * The printf front end's view of a stdio stream, exposing only its owning reentrancy pointer.
 * @behavior printf stores _impure_ptr into the standard output stream before calling vfprintf; _printf_r only passes
 * the stream on. The stream is owned by the C library.
 */
typedef struct {
	/** Unaccessed bytes that place data at byte offset 84, the same slot as the data member of FILE. */
	char pad[84];
	/** Reentrancy structure of the stream. */
	void *data;
} PrintfFILE;

typedef char *va_list;

struct _reent;
extern struct _reent *_impure_ptr __attribute__((section(".data")));

#endif
