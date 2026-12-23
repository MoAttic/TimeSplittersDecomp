#include "../../../include/libgcc2.h"
#ifdef OBJECT_0
typedef void (*initializer)(void);
extern initializer __DTOR_LIST__[];

void __do_global_dtors(void)
{
	static initializer *next __attribute__((section(".data"))) = __DTOR_LIST__ + 1;

	while (*next) {
		initializer *p = next + 1;

		__asm__("" : "+r"(p));
		next = p;
		p[-1]();
	}
}

extern initializer __CTOR_LIST__[];

void __do_global_ctors(void)
{
	unsigned long count = (unsigned long)__CTOR_LIST__[0];
	int i;

	if (count == (unsigned long)-1)
		for (count = 0; __CTOR_LIST__[count + 1]; count++)
			;
	i = count;
	__asm__("" : "+r"(i) : : "$16");
	for (; i; i--)
		__CTOR_LIST__[i]();
}

void __main(void)
{
	static int initialized __attribute__((section(".bss"))) = 0;

	if (!initialized) {
		initialized = 1;
		__do_global_ctors();
	}
}
#endif

#ifdef OBJECT_1
__asm__(".include \"asm/lib/gcc/libgcc2.c.1.s\"");
#endif

#if defined(OBJECT_2) || defined(OBJECT_6) || defined(OBJECT_7) || defined(OBJECT_8)
typedef unsigned int word;
typedef unsigned long long wide;

#define TWICE(n) n, n
#define FOUR(n) TWICE(n), TWICE(n)
#define EIGHT(n) FOUR(n), FOUR(n)
#define SIXTEEN(n) EIGHT(n), EIGHT(n)
#define THIRTY_TWO(n) SIXTEEN(n), SIXTEEN(n)
#define SIXTY_FOUR(n) THIRTY_TWO(n), THIRTY_TWO(n)

static const unsigned char lengths[256] __attribute__((section(".rodata"))) = {
	0, 1, TWICE(2), FOUR(3), EIGHT(4), SIXTEEN(5), THIRTY_TWO(6),
	SIXTY_FOUR(7), SIXTY_FOUR(8), SIXTY_FOUR(8)
};

/* Divide by a normalized word in two base 65536 steps. */
#define DIVIDE(q, r, high, low, denominator, final, saved)                                \
	do {                                                                              \
		word dh = (denominator) >> 16, dl = (denominator) & 65535;                \
		word qh = (high) / dh, rh = (high) % dh;                                  \
		word ql, rl, prod = qh * dl;                                              \
		rh = ((word)((wide)rh * 65536)) | ((low) >> 16);                          \
		if (rh < prod) {                                                          \
			qh--;                                                             \
			rh += (denominator);                                              \
			if (rh >= (denominator) && rh < prod) {                           \
				qh--;                                                     \
				rh += (denominator);                                      \
			}                                                                 \
		}                                                                         \
		rh -= prod;                                                               \
		ql = rh / dh;                                                             \
		rl = rh % dh;                                                             \
		prod = ql * dl;                                                           \
		if (final) {                                                              \
			register word rl2 __asm__("$5");                                  \
			__asm__("or %0,%1,%2"                                             \
				: "=&r"(rl2)                                              \
				: "r"((word)((wide)rl * 65536)), "r"((low) & 65535)       \
				: "$2");                                                  \
			__asm__("" : "+r"(rl2));                                          \
			if (rl2 < prod) {                                                 \
				ql--;                                                     \
				rl2 += (denominator);                                     \
				if (rl2 >= (denominator) && rl2 < prod) {                 \
					ql--;                                             \
					rl2 += (denominator);                             \
				}                                                         \
			}                                                                 \
			(r) = rl2 - prod;                                                 \
		} else {                                                                  \
			rl = ((word)((wide)rl * 65536)) | ((low) & 65535);                \
			if (rl < prod) {                                                  \
				ql--;                                                     \
				rl += (denominator);                                      \
				if (rl >= (denominator) && rl < prod) {                   \
					ql--;                                             \
					rl += (denominator);                              \
				}                                                         \
			}                                                                 \
			(r) = rl - prod;                                                  \
		}                                                                         \
		if (final) {                                                              \
			word top = (word)((wide)qh * 65536);                              \
			__asm__("" : "+r"(top) : "r"(r));                                 \
			__asm__("daddu %0,%1,$0" : "=r"(saved) : "r"(r), "r"(top));       \
			__asm__("or %0,%1,%2" : "=r"(q) : "r"(top), "r"(ql), "r"(saved)); \
		} else                                                                    \
			(q) = ((word)((wide)qh * 65536)) | ql;                            \
	} while (0)

#endif

#ifdef OBJECT_2
typedef union {
	wide value;
	struct {
		word lo;
		int hi;
	} part;
} pair;

static inline word leading(word x)
{
	register word large __asm__("$2") = x > 65535;
	word shift;
	__asm__(".align 3" : "+r"(large));
	shift = !large ? (x < 256 ? 0 : 8) : (x < 16777216 ? 16 : 24);
	__asm__(".align 3");
	{
		register word index __asm__("$4") = x >> shift;
		register word len __asm__("$3") = lengths[index];
		return 32 - (len + shift);
	}
}

static inline wide divide(wide x, wide y)
{
	pair a, b, quotient;
	word n0, n1, n2, d0, d1, q0, q1, shift, back, hi, lo;

	a.value = x;
	b.value = y;
	n0 = a.part.lo;
	__asm__("" : "+r"(n0) : : "$8");
	d1 = b.part.hi;
	__asm__("" : : "r"(d1));
	n1 = a.part.hi;
	__asm__("" : : "r"(n1));
	d0 = b.part.lo;
	if (!d1) {
		if (d0 > n1) {
			shift = leading(d0);
			if (shift) {
				d0 <<= shift;
				n1 = (n1 << shift) | (n0 >> (32 - shift));
				n0 <<= shift;
			}
			DIVIDE(q0, n0, n1, n0, d0, 0, n1);
			goto clear;
		} else {
			register word low __asm__("$8") = d0;
			register word limit __asm__("$2") = 65535;
			__asm__("" : "+r"(low) : "r"(limit));
			if (!low)
				low = 1 / (low | d1);
			d0 = low;
			shift = leading(d0);
			if (!shift) {
				n1 -= d0;
				q1 = 1;
			} else {
				back = 32 - shift;
				d0 <<= shift;
				n2 = n1 >> back;
				n1 = (n1 << shift) | (n0 >> back);
				n0 <<= shift;
				DIVIDE(q1, n1, n2, n1, d0, 0, n1);
			}
			DIVIDE(q0, n0, n1, n0, d0, 0, n1);
		}
	} else if (d1 > n1) {
		__asm__ volatile("");
		q0 = 0;
		goto clear;
	} else {
		shift = leading(d1);
		if (!shift) {
			if (n1 > d1 || n0 >= d0)
				q0 = 1;
			else
				q0 = 0;
			goto clear;
		} else {
			register word rest __asm__("$3");
			back = 32 - shift;
			d1 = (d1 << shift) | (d0 >> back);
			d0 <<= shift;
			n2 = n1 >> back;
			n1 = (n1 << shift) | (n0 >> back);
			n0 <<= shift;
			DIVIDE(q0, rest, n2, n1, d1, 0, n1);
			__asm__("" : "+r"(rest));
			__asm__("multu %2,%3" : "=h"(hi), "=l"(lo) : "r"(q0), "r"(d0));
			if (hi > rest) goto correct;
			q1 = 0;
			if (hi != rest) goto pack;
			if (lo <= n0) goto pack;
		correct:
			q0--;
		clear:
			__asm__("daddu %0,$0,$0\n\t.align 3" : "=r"(q1));
		}
	}
pack:
	quotient.part.lo = q0;
	quotient.part.hi = q1;
	return quotient.value;
}

static inline wide negate(wide x)
{
	pair a, result;
	a.value = x;
	result.part.lo = -a.part.lo;
	result.part.hi = -(word)a.part.hi - (result.part.lo != 0);
	return result.value;
}

long long __divdi3(long long dividend, long long divisor)
{
	int sign;
	pair x, y;
	wide q;
	x.value = dividend;
	y.value = divisor;
	__asm__("" : : "r"(x.value), "r"(y.value) : "$4", "$5");
	sign = 0;
	if ((int)x.part.hi < 0) {
		sign = ~sign;
		x.value = negate(x.value);
	}
	if ((int)y.part.hi < 0) {
		sign = ~sign;
		y.value = negate(y.value);
	}
	q = divide(x.value, y.value);
	if (sign) q = negate(q);
	__asm__("" : "+r"(q));
	return q;
}
__asm__(".text\n.align 3");
#endif

#ifdef OBJECT_3
extern void __do_global_dtors(void);
extern void _cleanup(void);
extern void _exit(int status);

void exit(int status)
{
	__do_global_dtors();
	_cleanup();
	_exit(status);
}
#endif

#ifdef OBJECT_4
unsigned long long __fixunsdfdi(double value)
{
	unsigned long long result;

	if (value < 0)
		return 0;
	result = (unsigned int)(value / 4294967296.0);
	result <<= 32;
	value -= result;
	if (value < 0)
		result -= (unsigned int)-value;
	else
		result += (unsigned int)value;
	return result;
}

__asm__(".text\n.align 3");
#endif

#ifdef OBJECT_5
double __floatdidf(long long value)
{
	double high = (int)(value >> 32);

	high *= 65536.0;
	high *= 65536.0;
	return high + (unsigned int)(value & 0xffffffffULL);
}
#endif

#ifdef OBJECT_6
typedef union {
	wide value;
	struct {
		word lo;
		int hi;
	} part;
} pair;

static inline word leading(word x, int upper)
{
	register word large __asm__("$2") = x > 65535;
	word shift;
	if (upper) {
		__asm__("" : "+r"(large));
		if (!large)
			shift = x < 256 ? 0 : 8;
		else {
			register word limit __asm__("$2") = 0xff0000;
			register word count __asm__("$5"), base __asm__("$3");
			__asm__(".align 3\n\tli %0,24\n\tori %1,%1,0xffff\n\tli %2,16"
				: "=r"(count), "+r"(limit), "=r"(base));
			__asm__("sltu %0,%0,%2\n\tmovz %1,%3,%0"
				: "+r"(limit), "+r"(count)
				: "r"(x), "r"(base));
			shift = count;
		}
	} else {
		__asm__(".align 3" : "+r"(large));
		shift = !large ? (x < 256 ? 0 : 8) : (x < 16777216 ? 16 : 24);
	}
	__asm__(".align 3");
	{
		register word index __asm__("$4") = x >> shift;
		register word len __asm__("$3") = lengths[index];
		return 32 - (len + shift);
	}
}

static inline word leading_high(word x, int upper)
{
	register word large __asm__("$2") = x > 65535;
	register word shift __asm__("$6");
	if (upper) {
		__asm__("" : "+r"(large));
		if (!large)
			shift = x < 256 ? 0 : 8;
		else {
			register word limit __asm__("$2") = 0xff0000;
			register word count __asm__("$6"), base __asm__("$3");
			__asm__(".align 3\n\tli %0,24\n\tori %1,%1,0xffff\n\tli %2,16"
				: "=r"(count), "+r"(limit), "=r"(base));
			__asm__("sltu %0,%0,%2\n\tmovz %1,%3,%0"
				: "+r"(limit), "+r"(count)
				: "r"(x), "r"(base));
			shift = count;
		}
	} else {
		__asm__(".align 3" : "+r"(large));
		shift = !large ? (x < 256 ? 0 : 8) : (x < 16777216 ? 16 : 24);
	}
	__asm__(".align 3");

	{
		register word index __asm__("$4") = x >> shift;
		register word len __asm__("$3") = lengths[index];
		return 32 - (len + shift);
	}
}

static inline wide divide(wide x, wide y, wide *result)
{
	pair a, b, quotient, rem;
	register wide *remainder __asm__("$25");
	word n0, n1, n2, d0, d1, q0, q1, shift, back, hi, lo;

	a.value = x;
	b.value = y;
	n0 = a.part.lo;
	__asm__("" : "+r"(n0) : : "$8");
	d1 = b.part.hi;
	__asm__("" : : "r"(d1));
	n1 = a.part.hi;
	__asm__("" : : "r"(n1));
	d0 = b.part.lo;

	remainder = result;
	if (!d1) {
		if (d0 > n1) {
			shift = leading(d0, 1);
			if (shift) {
				d0 <<= shift;
				n1 = (n1 << shift) | (n0 >> (32 - shift));
				n0 <<= shift;
			}
			DIVIDE(q0, n0, n1, n0, d0, 0, n1);
			q1 = 0;
		} else {
			register word low __asm__("$8") = d0;
			register word limit __asm__("$2") = 65535;
			__asm__("" : "+r"(low) : "r"(limit));
			if (!low)
				low = 1 / (low | d1);
			d0 = low;
			shift = leading(d0, 0);
			if (!shift) {
				n1 -= d0;
				q1 = 1;
			} else {
				back = 32 - shift;
				d0 <<= shift;
				n2 = n1 >> back;
				n1 = (n1 << shift) | (n0 >> back);
				n0 <<= shift;
				DIVIDE(q1, n1, n2, n1, d0, 0, n1);
			}
			DIVIDE(q0, n0, n1, n0, d0, 0, n1);
		}
		if (remainder) {
			rem.part.lo = n0 >> shift;
			rem.part.hi = 0;
			*remainder = rem.value;
		}
	} else {
		__asm__("" : "+r"(d1) : "r"(n1));
		if (d1 > n1) {
			q0 = q1 = 0;
			if (remainder) {
				rem.part.lo = n0;
				rem.part.hi = n1;
				*remainder = rem.value;
			}
		} else {
			shift = leading_high(d1, 1);
			if (!shift) {
				if (n1 > d1 || n0 >= d0) {
					q0 = 1;
					{
						word diff = n0 - d0;
						n1 = n1 - d1 - (diff > n0);
						n0 = diff;
					}
				} else
					q0 = 0;
				q1 = 0;
				if (remainder) {
					rem.part.lo = n0;
					rem.part.hi = n1;
					*remainder = rem.value;
				}
			} else {
				back = 32 - shift;
				d1 = (d1 << shift) | (d0 >> back);
				d0 <<= shift;
				n2 = n1 >> back;
				n1 = (n1 << shift) | (n0 >> back);
				n0 <<= shift;
				{
					register word rest __asm__("$5");
					DIVIDE(q0, rest, n2, n1, d1, 1, n1);
					__asm__("multu %2,%3" : "=h"(hi), "=l"(lo) : "r"(q0), "r"(d0));
					if (hi > n1 || (hi == n1 && lo > n0)) {
						q0--;
						{
							word diff = lo - d0;
							register word upper __asm__("$3");
							__asm__(".align 3\n\tsubu %0,%1,%2"
								: "=r"(upper)
								: "r"(hi), "r"(d1));
							hi = upper - (diff > lo);
							lo = diff;
						}
					}
					q1 = 0;
					if (remainder) {
						{
							register word diff __asm__("$4") = n0 - lo;
							register word upper __asm__("$3");
							__asm__("subu %0,%1,%2"
								: "=r"(upper)
								: "r"(rest), "r"(hi), "r"(diff));
							n1 = upper - (diff > n0);
							n0 = diff;
						}
						{
							register word bottom __asm__("$5");
							register word tail __asm__("$4") = n0;
							register word top __asm__("$2");
							bottom = n1 << back;
							__asm__("srlv %0,%0,%3\n\tsrlv %1,%2,%3"
								: "+r"(tail), "=r"(top)
								: "r"(n1), "r"(shift), "r"(bottom));
							bottom |= tail;
							rem.part.lo = bottom;
							rem.part.hi = top;
						}
						__asm__(".align 3" : "+r"(rem.value));
						*remainder = rem.value;
					}
				}
			}
		}
	}
	quotient.part.lo = q0;
	quotient.part.hi = q1;
	return quotient.value;
}

static inline wide negate(wide x)
{
	pair a, result;
	a.value = x;
	result.part.lo = -a.part.lo;
	result.part.hi = -(word)a.part.hi - (result.part.lo != 0);
	return result.value;
}

long long __moddi3(long long dividend, long long divisor)
{
	int sign;
	pair x, y;
	wide frame[5];

	x.value = dividend;
	y.value = divisor;
	sign = 0;
	if ((int)x.part.hi < 0) {
		sign = ~sign;
		x.value = negate(x.value);
	}
	if ((int)y.part.hi < 0)
		y.value = negate(y.value);
	__asm__("" : "=m"(frame));
	divide(x.value, y.value, frame);
	if (sign)
		frame[0] = negate(frame[0]);
	__asm__("" : "+m"(frame));
	{
		register wide value __asm__("$2") = frame[0];
		__asm__("" : "+r"(value) : "r"(sign));
		return value;
	}
}
__asm__(".text\n.align 3");
#endif

#ifdef OBJECT_7
typedef union {
	wide value;
	struct { word lo, hi; } part;
} pair;

static inline word leading(word x, int upper)
{
	register word large __asm__("$2") = x > 65535;
	word shift;
	if (!upper) __asm__(".align 3" : "+r"(large));
	if (!large) shift = x < 256 ? 0 : 8;
	else {
		register word limit __asm__("$2") = 0xff0000;
		if (upper) {
			register word count __asm__("$5"), base __asm__("$3");
			__asm__(".align 3\n\tli %0,24\n\tori %1,%1,0xffff\n\tli %2,16"
				: "=r"(count), "+r"(limit), "=r"(base));
			__asm__("sltu %0,%0,%2\n\tmovz %1,%3,%0" : "+r"(limit), "+r"(count) : "r"(x), "r"(base) : "$7");
			shift = count;
		} else
			shift = x <= (limit | 65535) ? 16 : 24;
	}
	__asm__(".align 3");
	{
		register word index __asm__("$4") = x >> shift;
		register word len __asm__("$3") = lengths[index];
		return 32 - (len + shift);
	}
}

static inline wide divide(wide x, wide y)
{
	pair a, b, quotient, rem;
	word n0, n1, n2, d0, d1, q0, q1, shift, back, lo;
	register word hi __asm__("$6");

	a.value = x;
	b.value = y;
	d1 = b.part.hi;
	__asm__("" : "+r"(d1));
	n1 = a.part.hi;
	__asm__("" : "+r"(n1));
	d0 = b.part.lo;
	n0 = a.part.lo;
	__asm__("" : "+r"(n1), "+r"(d1), "+r"(d0), "+r"(n0));
	__asm__("" : "+r"(n1), "+r"(d0) : "r"(d1), "r"(n0) : "$10");
	if (!d1) {
		__asm__("" : "=m"(rem));
		if (d0 > n1) {
			shift = leading(d0, 0);
			if (shift) {
				d0 <<= shift;
				n1 = (n1 << shift) | (n0 >> (32 - shift));
				n0 <<= shift;
			}
			DIVIDE(q0, n0, n1, n0, d0, 0, n1);
			goto clear;
		} else {
			/* Both divisor words vanish on the divide-by-zero trap path. */
			register word low __asm__("$9") = d0;
			register word limit __asm__("$2") = 65535;
			__asm__("" : "+r"(low) : "r"(limit));
			if (!low)
				low = 1 / (low | d1);
			d0 = low;
			shift = leading(d0, 0);
			if (!shift) {
				n1 -= d0;
				q1 = 1;
			} else {
				back = 32 - shift;
				d0 <<= shift;
				n2 = n1 >> back;
				n1 = (n1 << shift) | (n0 >> back);
				n0 <<= shift;
				DIVIDE(q1, n1, n2, n1, d0, 0, n1);
			}
			DIVIDE(q0, n0, n1, n0, d0, 0, n1);
		}
	} else {
		__asm__("" : "+r"(d1) : "r"(n1));
		if (d1 > n1) {
			__asm__ volatile("");
			q0 = 0;
			goto high_zero;
		} else {
			shift = leading(d1, 1);
			if (!shift) {
				if (n1 > d1 || n0 >= d0) {
					q0 = 1;
				} else
					q0 = 0;
			high_zero:
				goto clear;
			} else {
				back = 32 - shift;
				d1 = (d1 << shift) | (d0 >> back);
				d0 <<= shift;
				n2 = n1 >> back;
				n1 = (n1 << shift) | (n0 >> back);
				n0 <<= shift;
				{
					register word rest __asm__("$3");
					DIVIDE(q0, rest, n2, n1, d1, 0, n1);
					__asm__("" : "+r"(rest));

					__asm__("multu %2,%3" : "=h"(hi), "=l"(lo) : "r"(q0), "r"(d0));
					if (hi > rest) goto correct;
					q1 = 0;
					if (hi != rest) goto pack;
					if (lo <= n0) goto pack;
				correct:
					q0--;
				}
			clear:
				__asm__("daddu %0,$0,$0\n\t.align 3" : "=r"(q1));
			}
		}
	}
pack:
	{
		register wide lower __asm__("$3") = (wide)q0 << 32;
		register wide upper __asm__("$2") = (wide)q1 << 32;
		register wide bottom __asm__("$14");
		__asm__("" : "+r"(lower), "+r"(upper));
		bottom = lower >> 32;
		__asm__("" : "+r"(bottom));
		quotient.value = bottom | upper;
	}
	return quotient.value;
}

wide __udivdi3(wide x, wide y)
{
	return divide(x, y);
}
__asm__(".text\n.align 3");
#endif

#ifdef OBJECT_8
typedef union {
	wide value;
	struct {
		word lo, hi;
	} part;
} pair;

static inline word leading(word x, int upper)
{
	register word large __asm__("$2") = x > 65535;
	word shift;
	if (upper) {
		__asm__("" : "+r"(large));
		if (!large)
			shift = x < 256 ? 0 : 8;
		else {
			register word limit __asm__("$2") = 0xff0000;
			register word count __asm__("$5"), base __asm__("$3");
			__asm__(".align 3\n\tli %0,24\n\tori %1,%1,0xffff\n\tli %2,16"
				: "=r"(count), "+r"(limit), "=r"(base));
			__asm__("sltu %0,%0,%2\n\tmovz %1,%3,%0"
				: "+r"(limit), "+r"(count)
				: "r"(x), "r"(base));
			shift = count;
		}
	} else {
		__asm__(".align 3" : "+r"(large));
		shift = !large ? (x < 256 ? 0 : 8) : (x < 16777216 ? 16 : 24);
	}
	__asm__(".align 3");
	{
		register word index __asm__("$4") = x >> shift;
		register word len __asm__("$3") = lengths[index];
		return 32 - (len + shift);
	}
}

static inline wide divide(wide x, wide y, wide *remainder)
{
	pair a, b, quotient, rem;
	word n0, n1, n2, d0, d1, q0, q1, shift, back, hi, lo;

	a.value = x;
	b.value = y;
	d1 = b.part.hi;
	__asm__("" : "+r"(d1) : "m"(*remainder));
	n1 = a.part.hi;
	__asm__("" : "+r"(n1));
	d0 = b.part.lo;
	n0 = a.part.lo;
	__asm__("" : "+r"(n1), "+r"(d0) : "r"(d1), "r"(n0));

	if (!d1) {
		__asm__("" : : "r"(remainder));
		if (d0 > n1) {
			shift = leading(d0, 1);
			if (shift) {
				d0 <<= shift;
				n1 = (n1 << shift) | (n0 >> (32 - shift));
				n0 <<= shift;
			}
			DIVIDE(q0, n0, n1, n0, d0, 0, n1);
			q1 = 0;
		} else {
			register word low __asm__("$8") = d0;
			register word limit __asm__("$2") = 65535;
			__asm__("" : "+r"(low) : "r"(limit));
			if (!low)
				low = 1 / (low | d1);
			d0 = low;
			shift = leading(d0, 0);
			if (!shift) {
				n1 -= d0;
				q1 = 1;
			} else {
				back = 32 - shift;
				d0 <<= shift;
				n2 = n1 >> back;
				n1 = (n1 << shift) | (n0 >> back);
				n0 <<= shift;
				DIVIDE(q1, n1, n2, n1, d0, 0, n1);
			}
			DIVIDE(q0, n0, n1, n0, d0, 0, n1);
		}
		if (remainder) {
			rem.part.lo = n0 >> shift;
			rem.part.hi = 0;
			*remainder = rem.value;
		}
	} else {
		__asm__("" : : "r"(d1), "r"(n1));
		if (d1 > n1) {
			q0 = q1 = 0;
			if (remainder) {
				rem.part.lo = n0;
				rem.part.hi = n1;
				*remainder = rem.value;
			}
		} else {
			shift = leading(d1, 1);
			if (!shift) {
				if (n1 > d1 || n0 >= d0) {
					q0 = 1;
					{
						word diff = n0 - d0;
						n1 = n1 - d1 - (diff > n0);
						n0 = diff;
					}
				} else
					q0 = 0;
				q1 = 0;
				if (remainder) {
					rem.part.lo = n0;
					rem.part.hi = n1;
					*remainder = rem.value;
				}
			} else {
				back = 32 - shift;
				d1 = (d1 << shift) | (d0 >> back);
				d0 <<= shift;
				n2 = n1 >> back;
				n1 = (n1 << shift) | (n0 >> back);
				n0 <<= shift;
				{
					register word rest __asm__("$5");
					DIVIDE(q0, rest, n2, n1, d1, 1, n1);
					__asm__("multu %2,%3" : "=h"(hi), "=l"(lo) : "r"(q0), "r"(d0));
					if (hi > n1 || (hi == n1 && lo > n0)) {
						q0--;
						{
							word diff = lo - d0;
							register word upper __asm__("$3");
							__asm__(".align 3\n\tsubu %0,%1,%2"
								: "=r"(upper)
								: "r"(hi), "r"(d1));
							hi = upper - (diff > lo);
							lo = diff;
						}
					}
					q1 = 0;
					if (remainder) {
						{
							register word diff __asm__("$4") = n0 - lo;
							register word upper __asm__("$3");
							__asm__("subu %0,%1,%2"
								: "=r"(upper)
								: "r"(rest), "r"(hi), "r"(diff));
							n1 = upper - (diff > n0);
							n0 = diff;
						}
						{
							register word bottom __asm__("$5");
							register word tail __asm__("$4") = n0;
							register word top __asm__("$2");
							bottom = n1 << back;
							__asm__("srlv %0,%0,%3\n\tsrlv %1,%2,%3"
								: "+r"(tail), "=r"(top)
								: "r"(n1), "r"(shift), "r"(bottom));
							bottom |= tail;
							rem.part.lo = bottom;
							rem.part.hi = top;
						}
						__asm__(".align 3" : "+r"(rem.value));
						*remainder = rem.value;
					}
				}
			}
		}
	}
	quotient.part.lo = q0;
	quotient.part.hi = q1;
	return quotient.value;
}

wide __umoddi3(wide x, wide y)
{
	wide frame[5];
	__asm__("" : "=m"(frame));
	divide(x, y, frame);
	return frame[0];
}
__asm__(".text\n.align 3");
#endif

#ifdef OBJECT_9
typedef union {
	long long value;
	struct { unsigned int low, high; } words;
} double_word;

long long __muldi3(long long x, long long y)
{
	double_word a, b, product;
	unsigned int low, high;

	a.value = x;
	b.value = y;
	__asm__("multu %2,%3" : "=l"(low), "=h"(high) : "r"(a.words.low), "r"(b.words.low));
	product.words.low = low;
	product.words.high = high;
	product.words.high += a.words.low * b.words.high + a.words.high * b.words.low;
	return product.value;
}
#endif

#ifdef OBJECT_10
extern unsigned long long __fixunsdfdi(double value);

long long __fixdfdi(double value)
{
	if (value < 0)
		return -__fixunsdfdi(-value);
	return __fixunsdfdi(value);
}

/* Linker padding at the end of .text. */
__asm__(".text\n.space 8");
#endif
