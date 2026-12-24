#include "../../../include/libgcc2.h"
#include "../../../include/findfp.h"
#ifdef OBJECT_0

/**
 * Run the static destructors of the program.
 * @behavior Calls each entry after the first word of the destructor list until a null entry. The
 * position is kept, so a re-entrant call MUST NOT run an entry twice.
 */
void __do_global_dtors(void)
{
	static initializer *p __attribute__((section(".data"))) = __DTOR_LIST__ + 1;

	while (*p) {
		p++;
		(*(p - 1))();
	}
}


/**
 * Run the static constructors of the program.
 * @behavior Takes the count from the first word of the constructor list, or counts up to the null
 * entry when that word is -1, then calls the entries from last to first.
 */
void __do_global_ctors(void)
{
	unsigned long nptrs = (unsigned long)__CTOR_LIST__[0];
	int i;

	if (nptrs == (unsigned long)-1)
		for (nptrs = 0; __CTOR_LIST__[nptrs + 1]; nptrs++)
			;
	do {
		for (i = nptrs; i; i--)
			__CTOR_LIST__[i]();
	} while (0);
}

/**
 * Start the C++ runtime before main.
 * @behavior Runs the static constructors on the first call only; later calls MUST do nothing.
 */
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
/* The linker fills these: each list starts with its count word and ends with a null entry. */
void (*__CTOR_LIST__[2])(void) __attribute__((section(".sbss")));
void (*__DTOR_LIST__[2])(void) __attribute__((section(".sbss")));
#endif

#if defined(OBJECT_2) || defined(OBJECT_6) || defined(OBJECT_7) || defined(OBJECT_8) || defined(OBJECT_9)
typedef unsigned int word;
typedef unsigned long long wide;

/**
 * A 64 bit value seen as two 32 bit words.
 * @behavior Splits and joins double words without 64 bit shifts in the source. The layout is
 * little endian.
 */
typedef union {
	/** The two halves, low word first. */
	struct {
		/** Bits 0 to 31. */
		int low;
		/** Bits 32 to 63; carries the sign. */
		int high;
	} part;
	/** The whole signed value. */
	long long value;
} double_word;

/* The compiler cannot keep the two result words of one unsigned multiply apart, so this stays the GCC instruction. */
#define umul_ppmm(w1, w0, u, v) \
	__asm__("multu %2,%3" : "=l"(w0), "=h"(w1) : "d"(u), "d"(v))
#endif

#if defined(OBJECT_2) || defined(OBJECT_6) || defined(OBJECT_7) || defined(OBJECT_8)
#define TWICE(n) n, n
#define FOUR(n) TWICE(n), TWICE(n)
#define EIGHT(n) FOUR(n), FOUR(n)
#define SIXTEEN(n) EIGHT(n), EIGHT(n)
#define THIRTY_TWO(n) SIXTEEN(n), SIXTEEN(n)
#define SIXTY_FOUR(n) THIRTY_TWO(n), THIRTY_TWO(n)

/* Bit length of each byte value. */
static const unsigned char __clz_tab[256] = {
	0, 1, TWICE(2), FOUR(3), EIGHT(4), SIXTEEN(5), THIRTY_TWO(6),
	SIXTY_FOUR(7), SIXTY_FOUR(8), SIXTY_FOUR(8)
};

#define WORD_BITS 32
#define HALF_BASE (1L << 16)
#define LOW_HALF(t) ((word)(t) % HALF_BASE)
#define HIGH_HALF(t) ((word)(t) / HALF_BASE)

#define count_leading_zeros(count, x) \
	do { \
		word xr = (x); \
		word a; \
		if (WORD_BITS <= 32) \
			a = xr < (1 << 16) ? (xr < (1 << 8) ? 0 : 8) : (xr < (1 << 24) ? 16 : 24); \
		else \
			for (a = 32 - 8; a > 0; a -= 8) \
				if (((xr >> a) & 0xff) != 0) \
					break; \
		(count) = 32 - (__clz_tab[xr >> a] + a); \
	} while (0)

#define udiv_qrnnd(q, r, n1, n0, d) \
	do { \
		word divisor_high, divisor_low, quotient_high, quotient_low; \
		word rest_high, rest_low, product; \
		divisor_high = HIGH_HALF(d); \
		divisor_low = LOW_HALF(d); \
		rest_high = (n1) % divisor_high; \
		quotient_high = (n1) / divisor_high; \
		product = (word)quotient_high * divisor_low; \
		rest_high = rest_high * HALF_BASE | HIGH_HALF(n0); \
		if (rest_high < product) { \
			quotient_high--, rest_high += (d); \
			if (rest_high >= (d)) \
				if (rest_high < product) \
					quotient_high--, rest_high += (d); \
		} \
		rest_high -= product; \
		rest_low = rest_high % divisor_high; \
		quotient_low = rest_high / divisor_high; \
		product = (word)quotient_low * divisor_low; \
		rest_low = rest_low * HALF_BASE | LOW_HALF(n0); \
		if (rest_low < product) { \
			quotient_low--, rest_low += (d); \
			if (rest_low >= (d)) \
				if (rest_low < product) \
					quotient_low--, rest_low += (d); \
		} \
		rest_low -= product; \
		(q) = (word)quotient_high * HALF_BASE | quotient_low; \
		(r) = rest_low; \
	} while (0)

#define sub_ddmmss(sh, sl, ah, al, bh, bl) \
	do { \
		word x; \
		x = (al) - (bl); \
		(sh) = (ah) - (bh) - (x > (al)); \
		(sl) = x; \
	} while (0)

#ifdef OBJECT_6
/* Marks $2 dead after the quotient correction, which lets the compiler fill the delay slot of the branch before it. */
#define END_CORRECTION() __asm__("" : : : "$2")
#else
#define END_CORRECTION()
#endif

/**
 * Divide two unsigned 64 bit integers.
 * @behavior Long division in 16 bit digits after normalizing the divisor by its leading zero
 * count. A zero divisor MUST trap through a divide by zero.
 * @param n Dividend; any 64 bit value.
 * @param d Divisor; 0 traps.
 * @param rp Receives the remainder; MAY be NULL to skip it.
 * @return The quotient, rounded toward zero.
 */
static inline wide __udivmoddi4(wide n, wide d, wide *rp)
{
	double_word ww;
	double_word nn, dd;
	double_word rr;
	word d0, d1, n0, n1, n2;
	word q0, q1;
	word b, bm;

	nn.value = n;
	dd.value = d;

	d0 = dd.part.low;
	d1 = dd.part.high;
	n0 = nn.part.low;
	n1 = nn.part.high;

	if (d1 == 0) {
		if (d0 > n1) {
			count_leading_zeros(bm, d0);
			if (bm != 0) {
				d0 = d0 << bm;
				n1 = (n1 << bm) | (n0 >> (32 - bm));
				n0 = n0 << bm;
			}
			udiv_qrnnd(q0, n0, n1, n0, d0);
			q1 = 0;
		} else {
			if (d0 == 0)
				d0 = 1 / d0;
			count_leading_zeros(bm, d0);
			if (bm == 0) {
				n1 -= d0;
				q1 = 1;
			} else {
				b = 32 - bm;
				d0 = d0 << bm;
				n2 = n1 >> b;
				n1 = (n1 << bm) | (n0 >> b);
				n0 = n0 << bm;
				udiv_qrnnd(q1, n1, n2, n1, d0);
			}
			udiv_qrnnd(q0, n0, n1, n0, d0);
		}
		if (rp != 0) {
			rr.part.low = n0 >> bm;
			rr.part.high = 0;
			*rp = rr.value;
		}
	} else {
		if (d1 > n1) {
			q0 = 0;
			q1 = 0;
			if (rp != 0) {
				rr.part.low = n0;
				rr.part.high = n1;
				*rp = rr.value;
			}
		} else {
			count_leading_zeros(bm, d1);
			if (bm == 0) {
				if (n1 > d1 || n0 >= d0) {
					q0 = 1;
					sub_ddmmss(n1, n0, n1, n0, d1, d0);
				} else
					q0 = 0;
				q1 = 0;
				if (rp != 0) {
					rr.part.low = n0;
					rr.part.high = n1;
					*rp = rr.value;
				}
			} else {
				word m1, m0;

				b = 32 - bm;
				d1 = (d1 << bm) | (d0 >> b);
				d0 = d0 << bm;
				n2 = n1 >> b;
				n1 = (n1 << bm) | (n0 >> b);
				n0 = n0 << bm;
				udiv_qrnnd(q0, n1, n2, n1, d1);
				umul_ppmm(m1, m0, q0, d0);
				if (m1 > n1 || (m1 == n1 && m0 > n0)) {
					q0--;
					sub_ddmmss(m1, m0, m1, m0, d1, d0);
				}
				END_CORRECTION();
				q1 = 0;
				if (rp != 0) {
					sub_ddmmss(n1, n0, n1, n0, m1, m0);
					rr.part.low = (n1 << b) | (n0 >> bm);
					rr.part.high = n1 >> bm;
					*rp = rr.value;
				}
			}
		}
	}

	/* The empty loop keeps the compiler from moving the quotient assembly into the paths above. */
	do {
	} while (0);
	ww.part.low = q0;
	ww.part.high = q1;
	return ww.value;
}
#endif

#if defined(OBJECT_2) || defined(OBJECT_6)
/**
 * Negate a signed 64 bit integer.
 * @behavior Negates the low word and borrows into the high word. The most negative value MUST come
 * back unchanged.
 * @param u Any 64 bit value.
 * @return -u modulo 2^64.
 */
static inline long long __negdi2(long long u)
{
	double_word w;
	double_word uu;

	uu.value = u;
	w.part.low = -uu.part.low;
	w.part.high = -uu.part.high - ((word)w.part.low > 0);
	return w.value;
}
#endif

#ifdef OBJECT_2
/**
 * Divide two signed 64 bit integers.
 * @behavior Divides the magnitudes and negates the quotient when exactly one operand is negative.
 * @param u Dividend; any 64 bit value.
 * @param v Divisor; 0 traps.
 * @return The quotient, rounded toward zero.
 */
long long __divdi3(long long u, long long v)
{
	int c = 0;
	double_word uu, vv;
	long long w;

	uu.value = u;
	vv.value = v;
	if (uu.part.high < 0)
		c = ~c, uu.value = __negdi2(uu.value);
	if (vv.part.high < 0)
		c = ~c, vv.value = __negdi2(vv.value);
	w = __udivmoddi4(uu.value, vv.value, (wide *)0);
	if (c)
		w = __negdi2(w);
	return w;
}
#endif

#ifdef OBJECT_3

/**
 * End the program.
 * @behavior Runs the static destructors, flushes and closes the standard streams, then enters the
 * kernel exit. It MUST NOT return.
 * @param status Exit code passed to the kernel.
 */
void exit(int status)
{
	__do_global_dtors();
	_cleanup();
	_exit(status);
}
#endif

#ifdef OBJECT_4
/**
 * Convert a double to an unsigned 64 bit integer.
 * @behavior Extracts the high word by scaling with 2^-32, then adds or subtracts the signed rest
 * to form the low word.
 * @param value Value to convert; SHOULD be below 2^64. Negative input gives 0.
 * @return value truncated toward zero.
 */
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

#endif

#ifdef OBJECT_5
/**
 * Convert a signed 64 bit integer to double.
 * @behavior Scales the signed high word by 2^32 and adds the unsigned low word.
 * @param value Any 64 bit value.
 * @return The nearest representable double.
 */
double __floatdidf(long long value)
{
	double high = (int)(value >> 32);

	high *= 65536.0;
	high *= 65536.0;
	return high + (unsigned int)(value & 0xffffffffULL);
}
#endif

#ifdef OBJECT_6
/**
 * Remainder of a signed 64 bit division.
 * @behavior Divides the magnitudes. The remainder takes the sign of the dividend.
 * @param u Dividend; any 64 bit value.
 * @param v Divisor; 0 traps.
 * @return u - (u / v) * v.
 */
long long __moddi3(long long u, long long v)
{
	int c = 0;
	double_word uu, vv;
	/* Only w[0] is used; the array gives the frame its retail size. */
	wide w[5];

	uu.value = u;
	vv.value = v;
	if (uu.part.high < 0)
		c = ~c, uu.value = __negdi2(uu.value);
	if (vv.part.high < 0)
		vv.value = __negdi2(vv.value);
	(void)__udivmoddi4(uu.value, vv.value, w);
	if (c)
		w[0] = __negdi2(w[0]);
	return w[0];
}
#endif

#ifdef OBJECT_7
/**
 * Quotient of an unsigned 64 bit division.
 * @behavior Divides without computing the remainder.
 * @param n Dividend; any 64 bit value.
 * @param d Divisor; 0 traps.
 * @return n / d.
 */
wide __udivdi3(wide n, wide d)
{
	/* Never used; it gives the frame its retail size. */
	wide reserved[2];

	return __udivmoddi4(n, d, (wide *)0);
}
#endif

#ifdef OBJECT_8
/**
 * Remainder of an unsigned 64 bit division.
 * @behavior Divides and keeps only the remainder.
 * @param u Dividend; any 64 bit value.
 * @param v Divisor; 0 traps.
 * @return u % v.
 */
wide __umoddi3(wide u, wide v)
{
	/* Only w[0] is used; the array gives the frame its retail size. */
	wide w[5];

	(void)__udivmoddi4(u, v, w);
	return w[0];
}
#endif

#ifdef OBJECT_9
/**
 * Multiply two 64 bit integers.
 * @behavior Forms the full product of the low words and adds both cross products to its high word,
 * keeping the low 64 bits.
 * @param u First factor; any 64 bit value.
 * @param v Second factor; any 64 bit value.
 * @return u * v modulo 2^64.
 */
long long __muldi3(long long u, long long v)
{
	double_word w;
	double_word uu, vv;

	uu.value = u;
	vv.value = v;
	umul_ppmm(w.part.high, w.part.low, (word)uu.part.low, (word)vv.part.low);
	w.part.high += ((word)uu.part.low * (word)vv.part.high + (word)uu.part.high * (word)vv.part.low);
	return w.value;
}
#endif

#ifdef OBJECT_10

/**
 * Convert a double to a signed 64 bit integer.
 * @behavior Converts the magnitude as unsigned and restores the sign.
 * @param value Value to convert; its magnitude SHOULD be below 2^63.
 * @return value truncated toward zero.
 */
long long __fixdfdi(double value)
{
	if (value < 0)
		return -__fixunsdfdi(-value);
	return __fixunsdfdi(value);
}
#endif
