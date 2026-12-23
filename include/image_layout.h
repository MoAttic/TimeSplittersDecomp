#ifndef IMAGE_LAYOUT_H
#define IMAGE_LAYOUT_H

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
	int pow2h;
	int reserved0c;
	int format;
	void *data;
	int clutSize;
	void *palette;
	int clutFormat;
	unsigned char flags;
	unsigned char mipmaps;
} Image;

#endif
