#ifndef IMAGEPROC_LAYOUT_H
#define IMAGEPROC_LAYOUT_H

typedef struct {
	unsigned short qwc;
	unsigned char pad2;
	unsigned char id;
	unsigned int next;
	unsigned int pad8[2];
} DmaTag;

#endif
