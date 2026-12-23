#ifndef MCSEQ_LAYOUT_H
#define MCSEQ_LAYOUT_H

typedef struct {
	int labels[8];
} MenuItem;

typedef struct {
	int x0, x1, xc, w, hw;
	int y0, y1, yc, h, hh;
} McseqWindow;

typedef struct {
	int index;
	void *pages;
	void *boxes;
	unsigned int flags;
	int repeat_timer;
	int numpages;
	int nextpage_idx;
	void *nextpage;
} McseqFrontDef;

typedef struct {
	void (*tick)(void *);
	void (*draw)(void *);
	int param;
	int reserved0c;
} McseqPageDef;

typedef struct {
	int rect[4];
	int fill;
	int x, y, w, h;
	int timer;
} McZoomBox;

#endif
