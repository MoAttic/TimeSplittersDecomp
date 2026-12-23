#ifndef FRONT_LAYOUT_H
#define FRONT_LAYOUT_H

typedef struct {
	int val;
	int disp_val;
} GVDisp;

typedef struct {
	int value;
	int min;
	int max;
	int flags;
	GVDisp *disp;
	void (*onchange)(void *, int);
	int unk18;
} FrontGameVar;

typedef struct {
	unsigned short x;
	unsigned short y;
	unsigned short w;
	unsigned short h;
	unsigned short id;
	unsigned short flags;
	void (*gfx)(void *);
	int unk10;
	int unk14;
} Box;

typedef struct {
	void (*tick)(void *);
	void (*init)(void *);
	unsigned short firstbox;
	unsigned short reserved0A;
	void (*draw)(void *);
} PageDef;

typedef struct {
	PageDef *def;
	unsigned short curbox;
	short unk06;
	Box *boxes;
	int numboxes;
} Page;

typedef struct {
	int index;
	Page *pages;
	Box *boxes;
	int flags;
	int repeat_timer;
	int numpages;
	PageDef *nextpage;
	int nextpage_idx;
	int mouse_x;
	int mouse_y;
	void (*unk28)(Box *);
} FrontDef;

#endif
