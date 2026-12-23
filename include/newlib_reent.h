#ifndef NEWLIB_REENT_H
#define NEWLIB_REENT_H

/* The Newlib 1.8.2 reentrancy structure of the PS2 EE C library, with every field it carries. */

struct _Bigint;

struct __sbuf {
	unsigned char *_base;
	int _size;
};

struct __tm {
	int __tm_sec;
	int __tm_min;
	int __tm_hour;
	int __tm_mday;
	int __tm_mon;
	int __tm_year;
	int __tm_wday;
	int __tm_yday;
	int __tm_isdst;
};

struct _rand48 {
	unsigned short _seed[3];
	unsigned short _mult[3];
	unsigned short _add;
};

typedef struct {
	int __count;
	union {
		unsigned int __wch;
		unsigned char __wchb[4];
	} __value;
} _mbstate_t;

struct _reent;

struct __sFILE {
	unsigned char *_p;
	int _r;
	int _w;
	short _flags;
	short _file;
	struct __sbuf _bf;
	int _lbfsize;
	struct _reent *_data;
	void *_cookie;
	int (*_read)(struct _reent *, void *, char *, int);
	int (*_write)(struct _reent *, void *, const char *, int);
	int (*_seek)(struct _reent *, void *, int, int);
	int (*_close)(struct _reent *, void *);
	struct __sbuf _ub;
	unsigned char *_up;
	int _ur;
	unsigned char _ubuf[3];
	unsigned char _nbuf[1];
	struct __sbuf _lb;
	int _blksize;
	int _offset;
};

struct _atexit {
	struct _atexit *_next;
	int _ind;
	void (*_fns[32])(void);
};

struct _glue {
	struct _glue *_next;
	int _niobs;
	struct __sFILE *_iobs;
};

struct _reent {
	int _errno;
	struct __sFILE *_stdin;
	struct __sFILE *_stdout;
	struct __sFILE *_stderr;
	int _inc;
	char _emergency[25];
	int _current_category;
	const char *_current_locale;
	int __sdidinit;
	void (*__cleanup)(struct _reent *);
	struct _Bigint *_result;
	int _result_k;
	struct _Bigint *_p5s;
	struct _Bigint **_freelist;
	int _cvtlen;
	char *_cvtbuf;
	union {
		struct {
			unsigned int _unused_rand;
			char *_strtok_last;
			char _asctime_buf[26];
			struct __tm _localtime_buf;
			int _gamma_signgam;
			unsigned long long _rand_next;
			struct _rand48 _r48;
			_mbstate_t _mblen_state;
			_mbstate_t _mbtowc_state;
			_mbstate_t _wctomb_state;
			char _l64a_buf[8];
			char _signal_buf[24];
			int _getdate_err;
			_mbstate_t _mbrlen_state;
			_mbstate_t _mbrtowc_state;
			_mbstate_t _mbsrtowcs_state;
			_mbstate_t _wcrtomb_state;
			_mbstate_t _wcsrtombs_state;
		} _reent;
		struct {
			unsigned char *_nextf[30];
			unsigned int _nmalloc[30];
		} _unused;
	} _new;
	struct _atexit *_atexit;
	struct _atexit _atexit0;
	void (**_sig_func)(int);
	struct _glue __sglue;
	struct __sFILE __sf[3];
};

#endif
