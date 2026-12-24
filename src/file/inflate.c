#include "../../include/inflate.h" /* TimeSplitters (USA) v2.00, file/inflate.c. */
#include "../../include/game_libc.h"
#include "../../include/libgcc2.h"

struct huft;







unsigned int border[20] __attribute__((section(".data"))) = {
	16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15, 0
};
unsigned short cplens[32] __attribute__((section(".data"))) = {
	3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31,
	35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258, 0, 0, 0
};
unsigned short cplext[32] __attribute__((section(".data"))) = {
	0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2,
	3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0, 99, 99, 0
};
unsigned short cpdist[32] __attribute__((section(".data"))) = {
	1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193,
	257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577, 0, 0
};
unsigned short cpdext[32] __attribute__((section(".data"))) = {
	0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6,
	7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13, 0, 0
};
unsigned short mask_bits[20] __attribute__((section(".data"))) = {
	0x0000,
	0x0001, 0x0003, 0x0007, 0x000f, 0x001f, 0x003f, 0x007f, 0x00ff,
	0x01ff, 0x03ff, 0x07ff, 0x0fff, 0x1fff, 0x3fff, 0x7fff, 0xffff, 0, 0, 0
};

int lbits __attribute__((section(".sdata"))) = 9;
int dbits __attribute__((section(".sdata"))) = 6;











unsigned int spadalloc __attribute__((section(".sbss"))) = 0;
unsigned char *inbuf __attribute__((section(".sbss"))) = 0;
int inptr __attribute__((section(".sbss"))) = 0;
unsigned int insize __attribute__((section(".sbss"))) = 0;
unsigned char *slide __attribute__((section(".sbss"))) = 0;
unsigned int outcnt __attribute__((section(".sbss"))) = 0;
int bytes_out __attribute__((section(".sbss"))) = 0;
unsigned char *bufferout __attribute__((section(".sbss"))) = 0;
unsigned int bb __attribute__((section(".sbss"))) = 0;
unsigned int bk __attribute__((section(".sbss"))) = 0;

/**
 * Takes a block from the scratchpad bump allocator used for Huffman tables.
 *
 * @behavior Advances spadalloc by size rounded up to 4 bytes. Calls exit(1) when the new end passes
 * 0x70004000.
 * @param size Number of bytes.
 * @return Start of the block; freed only by allocReset.
 */
void *allocMem(unsigned int size)
{
	unsigned int ptr = spadalloc;
	unsigned int next = ptr + ((size + 3) & 0xfffffffcU);
	spadalloc = next;
	if ((int)next > 0x70004000) {
		exit(1);
	}
	return (void *)ptr;
}

/**
 * Frees every scratchpad block at once.
 *
 * @behavior Sets spadalloc to the scratchpad base 0x70000000.
 */
void allocReset(void)
{
	spadalloc = 0x70000000;
}

/**
 * One entry of a Huffman decoding table.
 * @behavior huftBuild makes the tables and inflateCodes walks them.
 */
struct huft {
	/** 16 literal, 15 end of block, 99 invalid code, above 16 a sub table, else the number of extra bits. */
	unsigned char e;
	/** Number of bits this entry consumes. */
	unsigned char b;
	/** Value of the entry, chosen by e. */
	union {
		/** Literal byte, or the base of a length or distance. */
		unsigned short n;
		/** Next level table. */
		struct huft *t;
	} v;
};
#define NEEDBITS(n) while (k < (n)) { if ((unsigned int)inptr < insize) { b |= (unsigned int)inbuf[inptr++] << k; } else { b |= ~0U << k; } k += 8; }
#define DUMPBITS(n) { b >>= (n); k -= (n); }
void flushOut(void);


#include "../../include/fx.h"
/**
 * Builds multi level Huffman decoding tables from a list of code lengths.
 *
 * @behavior Counts the lengths, checks the code set and allocates linked tables with allocMem.
 * Entry type e is 16 for a literal, 15 for end of block, 99 for an invalid code, above 16 for a sub
 * table of e - 16 bits, else the extra bit count. When all lengths are 0 it stores a null table and
 * 0 bits.
 * @param b Code length of each symbol, 0 to 16.
 * @param n Number of symbols, 1 to 288.
 * @param s Symbols below this value are stored directly.
 * @param d Base values for symbols from s upward; may be null when n equals s.
 * @param e Extra bit counts for those symbols; may be null when n equals s.
 * @param t Receives the root table.
 * @param m Requested root lookup bits; receives the number used.
 * @return 0 on success, 1 for an incomplete set, 2 for an over subscribed set, 3 if allocMem
 * returns null.
 * @hazard Code lengths and n are not range checked against the fixed local arrays.
 */
int huftBuild(unsigned int *b, unsigned int n, unsigned int s, unsigned short *d, unsigned short *e, struct huft **t, int *m)
{
	unsigned int a;
	unsigned int c[17];
	unsigned int f;
	int g;
	int h;
	unsigned int i;
	unsigned int j;
	int k;
	int l;
	unsigned int *p;
	struct huft *q;
	struct huft r;
	struct huft *u[16];
	unsigned int v[288];
	int w;
	unsigned int x[17];
	unsigned int *xp;
	int y;
	unsigned int z;

	memset(c, 0, sizeof(c));
	p = b;
	i = n;
	do {
		c[*p]++;
		p++;
	} while (--i);
	if (c[0] == n) {
		*t = (struct huft *)0;
		*m = 0;
		return 0;
	}

	l = *m;
	for (j = 1; j <= 16; j++)
		if (c[j])
			break;
	k = j;
	if ((unsigned int)l < j)
		l = j;
	for (i = 16; i; i--)
		if (c[i])
			break;
	g = i;
	if ((unsigned int)l > i)
		l = i;
	*m = l;

	for (y = 1 << j; j < i; j++, y <<= 1)
		if ((y -= c[j]) < 0)
			return 2;
	if ((y -= c[i]) < 0)
		return 2;
	c[i] += y;

	x[1] = j = 0;
	p = c + 1;
	xp = x + 2;
	while (--i) {
		*xp++ = (j += *p++);
	}

	p = b;
	i = 0;
	do {
		if ((j = *p++) != 0)
			v[x[j]++] = i;
	} while (++i < n);

	x[0] = i = 0;
	p = v;
	h = -1;
	w = -l;
	u[0] = (struct huft *)0;
	q = (struct huft *)0;
	z = 0;

	for (; k <= g; k++) {
		a = c[k];
		while (a--) {
			while (k > w + l) {
				h++;
				w += l;

				z = (z = g - w) > (unsigned int)l ? l : z;
				if ((f = 1 << (j = k - w)) > a + 1) {
					f -= a + 1;
					xp = c + k;
					while (++j < z) {
						if ((f <<= 1) <= *++xp)
							break;
						f -= *xp;
					}
				}
				z = 1 << j;

				if ((q = (struct huft *)allocMem((z + 1) * sizeof(struct huft))) == (struct huft *)0) {
					return 3;
				}
				*t = q + 1;
				*(t = &(q->v.t)) = (struct huft *)0;
				u[h] = ++q;

				if (h) {
					x[h] = i;
					r.b = (unsigned char)l;
					r.e = (unsigned char)(16 + j);
					r.v.t = q;
					j = i >> (w - l);
					u[h - 1][j] = r;
				}
			}

			r.b = (unsigned char)(k - w);
			if (p >= v + n)
				r.e = 99;
			else if (*p < s) {
				r.e = (unsigned char)(*p < 256 ? 16 : 15);
				r.v.n = (unsigned short)(*p);
				p++;
			} else {
				r.e = (unsigned char)e[*p - s];
				r.v.n = d[*p++ - s];
			}

			f = 1 << (k - w);
			for (j = i >> w; j < z; j += f)
				q[j] = r;

			for (j = 1 << (k - 1); i & j; j >>= 1)
				i ^= j;
			i ^= j;

			while ((i & ((1 << w) - 1)) != x[h]) {
				h--;
				w -= l;
			}
		}
	}

	return y != 0 && g != 1;
}

/**
 * Decodes the literals and back references of one compressed block.
 *
 * @behavior Reads bits from inbuf and writes into the 32 KB window slide, calling flushOut each
 * time it fills. Stores bb, bk and outcnt at end of block. Past the end of input it feeds 1 bits.
 * @param tlp Literal and length table from huftBuild.
 * @param tdp Distance table.
 * @param bl Root lookup bits of the literal table.
 * @param bd Root lookup bits of the distance table.
 * @return 0 at end of block, 1 on an invalid code (bit state not saved).
 */
int inflateCodes(void *tlp, void *tdp, int bl, int bd)
{
	unsigned int e;
	unsigned int n, d;
	unsigned int w;
	struct huft *t;
	unsigned int ml, md;
	unsigned int b;
	unsigned int k;
	struct huft *tl = tlp;
	struct huft *td = tdp;

	b = bb;
	k = bk;
	w = outcnt;
	ml = mask_bits[bl];
	md = mask_bits[bd];
	for (;;) {
		NEEDBITS((unsigned int)bl)
		if ((e = (t = tl + ((unsigned int)b & ml))->e) > 16) {
			do {
				if (e == 99) {
					return 1;
				}
				DUMPBITS(t->b)
				e -= 16;
				NEEDBITS(e)
			} while ((e = (t = t->v.t + ((unsigned int)b & mask_bits[e]))->e) > 16);
		}
		DUMPBITS(t->b)
		if (e == 16) {
			slide[w++] = (unsigned char)t->v.n;
			if (w == 0x8000) {
				outcnt = w;
				flushOut();
				w = 0;
			}
		} else {
			if (e == 15) {
				break;
			}
			NEEDBITS(e)
			n = t->v.n + ((unsigned int)b & mask_bits[e]);
			DUMPBITS(e)
			NEEDBITS((unsigned int)bd)
			if ((e = (t = td + ((unsigned int)b & md))->e) > 16) {
				do {
					if (e == 99) {
						return 1;
					}
					DUMPBITS(t->b)
					e -= 16;
					NEEDBITS(e)
				} while ((e = (t = t->v.t + ((unsigned int)b & mask_bits[e]))->e) > 16);
			}
			DUMPBITS(t->b)
			NEEDBITS(e)
			d = w - t->v.n - ((unsigned int)b & mask_bits[e]);
			DUMPBITS(e)
			do {
				n -= (e = (e = 0x8000 - ((d &= 0x7fff) > w ? d : w)) > n ? n : e);
				if (w - d >= e) {
					memcpy(slide + w, slide + d, e);
					w += e;
					d += e;
				} else {
					do {
						slide[w++] = slide[d++];
					} while (--e);
				}
				if (w == 0x8000) {
					outcnt = w;
					flushOut();
					w = 0;
				}
			} while (n);
		}
	}
	outcnt = w;
	bb = b;
	bk = k;
	return 0;
}
void flushOut(void);

/**
 * Copies an uncompressed block into the window.
 *
 * @behavior Aligns to a byte, reads the 16 bit length and its complement, and moves that many bytes
 * into slide, calling flushOut when full. Updates bb, bk, inptr and outcnt. Calls exit(1) when the
 * complement does not match.
 * @return Always 0.
 */
int inflateStored(void)
{
	unsigned int out = outcnt;
	unsigned int bits = bk;
	unsigned int buffer = bb;
	unsigned int len = bits & 7;

	bits -= len;
	buffer >>= len;

	while (bits < 16) {
		if ((unsigned int)inptr < insize) {
			buffer |= (unsigned int)inbuf[inptr++] << bits;
		} else {
			buffer |= ~0U << bits;
		}
		bits += 8;
	}
	len = buffer & 0xffff;
	bits -= 16;
	buffer >>= 16;

	while (bits < 16) {
		if ((unsigned int)inptr < insize) {
			buffer |= (unsigned int)inbuf[inptr++] << bits;
		} else {
			buffer |= ~0U << bits;
		}
		bits += 8;
	}
	if (len != (~buffer & 0xffff)) {
		exit(1);
	}
	buffer >>= 16;
	bits -= 16;

	while (len--) {
		while (bits < 8) {
			if ((unsigned int)inptr < insize) {
				buffer |= (unsigned int)inbuf[inptr++] << bits;
			} else {
				buffer |= ~0U << bits;
			}
			bits += 8;
		}
		slide[out++] = buffer;
		if (out == 0x8000) {
			outcnt = out;
			flushOut();
			out = 0;
		}
		buffer >>= 8;
		bits -= 8;
	}
	bb = buffer;
	bk = bits;
	outcnt = out;
	return 0;
}

/**
 * Decodes a block coded with the fixed Huffman tables.
 *
 * @behavior Builds the fixed literal and distance tables with huftBuild and runs inflateCodes on
 * them; an incomplete distance set is accepted.
 * @return 0 on success, a huftBuild error code, or 1 when inflateCodes fails.
 */
int inflateFixed(void)
{
	unsigned int lengths[288];
	struct huft *literalTable;
	int literalBits;
	struct huft *distanceTable;
	int distanceBits;
	int i;
	int status;

	for (i = 0; i < 144; i++) {
		lengths[i] = 8;
	}
	for (; i < 256; i++) {
		lengths[i] = 9;
	}
	for (; i < 280; i++) {
		lengths[i] = 7;
	}
	for (; i < 288; i++) {
		lengths[i] = 8;
	}
	literalBits = 7;
	status = huftBuild(lengths, 288, 257, cplens, cplext, &literalTable, &literalBits);
	if (status != 0) {
		return status;
	}
	for (; status < 30; status++) {
		lengths[status] = 5;
	}
	distanceBits = 5;
	status = huftBuild(lengths, 30, 0, cpdist, cpdext, &distanceTable, &distanceBits);
	if (status >= 2) {
		return status;
	}
	return inflateCodes(literalTable, distanceTable, literalBits, distanceBits) != 0;
}

/**
 * Decodes a block that carries its own Huffman tables.
 *
 * @behavior Reads the table sizes and code lengths from the stream, builds the three tables with
 * huftBuild and runs inflateCodes. Calls exit(1) when the literal or distance set is incomplete.
 * @return 0 on success, 1 for bad counts, repeats or codes, or a huftBuild error code.
 */
int inflateDynamic(void)
{
	int i;
	unsigned int j;
	unsigned int l;
	unsigned int m;
	unsigned int n;
	struct huft *tl;
	struct huft *td;
	int bl;
	int bd;
	unsigned int nb;
	unsigned int nl;
	unsigned int nd;
	unsigned int ll[286 + 30];
	unsigned int b;
	unsigned int k;

	b = bb;
	k = bk;
	NEEDBITS(5)
	nl = 257 + ((unsigned int)b & 0x1f);
	DUMPBITS(5)
	NEEDBITS(5)
	nd = 1 + ((unsigned int)b & 0x1f);
	DUMPBITS(5)
	NEEDBITS(4)
	nb = 4 + ((unsigned int)b & 0xf);
	DUMPBITS(4)
	if (nl > 286 || nd > 30) {
		return 1;
	}
	for (j = 0; j < nb; j++) {
		NEEDBITS(3)
		ll[border[j]] = (unsigned int)b & 7;
		DUMPBITS(3)
	}
	for (; j < 19; j++) {
		ll[border[j]] = 0;
	}
	bl = 7;
	if ((i = huftBuild(ll, 19, 19, 0, 0, &tl, &bl)) != 0) {
		return i;
	}
	n = nl + nd;
	m = mask_bits[bl];
	i = l = 0;
	while ((unsigned int)i < n) {
		NEEDBITS((unsigned int)bl)
		j = (td = tl + ((unsigned int)b & m))->b;
		DUMPBITS(j)
		j = td->v.n;
		if (j < 16) {
			ll[i++] = l = j;
		} else if (j == 16) {
			NEEDBITS(2)
			j = 3 + ((unsigned int)b & 3);
			DUMPBITS(2)
			if ((unsigned int)i + j > n) {
				return 1;
			}
			while (j--) {
				ll[i++] = l;
			}
		} else if (j == 17) {
			NEEDBITS(3)
			j = 3 + ((unsigned int)b & 7);
			DUMPBITS(3)
			if ((unsigned int)i + j > n) {
				return 1;
			}
			while (j--) {
				ll[i++] = 0;
			}
			l = 0;
		} else {
			NEEDBITS(7)
			j = 11 + ((unsigned int)b & 0x7f);
			DUMPBITS(7)
			if ((unsigned int)i + j > n) {
				return 1;
			}
			while (j--) {
				ll[i++] = 0;
			}
			l = 0;
		}
	}
	bb = b;
	bk = k;
	bl = lbits;
	if ((i = huftBuild(ll, nl, 257, cplens, cplext, &tl, &bl)) != 0) {
		if (i == 1) {
			exit(1);
		} else {
			return i;
		}
	}
	bd = dbits;
	if ((i = huftBuild(ll + nl, nd, 0, cpdist, cpdext, &td, &bd)) != 0) {
		if (i == 1) {
			exit(1);
		} else {
			return i;
		}
	}
	return inflateCodes(tl, td, bl, bd) != 0;
}

/**
 * Reads one block header and decodes the block.
 *
 * @behavior Takes the final flag and 2 bit type from the stream, updates bb and bk, frees the
 * tables with allocReset and dispatches to the stored, fixed or dynamic decoder. Calls exit(1) on
 * type 3.
 * @param last Receives 1 for the final block, else 0.
 * @return The result of the block decoder, 0 on success.
 */
int inflateBlock(int *last)
{
	unsigned int bits = bk;
	unsigned int buffer = bb;
	unsigned int type;

	while (bits < 1) {
		if ((unsigned int)inptr < insize) {
			buffer |= (unsigned int)inbuf[inptr++] << bits;
		} else {
			buffer |= ~0U << bits;
		}
		bits += 8;
	}
	*last = buffer & 1;
	bits--;
	buffer >>= 1;

	while (bits < 2) {
		if ((unsigned int)inptr < insize) {
			buffer |= (unsigned int)inbuf[inptr++] << bits;
		} else {
			buffer |= ~0U << bits;
		}
		bits += 8;
	}
	type = buffer & 3;
	bits -= 2;
	buffer >>= 2;
	bk = bits;
	bb = buffer;
	allocReset();

	if (type == 2) {
		return inflateDynamic();
	}
	if (type == 0) {
		return inflateStored();
	}
	if (type == 1) {
		return inflateFixed();
	}
	exit(1);
	return 0;
}

/**
 * Writes the pending window bytes to the output buffer.
 *
 * @behavior Copies outcnt bytes of slide to bufferout + bytes_out, adds them to bytes_out and
 * clears outcnt. Does nothing when outcnt is 0.
 * @hazard The size of the output buffer is not checked.
 */
void flushOut(void)
{
	if (outcnt != 0) {
		memcpy(bufferout + bytes_out, slide, outcnt);
		bytes_out += outcnt;
		outcnt = 0;
	}
}

#define HEADER_BYTE() ((unsigned int)inptr < insize ? inbuf[inptr++] : -1)

/**
 * Consumes and validates the gzip header.
 *
 * @behavior Advances inptr past the header, skipping the extra field and file name. Calls exit(1)
 * on a wrong magic, a method other than 8, or flag bit 0x20, 0x02 or 0x10.
 * @hazard Reads past the end give 0xff, so an unterminated file name loops forever.
 */
void getHeader(void)
{
	unsigned char magic[2];
	unsigned char flags;

	magic[0] = HEADER_BYTE();
	magic[1] = HEADER_BYTE();
	if (magic[0] != 0x1f || magic[1] != 0x8b) {
		exit(1);
	}
	if (HEADER_BYTE() != 8) {
		exit(1);
	}
	flags = HEADER_BYTE();
	if (flags & 0x20) {
		exit(1);
	}
	if (flags & 2) {
		exit(1);
	}

	(void)HEADER_BYTE();
	(void)HEADER_BYTE();
	(void)HEADER_BYTE();
	(void)HEADER_BYTE();
	(void)HEADER_BYTE();
	(void)HEADER_BYTE();

	if (flags & 4) {
		unsigned int len = HEADER_BYTE();
		len |= (unsigned int)HEADER_BYTE() << 8;
		while (len--) {
			(void)HEADER_BYTE();
		}
	}
	if (flags & 8) {
		while (HEADER_BYTE() != 0) {
		}
	}
	if (flags & 0x10) {
		exit(1);
	}
}

#undef HEADER_BYTE

/**
 * Decodes every block of the deflate stream.
 *
 * @behavior Clears outcnt, bk and bb, runs inflateBlock until the final block, rewinds inptr over
 * unused whole bytes and calls flushOut. Calls exit(1) on a decoding error.
 * @return Always 0.
 */
int inflateData(void)
{
	int e;
	outcnt = 0;
	bk = 0;
	bb = 0;
	do {
		if (inflateBlock(&e) != 0) {
			exit(1);
		}
	} while (!e);
	while (bk >= 8) {
		bk -= 8;
		inptr--;
	}
	flushOut();
	return 0;
}

/**
 * Inflates a gzip image into a buffer.
 *
 * @behavior Sets the inflater globals, using scratchbuffer as the window, then calls getHeader and
 * inflateData. The gzip trailer is not read or checked.
 * @param in Compressed gzip data.
 * @param len Number of compressed bytes.
 * @param out Destination, which MUST be large enough for the inflated data.
 * @return Number of bytes written to out.
 */
int fileInflate(unsigned char *in, int len, unsigned char *out)
{
	bufferout = out;
	inbuf = in;
	slide = scratchbuffer;
	insize = len;
	bytes_out = 0;
	outcnt = 0;
	inptr = 0;
	getHeader();
	inflateData();
	return bytes_out;
}
