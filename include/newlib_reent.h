#ifndef NEWLIB_REENT_H
#define NEWLIB_REENT_H

/* The Newlib 1.8.2 reentrancy structure of the PS2 EE C library, with every field it carries. */

struct _Bigint;

#include "newlib_layout.h"

struct _reent;

/**
 * The Newlib 1.8.2 stream structure, declared here so that the reentrancy structure has its full size.
 * @behavior Only used for the __sf array and pointers inside _reent. The stdio sources operate on streams through their
 * own FILE declarations with the same layout.
 */
struct __sFILE {
	/** Current position in the buffer. */
	unsigned char *_p;
	/** Unread bytes left for reading. */
	int _r;
	/** Free space left for writing. */
	int _w;
	/** Stream state bits; 0 marks a free slot. */
	short _flags;
	/** File descriptor, or -1. */
	short _file;
	/** Stream buffer. */
	struct __sbuf _bf;
	/** Negated buffer size for line buffered streams, otherwise 0. */
	int _lbfsize;
	/** Argument passed to the stream's I/O functions. */
	void *_cookie;
	/** Read function of the stream. */
	int (*_read)(struct _reent *, void *, char *, int);
	/** Write function. */
	int (*_write)(struct _reent *, void *, const char *, int);
	/** Seek function. */
	int (*_seek)(struct _reent *, void *, int, int);
	/** Close function. */
	int (*_close)(struct _reent *, void *);
	/** Buffer of pushed back characters. */
	struct __sbuf _ub;
	/** Saved position while reading pushed back characters. */
	unsigned char *_up;
	/** Saved read count while reading pushed back characters. */
	int _ur;
	/** Small pushback buffer. */
	unsigned char _ubuf[3];
	/** One byte buffer of unbuffered streams. */
	unsigned char _nbuf[1];
	/** Line buffer slot of the layout. */
	struct __sbuf _lb;
	/** Block size for seek optimisation. */
	int _blksize;
	/** Cached file offset. */
	int _offset;
	/** Reentrancy structure that owns the stream. */
	struct _reent *_data;
};

/** State of the non reentrant helpers, or an allocator view of the same bytes. */
/**
 * Link in the list of stream arrays.
 * @behavior _reent.__sglue heads the list. findfp.c manages it through its own struct glue of the same layout,
 * allocating further blocks with _malloc_r.
 */
struct _glue {
	/** Next block of streams, or null. */
	struct _glue *_next;
	/** Number of streams in this block. */
	int _niobs;
	/** Array of streams. */
	struct __sFILE *_iobs;
};

/**
 * The per context state of the C library: error number, standard streams, locale, conversion caches, signal handlers
 * and streams.
 * @behavior The static instance is reached through _impure_ptr and passed to the reentrant functions. locale.c and
 * signal.c use this declaration; other library sources view the same memory through smaller structs.
 */
struct _reent {
	/** Error number, written by the reentrant system call wrappers, strtod and the signal functions. */
	int _errno;
	/** Standard input stream; points into __sf. */
	struct __sFILE *_stdin;
	/** Standard output stream, used by printf. */
	struct __sFILE *_stdout;
	/** Standard error stream. */
	struct __sFILE *_stderr;
	/** Slot of the Newlib layout; not accessed by the C code. */
	int _inc;
	/** Slot of the Newlib layout; not accessed by the C code. */
	char _emergency[25];
	/** Category of the last successful setlocale call. */
	int _current_category;
	/** Locale name of the last successful setlocale call; borrows the caller's string. */
	const char *_current_locale;
	/** Nonzero once __sinit has set up the standard streams. */
	int __sdidinit;
	/** Exit cleanup function for the streams. */
	void (*__cleanup)(struct _reent *);
	/** Big number holding the last number to text result of _dtoa_r. */
	struct _Bigint *_result;
	/** Size class of _result. */
	int _result_k;
	/** Cached list of powers of five of the multiple precision code. */
	struct _Bigint *_p5s;
	/** Allocated array of free big number lists by size class. */
	struct _Bigint **_freelist;
	/** Slot of the Newlib layout; not accessed by the C code. */
	int _cvtlen;
	/** Slot of the Newlib layout; not accessed by the C code. */
	char *_cvtbuf;
	/** State of the non reentrant helpers, or an allocator view of the same bytes. */
	union __reent_helpers _new;
	/** Head of the exit function list; not accessed by the C code. */
	struct _atexit *_atexit;
	/** First exit function block; not accessed by the C code. */
	struct _atexit _atexit0;
	/** Table of 32 signal handlers allocated on first use by _init_signal_r; null until then. */
	void (**_sig_func)(int);
	/** Head of the stream block list. */
	struct _glue __sglue;
	/** The three standard streams. */
	struct __sFILE __sf[3];
};

#endif
