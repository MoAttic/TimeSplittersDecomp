#ifndef IMAGE_LAYOUT_H
#define IMAGE_LAYOUT_H

/**
 * Header and decode work area of an SGI image being converted.
 * @behavior A stack record in openRgb: the first 12 bytes are copied from the file and byte swapped, the rest are
 * temporary tables allocated and freed there.
 * @hazard buffers has 5 slots and openRgb fills zsize + 1 of them without a check; images MUST NOT have more than 4
 * channels.
 */
typedef struct {
	/** File magic; 0xda01 means the header words need byte swapping. */
	unsigned short magic;
	/** Storage and bytes per channel; a high byte of 1 means run length encoded rows. */
	unsigned short type;
	/** Dimension count; swapped but not used. */
	unsigned short dim;
	/** Width in pixels. */
	unsigned short xsize;
	/** Height in pixels. */
	unsigned short ysize;
	/** Number of channels. */
	unsigned short zsize;
	/** Owned row buffers: entry 0 holds compressed input, entries 1 to zsize one decoded channel row each. */
	unsigned char *buffers[5];
	/** Offset of the pixel data in an encoded file; stored but not read. */
	int dataStart;
	/** Owned table of compressed row offsets, ysize times zsize entries. */
	unsigned int *rowstart;
	/** Owned table of compressed row lengths. */
	unsigned int *rowsize;
} RGBHeader;

/**
 * Decoded texture image produced by the image loader.
 * @behavior The caller supplies the record to imageLoad or imageLoadFromMem. Pixel and palette pointers refer to shared
 * static scratch storage, valid only until the next load.
 * @note openRgb does not set flags, so an SGI load keeps the value already in the record.
 */
typedef struct {
	/** Width in pixels. */
	unsigned short w;
	/** Height in pixels. */
	unsigned short h;
	/** Width rounded up to a power of two; the row stride in pixels. */
	int pow2w;
	/** Not set by the loader and not accessed through this type. */
	int pow2h;
	/**
	 * Nonzero clamps the texture vertically. The record is the EmImage of a texture slot: emLoadTexture writes this before
	 * loading and the loader leaves it alone.
	 */
	int clampT;
	/** Not accessed through this type. */
	int format;
	/** Pixel data; 4 bytes per pixel, or 1 for paletted images, mip levels 128-byte aligned. Not owned. */
	void *data;
	/** Not accessed through this type. */
	int clutSize;
	/** 256-entry palette in CSM1 order for paletted images. Not owned. */
	void *palette;
	/** Not accessed through this type. */
	int clutFormat;
	/** 1 paletted, 2 mipmapped. */
	unsigned char flags;
	/** Number of mip levels, at least 1. */
	unsigned char mipmaps;
} Image;

#endif
