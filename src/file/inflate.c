/* TimeSplitters (USA) v2.00, file/inflate.c. */
extern void exit(int code);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern unsigned char scratchbuffer[];

extern int huft_build(unsigned int *, unsigned int, unsigned int, unsigned short *, unsigned short *, void **, int *);
extern int inflate_codes(void *, void *, int, int);
extern int inflate_stored(void);
extern int inflate_fixed(void);
extern int inflate_dynamic(void);
extern int inflate_block(int *e);
extern void GetHeader(void);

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

extern unsigned int spadalloc;
extern unsigned char *inbuf;
extern int inptr;
extern unsigned int insize;
extern unsigned char *slide;
extern unsigned int outcnt;
extern int bytes_out;
extern unsigned char *bufferout;
extern unsigned int bb;
extern unsigned int bk;

__asm__(
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl spadalloc\nspadalloc:\n\t.space 4\n"
	"\t.globl inbuf\ninbuf:\n\t.space 4\n"
	"\t.globl inptr\ninptr:\n\t.space 4\n"
	"\t.globl insize\ninsize:\n\t.space 4\n"
	"\t.globl slide\nslide:\n\t.space 4\n"
	"\t.globl outcnt\noutcnt:\n\t.space 4\n"
	"\t.globl bytes_out\nbytes_out:\n\t.space 4\n"
	"\t.globl bufferout\nbufferout:\n\t.space 4\n"
	"\t.globl bb\nbb:\n\t.space 4\n"
	"\t.globl bk\nbk:\n\t.space 4\n"
	"\t.popsection\n"
);

void *AllocMem(unsigned int size)
{
	unsigned int ptr = spadalloc;
	unsigned int next = ptr + ((size + 3) & 0xfffffffcU);
	spadalloc = next;
	if ((int)next > 0x70004000) {
		exit(1);
	}
	return (void *)ptr;
}

void AllocReset(void)
{
	spadalloc = 0x70000000;
}

__asm__(".include \"asm/fn/huft_build.s\"");
__asm__(".include \"asm/fn/inflate_codes.s\"");
void FlushOut(void);

int inflate_stored(void)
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
			FlushOut();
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

int inflate_fixed(void)
{
	unsigned int lengths[288];
	void *literalTable;
	int literalBits;
	void *distanceTable;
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
	status = huft_build(lengths, 288, 257, cplens, cplext, &literalTable, &literalBits);
	if (status != 0) {
		return status;
	}
	for (; status < 30; status++) {
		lengths[status] = 5;
	}
	distanceBits = 5;
	status = huft_build(lengths, 30, 0, cpdist, cpdext, &distanceTable, &distanceBits);
	if (status >= 2) {
		return status;
	}
	return inflate_codes(literalTable, distanceTable, literalBits, distanceBits) != 0;
}

__asm__(".include \"asm/fn/inflate_dynamic.s\"");

int inflate_block(int *last)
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
	AllocReset();

	if (type == 2) {
		return inflate_dynamic();
	}
	if (type == 0) {
		return inflate_stored();
	}
	if (type == 1) {
		return inflate_fixed();
	}
	exit(1);
	return 0;
}

void FlushOut(void)
{
	if (outcnt != 0) {
		memcpy(bufferout + bytes_out, slide, outcnt);
		bytes_out += outcnt;
		outcnt = 0;
	}
}

#define HEADER_BYTE() ((unsigned int)inptr < insize ? inbuf[inptr++] : -1)

void GetHeader(void)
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

int Inflate(void)
{
	int e;
	outcnt = 0;
	bk = 0;
	bb = 0;
	do {
		if (inflate_block(&e) != 0) {
			exit(1);
		}
	} while (!e);
	while (bk >= 8) {
		bk -= 8;
		inptr--;
	}
	FlushOut();
	return 0;
}

int fileInflate(unsigned char *in, int len, unsigned char *out)
{
	bufferout = out;
	inbuf = in;
	slide = scratchbuffer;
	insize = len;
	bytes_out = 0;
	outcnt = 0;
	inptr = 0;
	GetHeader();
	Inflate();
	return bytes_out;
}
