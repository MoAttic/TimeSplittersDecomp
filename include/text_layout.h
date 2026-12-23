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

typedef struct {
	unsigned int pad0;
	TextTexBufEntry *entries;
} TextTexBuf;
typedef struct {
	void *entries;
	void *extra;
	void *grid;
	int height;
	int texnum;
	int linesize;
} textFont;

#endif
