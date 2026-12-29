#ifndef NEWLIB_LAYOUT_H
#define NEWLIB_LAYOUT_H

/* Member groups of the Newlib 1.8.2 reentrancy and stream structures. A library unit declares its own view of
 * those structures, so this header only names struct _reent and struct __sFILE. */

struct _reent;
struct _Bigint;
struct __sFILE;

/**
 * Base and size of a stream buffer in the Newlib file structure.
 * @behavior Member type of __sFILE. The C sources here use their own FILE declarations with separate base and size
 * words.
 */
struct __sbuf {
	/** Start of the buffer. */
	unsigned char *_base;
	/** Size of the buffer in bytes. */
	int _size;
};

/**
 * Broken down calendar time as stored in the Newlib reentrancy structure.
 * @behavior Member type of the localtime buffer. No C source here reads or writes its members.
 */
struct __tm {
	/** Seconds slot of the layout; not accessed by the C code. */
	int __tm_sec;
	/** Minutes slot; not accessed. */
	int __tm_min;
	/** Hours slot; not accessed. */
	int __tm_hour;
	/** Day of month slot; not accessed. */
	int __tm_mday;
	/** Month slot; not accessed. */
	int __tm_mon;
	/** Year slot; not accessed. */
	int __tm_year;
	/** Weekday slot; not accessed. */
	int __tm_wday;
	/** Day of year slot; not accessed. */
	int __tm_yday;
	/** Daylight saving slot; not accessed. */
	int __tm_isdst;
};

/**
 * State of the 48 bit random generator family in the Newlib reentrancy structure.
 * @behavior Member type of _reent; no C source here uses it.
 */
struct _rand48 {
	/** Three 16 bit words of the generator state; not accessed by the C code. */
	unsigned short _seed[3];
	/** Three 16 bit words of the multiplier; not accessed. */
	unsigned short _mult[3];
	/** Increment; not accessed. */
	unsigned short _add;
};

/**
 * Conversion state of the multibyte character functions.
 * @behavior Member type of the reentrancy structure. No C source here reads its members through this type.
 */
typedef struct {
	/** Byte count of a partial character; not accessed by the C code. */
	int __count;
	/** Partial character value. */
	/**
	 * The partial multibyte character held as a wide value or as bytes.
	 * @behavior Part of _mbstate_t; no C source here accesses either member.
	 */
	union {
		/** Wide character form. */
		unsigned int __wch;
		/** Byte form of the same four bytes. */
		unsigned char __wchb[4];
	} __value;
} _mbstate_t;

/**
 * The members of _reent from _stdin to _current_locale.
 * @behavior Lets a library unit that only reaches later members declare the earlier ones by name.
 */
struct __reent_streams {
	/** Standard input stream. */
	struct __sFILE *_stdin;
	/** Standard output stream. */
	struct __sFILE *_stdout;
	/** Standard error stream. */
	struct __sFILE *_stderr;
	/** Newlib _inc member. */
	int _inc;
	/** Newlib emergency buffer. */
	char _emergency[25];
	/** Category of the last successful setlocale call. */
	int _current_category;
	/** Locale name of the last successful setlocale call. */
	const char *_current_locale;
};

/**
 * The number conversion members of _reent, from _result to _cvtbuf.
 * @behavior Same order and size as in _reent.
 */
struct __reent_conversion {
	/** Big number holding the last number to text result. */
	struct _Bigint *_result;
	/** Size class of _result. */
	int _result_k;
	/** Cached list of powers of five. */
	struct _Bigint *_p5s;
	/** Free big number lists by size class. */
	struct _Bigint **_freelist;
	/** Newlib _cvtlen member. */
	int _cvtlen;
	/** Newlib _cvtbuf member. */
	char *_cvtbuf;
};

/**
 * The members of _reent from __sdidinit to _cvtbuf.
 * @behavior Same order and size as in _reent.
 */
struct __reent_state {
	/** Nonzero once __sinit has set up the standard streams. */
	int __sdidinit;
	/** Exit cleanup function for the streams. */
	void (*__cleanup)(struct _reent *);
	/** Number conversion members. */
	struct __reent_conversion conversion;
};

/**
 * Overlay of the helper function state and the unused allocator arrays.
 * @behavior Part of _reent; no C source here accesses either member.
 */
union __reent_helpers {
	/** State of the library helpers that keep data between calls. */
	/**
	 * Buffers and states the standard defines as static, kept per context.
	 * @behavior Part of _reent._new. The C sources here do not access these members; the initial data only seeds
	 * _rand_next with 1.
	 */
	struct {
		/** Not accessed by the C code. */
		unsigned int _unused_rand;
		/** Resume position of strtok; not accessed by the C code. */
		char *_strtok_last;
		/** Text buffer of asctime; not accessed. */
		char _asctime_buf[26];
		/** Result buffer of localtime; not accessed. */
		struct __tm _localtime_buf;
		/** Sign of the last gamma result; not accessed. */
		int _gamma_signgam;
		/** Seed of rand, initially 1; not accessed by the C code. */
		unsigned long long _rand_next;
		/** 48 bit generator state; not accessed. */
		struct _rand48 _r48;
		/** State of mblen; not accessed. */
		_mbstate_t _mblen_state;
		/** State of mbtowc; not accessed through this member. */
		_mbstate_t _mbtowc_state;
		/** State of wctomb; not accessed. */
		_mbstate_t _wctomb_state;
		/** Text buffer of l64a; not accessed. */
		char _l64a_buf[8];
		/** Text buffer of signal names; not accessed. */
		char _signal_buf[24];
		/** Error code of getdate; not accessed. */
		int _getdate_err;
		/** State of mbrlen; not accessed. */
		_mbstate_t _mbrlen_state;
		/** State of mbrtowc; not accessed. */
		_mbstate_t _mbrtowc_state;
		/** State of mbsrtowcs; not accessed. */
		_mbstate_t _mbsrtowcs_state;
		/** State of wcrtomb; not accessed. */
		_mbstate_t _wcrtomb_state;
		/** State of wcsrtombs; not accessed. */
		_mbstate_t _wcsrtombs_state;
	} _reent;
	/** Alternative view that fixes the size of the union. */
	/**
	 * Padding view of the helper state union as allocator arrays.
	 * @behavior Present in the Newlib layout; unused by the C sources.
	 */
	struct {
		/** Thirty pointer slots; not accessed. */
		unsigned char *_nextf[30];
		/** Thirty count slots; not accessed. */
		unsigned int _nmalloc[30];
	} _unused;
};

/**
 * Block of registered exit functions in the Newlib reentrancy structure.
 * @behavior _reent holds one block and a list pointer. No C source here registers or runs entries through this type.
 */
struct _atexit {
	/** Next block; not accessed by the C code. */
	struct _atexit *_next;
	/** Number of entries used; not accessed. */
	int _ind;
	/** Up to 32 exit functions; not accessed. */
	void (*_fns[32])(void);
};

/**
 * The members of _reent from _new to _sig_func, which end just before the stream block list.
 * @behavior Same order and size as in _reent.
 */
struct __reent_tail {
	/** State of the non reentrant helpers. */
	union __reent_helpers _new;
	/** Head of the exit function list. */
	struct _atexit *_atexit;
	/** First exit function block. */
	struct _atexit _atexit0;
	/** Table of signal handlers. */
	void (**_sig_func)(int);
};

/**
 * The members of the stream structure from _seek to _offset.
 * @behavior Same order and size as in __sFILE. A stream view that stops at _write carries the rest through this.
 */
struct __sFILE_tail {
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
};

#endif
