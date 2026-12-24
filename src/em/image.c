#include "../../include/image_layout.h"
#include "../../include/image.h"
/* TimeSplitters (USA) v2.00, em/image.c. */
#include "../../include/game_libc.h"
#include "../../include/libc_stdio.h"
#include "../../include/libgcc2.h"
#include "../../include/misc.h"
#include "../../include/fx.h"
void bcopy(const void *src, void *dst, int len);


static unsigned char *bigbuffer = 0;
static unsigned char *downloadbuffer = 0;
static unsigned char palettebuffer[1024];

/**
 * Reorders a 256 color palette into the GS CSM1 layout.
 *
 * @behavior Copies every block of 32 colors with its second and third groups of 8 swapped.
 * @param src 256 source colors
 * @param dst receives 256 colors; MUST NOT overlap `src`
 */
void makeCsm1Palette(unsigned int *src, unsigned int *dst) {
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
 * Skips the three line text header of an image.
 *
 * @behavior Scans forward for the third newline, not past the first 32 bytes of the load buffer.
 * @param p position within those bytes
 * @return the byte after the third newline, or the 32 byte limit when fewer are found
 */
unsigned char *findRawData(unsigned char *p) {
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
 * Decodes a text header image into the download buffer.
 *
 * @behavior Reads size and options, builds a CSM1 palette for paletted forms and copies the
 *   pixels, padding rows to a power of two width; mip levels are padded once each and aligned to
 *   128.
 * @param filename ignored
 * @param img receives size, flags, mip count, data and palette pointers
 * @param fmt getImageFormat code 2, 4, 5 (paletted), 6 (mipped) or 7 (mipped paletted); plain
 *   forms use 4 bytes per pixel
 * @note 256 palette entries are read even when the header lists fewer.
 */
void openXpm(char *filename, Image *img, int fmt) {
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
	img->pow2w = 1 << powerOf2(img->w);
	raw = findRawData(bigbuffer);
	if (img->flags & 1) {
		img->palette = palettebuffer;
		memset(img->palette, 63, 1024);
		makeCsm1Palette((unsigned int *)raw, img->palette);
		raw += colors * 4;
	}
	img->data = downloadbuffer;
	if (img->flags & 2) {
		if (img->w == (1 << powerOf2(img->w)))
			powerOf2(img->h);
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
 * Reads one channel row of an SGI image from the load buffer.
 *
 * @behavior Expands a run length encoded row, or copies a stored one.
 * @param hdr parsed header with offset tables and a work buffer
 * @param dst receives the row
 * @param y row number
 * @param z channel number
 * @hazard Encoded run lengths are not checked against the row size.
 */
void rgbGetRow(RGBHeader *hdr, unsigned char *dst, int y, int z) {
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
 * Decodes an SGI image into 4 byte pixels in the download buffer.
 *
 * @behavior Parses the header, interleaves the channels, halves alpha or supplies 127 for three
 *   channels and pads rows with opaque white to a power of two width.
 * @param filename ignored
 * @param img receives size and data pointer
 * @note Exits when an allocation fails or the output would exceed 65536 bytes.
 * @hazard Assumes 3 or 4 channels; the channel count is not checked.
 */
void openRgb(char *filename, Image *img) {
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
	img->pow2w = 1 << powerOf2(img->w);
	p = downloadbuffer;
	if ((unsigned)img->pow2w * h.ysize * 4 > 65536)
		exit(1);
	img->data = p;
	for (y = 0; y < h.ysize; y++) {
		for (z = 0; z < h.zsize; z++)
			rgbGetRow(&h, h.buffers[z + 1], y, z);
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
 * Identifies an image format from its first two bytes.
 *
 * @behavior Reads the header only.
 * @param hdr start of the image
 * @return 1 for SGI, 2 P6, 3 P8, 4 Q6, 5 Q8, 6 M6, 7 M8, or 0 when unknown
 */
int getImageFormat(unsigned short *hdr) {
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
 * Loads an image file for decoding and identifies its format.
 *
 * @behavior Loads the whole file into scratchbuffer and places the download buffer 0x10480 bytes
 *   above it.
 * @param filename file path
 * @return the getImageFormat code
 * @hazard A file larger than 0x10480 bytes runs into the download buffer.
 */
int imageGetDetails(char *filename) {
	bigbuffer = scratchbuffer;
	downloadbuffer = scratchbuffer + 0x10480;
	fileLoadTo(filename, bigbuffer, fileSize(filename));
	return getImageFormat((unsigned short *)bigbuffer);
}

/**
 * Loads and decodes an image file.
 *
 * @behavior Fills the image record and leaves pixels in the shared download buffer, which the next
 *   load overwrites.
 * @param filename file path
 * @param img image record to fill
 * @note Calls exit(1) on an unknown or P8 file.
 */
void imageLoad(char *filename, Image *img) {
	int fmt = imageGetDetails(filename);
	*(int *)img = 0;
	img->mipmaps = 1;
	switch (fmt) {
		case 1:
			openRgb(filename, img);
			break;
		case 2:
		case 4:
		case 5:
		case 6:
		case 7:
			openXpm(filename, img, fmt);
			break;
		case 0:
		case 3:
		default:
			exit(1);
			break;
	}
}

/**
 * Stages an in-memory image for decoding and identifies its format.
 *
 * @behavior Copies a fixed 0x10480 bytes into scratchbuffer and sets the download buffer above it.
 * @param data image data; 0x10480 bytes MUST be readable
 * @return the getImageFormat code
 */
int imageGetDetailsFromMem(void *data) {
	bigbuffer = scratchbuffer;
	downloadbuffer = scratchbuffer + 0x10480;
	bcopy(data, bigbuffer, 0x10480);
	return getImageFormat((unsigned short *)bigbuffer);
}

/**
 * Decodes an image that is already in memory.
 *
 * @behavior Fills the image record and leaves pixels in the shared download buffer, which the next
 *   load overwrites.
 * @param data image data, staged as by imageGetDetailsFromMem
 * @param img image record to fill
 * @note Calls exit(1) on an unknown or P8 image.
 */
void imageLoadFromMem(void *data, Image *img) {
	int fmt = imageGetDetailsFromMem(data);
	*(int *)img = 0;
	img->mipmaps = 1;
	switch (fmt) {
		case 1:
			openRgb("mem", img);
			break;
		case 2:
		case 4:
		case 5:
		case 6:
		case 7:
			openXpm("mem", img, fmt);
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
