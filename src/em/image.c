/* TimeSplitters (USA) v2.00, em/image.c. */
typedef struct {
	unsigned short magic;
	unsigned short type;
	unsigned short dim;
	unsigned short xsize;
	unsigned short ysize;
	unsigned short zsize;
	unsigned char *buffers[5];
	int dataStart;
	unsigned int *rowstart;
	unsigned int *rowsize;
} RGBHeader;

typedef struct {
	unsigned short w;
	unsigned short h;
	int pow2w;
	int unk08;
	int unk0c;
	int unk10;
	void *data;
	int unk18;
	void *palette;
	int unk20;
	unsigned char flags;
	unsigned char mipmaps;
} Image;

extern int PowerOf2(int x);
extern int fileSize(const char *filename);
extern void fileLoadTo(const char *filename, void *buf, int size);
extern void bcopy(const void *src, void *dst, int len);
extern void exit(int status);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern void *memset(void *s, int c, unsigned int n);
extern void *memAlloc(unsigned int size, int align);
extern void memFree(void *ptr);
extern int sscanf(const char *str, const char *fmt, ...);

extern unsigned char scratchbuffer[];
static unsigned char *bigbuffer = 0;
static unsigned char *downloadbuffer = 0;
static unsigned char palettebuffer[1024];

/**
 * Reorders a 256 color palette into the CSM1 layout by swapping the middle two groups of eight
 * colors in each block.
 *
 * @param src Source palette.
 * @param dst Destination palette.
 */
void MakeCSM1Palette(unsigned int *src, unsigned int *dst) {
    int i = 0;
    int j;
    /* Swap the middle two groups of eight colors in each block. */
    do {
        for (j = 0; j < 8; j++) *dst++ = src[i++];
        i += 8;
        for (j = 8; j < 16; j++) *dst++ = src[i++];
        i -= 16;
        /* Keep the running destination index across the last two groups. */
        j = 16;
        __asm__("" : "+r"(j));
        do {
            *dst++ = src[i++];
            j++;
        } while (j < 24);
        i += 8;
        for (; j < 32; j++) *dst++ = src[i++];
    } while (i < 256);
}

/**
 * Skips the text header of an image after three newlines.
 *
 * @param p Start of the header.
 * @return Pointer to the first raw data byte, or the end of the first 32 bytes when fewer lines
 *     are found.
 */
unsigned char *FindRawData(unsigned char *p) {
    int n = 0;
    if (p < bigbuffer + 32) {
        do {
            if (*p == '\n') {
                n++;
            }
            p++;
        } while (n < 3 && p < bigbuffer + 32);
    }
    return p;
}

/**
 * Parses a text header image and copies its pixels into the download buffer. Palette images get a
 * CSM1 palette and mip images are padded per level.
 *
 * @param filename File name. Not used.
 * @param img Image record to fill.
 * @param fmt Format code from GetFormat, 2 and 4 for plain, 5 for 8 bit paletted, 6 for mipped and
 *     7 for mipped paletted.
 * @note Quirk: an empty asm statement clobbers saved registers to match the original codegen.
 */
void OpenXPM(char *filename, Image *img, int fmt) {
	char kind;
	int maxval, colors, bytes;
	unsigned char *raw, *src, *dst;
	unsigned int i, row, size;
	switch (fmt) {
	case 2:
	case 4:
		bytes = 4;
		sscanf((char *)&bigbuffer[2], "\n%hu\n%hu\n%d", &img->w, &img->h, &maxval);
		img->flags = 0;
		break;
	case 5:
		sscanf((char *)bigbuffer, "Q8\n%hu %hu\n%d %c %d", &img->w, &img->h, &maxval, &kind, &colors);
		bytes = 1;
		{
			register int flag __asm__("$2") = 1;
			img->flags = flag;
		}
		break;
	case 6:
		bytes = 4;
		sscanf((char *)bigbuffer, "M6\n%hd %hd\n%d %c", &img->w, &img->h, &maxval, &img->mipmaps);
		img->flags = 2;
		img->mipmaps -= '0';
		break;
	case 7:
		bytes = 1;
		sscanf((char *)bigbuffer, "M8\n%hd %hd\n%d %c %d %c", &img->w, &img->h, &maxval, &kind,
		       &colors, &img->mipmaps);
		img->flags = 3;
		img->mipmaps -= '0';
		break;
	default:
		bytes = 0;
	}
	__asm__("" : : "r"(img) : "$16", "$17", "$18", "$20", "$21", "$22", "$23", "$30");
	img->pow2w = 1 << PowerOf2(img->w);
	raw = FindRawData(bigbuffer);
	if (img->flags & 1) {
		img->palette = palettebuffer;
		memset(img->palette, 63, 1024);
		MakeCSM1Palette((unsigned int *)raw, img->palette);
		raw += colors * 4;
	}
	img->data = downloadbuffer;
	if (img->flags & 2) {
		if (img->w == (1 << PowerOf2(img->w)))
			PowerOf2(img->h);
		src = raw;
		dst = img->data;
		for (i = 0; i < img->mipmaps; i++) {
			unsigned int h = img->h >> i;
			unsigned int stride = (unsigned int)img->pow2w >> i;
			size = (img->w >> i) * bytes;
			for (row = 0; row < h; row++) {
				memcpy(dst, src, size);
				src += size;
				dst += size;
			}
			for (; size < stride * bytes; size++)
				*dst++ = 15;
			dst = (unsigned char *)(((unsigned int)dst + 127) & ~127u);
		}
	} else {
		src = raw;
		dst = img->data;
		for (row = 0; row < img->h; row++) {
			memcpy(dst, src, img->w * bytes);
			src += img->w * bytes;
			dst += img->w * bytes;
			for (size = img->w * bytes; size < img->pow2w * bytes; size++)
				*dst++ = 127;
		}
	}
}

/**
 * Reads one row of one channel from an SGI image. Run length rows are decoded and plain rows are
 * copied.
 *
 * @param hdr Parsed image header.
 * @param dst Receives the row bytes.
 * @param y Row number.
 * @param z Channel number.
 */
void RGBGetRow(RGBHeader *hdr, unsigned char *dst, int y, int z) {
	if ((hdr->type & 0xff00) == 256) {
		int idx = y + z * hdr->ysize;
		unsigned char *src;
		unsigned char *optr;
		memcpy(hdr->buffers[0], bigbuffer + hdr->rowstart[idx], hdr->rowsize[idx]);
		src = hdr->buffers[0];
		optr = dst;
		while (1) {
			unsigned char pixel = *src++;
			int count = pixel & 0x7f;
			if (!count) {
				return;
			}
			if (pixel & 0x80) {
				while (count--) {
					*optr++ = *src++;
				}
			} else {
				pixel = *src++;
				while (count--) {
					*optr++ = pixel;
				}
			}
		}
	} else {
		memcpy(dst, &bigbuffer[z * hdr->xsize * hdr->ysize + y * hdr->xsize + 512], hdr->xsize);
	}
}

/**
 * Parses an SGI image and converts it to 4 byte pixels in the download buffer. Rows are padded to
 * a power of two width.
 *
 * @param filename File name. Not used.
 * @param img Image record to fill.
 * @note Quirk: exits when allocation fails or the result would exceed 64 KiB.
 */
void OpenRGB(char *filename, Image *img) {
	RGBHeader h;
	int i, y, z;
	int x;
	unsigned char *p;
	memset(&h, 0, sizeof(h));
	memcpy(&h, bigbuffer, 12);
	if (h.magic == 0xda01) {
		h.type = ((h.type & 255) << 8) | (h.type >> 8);
		h.dim = ((h.dim & 255) << 8) | (h.dim >> 8);
		h.xsize = ((h.xsize & 255) << 8) | (h.xsize >> 8);
		h.ysize = ((h.ysize & 255) << 8) | (h.ysize >> 8);
		h.zsize = ((h.zsize & 255) << 8) | (h.zsize >> 8);
	}
	for (i = 0; i <= h.zsize; i++) {
		h.buffers[i] = memAlloc(h.xsize * 256, 0);
		if (!h.buffers[i])
			exit(1);
	}
	if ((h.type & 0xff00) == 256) {
		unsigned int rows = h.ysize * h.zsize;
		x = rows * 4;
		h.rowstart = memAlloc(((unsigned)x + 15) & ~15, 0);
		h.rowsize = memAlloc(((unsigned)x + 15) & ~15, 0);
		if (!h.rowstart || !h.rowsize)
			exit(1);
		h.dataStart = 512 + rows * 8;
		memcpy(h.rowstart, bigbuffer + 512, (unsigned)x);
		memcpy(h.rowsize, bigbuffer + 512 + (unsigned)x, (unsigned)x);
		if (h.magic == 0xda01) {
			unsigned int *a = h.rowstart, *b = h.rowsize;
			x = (unsigned)x >> 2;
			while (x--) {
				unsigned int v = *a;
				*a++ =
				    ((v << 24) | ((v & 0xff00) << 8)) | (((v & 0xff0000) >> 8) | (v >> 24));
				v = *b;
				*b++ =
				    ((v << 24) | ((v & 0xff00) << 8)) | (((v & 0xff0000) >> 8) | (v >> 24));
			}
		}
	}
	img->w = h.xsize;
	img->h = h.ysize;
	img->pow2w = 1 << PowerOf2(img->w);
	p = downloadbuffer;
	if ((unsigned)img->pow2w * h.ysize * 4 > 65536)
		exit(1);
	img->data = p;
	for (y = 0; y < h.ysize; y++) {
		for (z = 0; z < h.zsize; z++)
			RGBGetRow(&h, h.buffers[z + 1], y, z);
		for (x = 0; x < h.xsize; x++) {
			for (z = 0; z < h.zsize; z++) {
				int value = h.buffers[z + 1][x];
				*p++ = z == 3 ? value >> 1 : value;
			}
			if (h.zsize == 3)
				*p++ = 127;
		}
		for (; (unsigned)x < img->pow2w; x++) {
			*p++ = 255;
			*p++ = 255;
			*p++ = 255;
			*p++ = 127;
		}
	}
	if (h.rowsize)
		memFree(h.rowsize);
	if (h.rowstart)
		memFree(h.rowstart);
	for (i = h.zsize; i >= 0; i--)
		memFree(h.buffers[i]);
}


/**
 * Identifies an image format from its first 16 bits.
 *
 * @param hdr Start of the file.
 * @return 1 for SGI, 2 to 7 for the text header formats and 0 when unknown.
 */
int GetFormat(unsigned short *hdr) {
	if (*hdr == 474 || *hdr == 0xda01) {
		return 1;
	}
	switch (*hdr) {
		case 13904:
			return 2;
		case 14416:
			return 3;
		case 13905:
			return 4;
		case 14417:
			return 5;
		case 13901:
			return 6;
		case 14413:
			return 7;
		default:
			return 0;
	}
}

/**
 * Loads an image file into the scratch buffer and identifies its format.
 *
 * @param filename File name.
 * @return Format code from GetFormat.
 */
int ImageGetDetails(char *filename) {
	bigbuffer = scratchbuffer;
	downloadbuffer = scratchbuffer + 0x10480;
	fileLoadTo(filename, bigbuffer, fileSize(filename));
	return GetFormat((unsigned short *)bigbuffer);
}

/**
 * Loads an image file and decodes it into the download buffer. Exits on an unknown format.
 *
 * @param filename File name.
 * @param img Image record to fill.
 */
void ImageLoad(char *filename, Image *img) {
	int fmt = ImageGetDetails(filename);
	*(int *)img = 0;
	img->mipmaps = 1;
	switch (fmt) {
		case 1:
			OpenRGB(filename, img);
			break;
		case 2:
		case 4:
		case 5:
		case 6:
		case 7:
			OpenXPM(filename, img, fmt);
			break;
		case 0:
		case 3:
		default:
			exit(1);
			break;
	}
}

/**
 * Copies an image from memory into the scratch buffer and identifies its format.
 *
 * @param data Image data in memory.
 * @return Format code from GetFormat.
 */
int ImageGetDetailsFromMem(void *data) {
	bigbuffer = scratchbuffer;
	downloadbuffer = scratchbuffer + 0x10480;
	bcopy(data, bigbuffer, 0x10480);
	return GetFormat((unsigned short *)bigbuffer);
}

/**
 * Decodes an image held in memory into the download buffer. Exits on an unknown format.
 *
 * @param data Image data in memory.
 * @param img Image record to fill.
 */
void ImageLoadFromMem(void *data, Image *img) {
	int fmt = ImageGetDetailsFromMem(data);
	*(int *)img = 0;
	img->mipmaps = 1;
	switch (fmt) {
		case 1:
			OpenRGB("mem", img);
			break;
		case 2:
		case 4:
		case 5:
		case 6:
		case 7:
			OpenXPM("mem", img, fmt);
			break;
		case 0:
		case 3:
		default:
			exit(1);
			break;
	}
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
);
