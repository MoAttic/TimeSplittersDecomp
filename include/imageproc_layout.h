#ifndef IMAGEPROC_LAYOUT_H
#define IMAGEPROC_LAYOUT_H

typedef struct {
	unsigned short qwc;
	unsigned char pad2;
	unsigned char id;
	unsigned int next;
	unsigned int pad8[2];
} DmaTag;

typedef struct {
	int x1;
	int x2;
	int unk08;
	int unk0c;
	int cx;
	int y1;
	int y2;
	int unk1c;
	int w;
	int cy;
} Window;

#endif
