#ifndef TEXT_LAYOUT_H
#define TEXT_LAYOUT_H

typedef struct {
	int hdr[5];
	int texnum;
} TexInfo;

typedef struct {
	unsigned short w, h;
	unsigned int pad[9];
} TextTexBufEntry;

#endif
