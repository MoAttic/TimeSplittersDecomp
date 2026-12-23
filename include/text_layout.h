#ifndef TEXT_LAYOUT_H
#define TEXT_LAYOUT_H

typedef struct {
	int unk00[5];
	int texnum;
} TexInfo;

typedef struct {
	unsigned short w, h;
	unsigned int pad[9];
} TextTexBufEntry;

#endif
