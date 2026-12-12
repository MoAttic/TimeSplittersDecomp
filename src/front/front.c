/* TimeSplitters (USA) v2.00, front/front.c. */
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
} GameVar;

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
	int unk08;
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
	unsigned int flags;
	int repeat_timer;
	int numpages;
	int nextpage_idx;
	Page *nextpage;
	int mouse_x;
	int mouse_y;
	void (*unk28)(Box *);
} FrontDef;

extern int cur_language;
extern char **languages[];
extern unsigned int fptodp(float f);
extern char *vafmt(const char *fmt, ...);
extern void *memset(void *s, int c, unsigned int n);

extern FrontDef *front;

#if defined(VERSION_US_1_1)
__asm__(".pushsection .sdata,\"aw\",@progbits\n.set gvFmtFloatName, . + 0x2c\n.set gvFmtFloat, . + 0x34\n.set gvFmtIntName, . + 0x3c\n.set gvFmtInt, . + 0x44\n.popsection");
__asm__(".include \"asm/data/front/front.c.0/sdata.s\"");
#elif defined(VERSION_EU)
__asm__(".pushsection .sdata,\"aw\",@progbits\n.set gvFmtFloatName, . + 0x4\n.set gvFmtFloat, . + 0xc\n.set gvFmtIntName, . + 0x14\n.set gvFmtInt, . + 0x1c\n.popsection");
__asm__(".include \"asm/data/front/front.c.0/sdata.s\"");
#else
__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	".set gvFmtFloatName, . + 0x4\n"
	".set gvFmtFloat, . + 0xc\n"
	".set gvFmtIntName, . + 0x14\n"
	".set gvFmtInt, . + 0x1c\n"
	"\t.word 0x00000000, 0x66332e25, 0x00732520, 0x66332e25\n"
	"\t.word 0x00000000, 0x25206425, 0x00000073, 0x00006425\n"
	"\t.popsection\n"
	".pushsection .sdata.p1,\"aw\",@progbits\n"
	"\t.align 2\n"
	"\t.globl front\n"
	"front:\n"
	"\t.word 0x00000000\n"
	"\t.popsection\n"
);
#endif

__asm__(
	".pushsection .lit4,\"aw\",@progbits\n"
	"\t.word 0x3dcccccd, 0x3dcccccd, 0x3dcccccd, 0x3dcccccd\n"
	"\t.word 0x3dcccccd, 0x3dcccccd\n"
	"\t.popsection\n"
);

#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/front.c.0/data.s\"");
extern GVDisp disp_off[2];
extern GVDisp disp_none[2];
extern GVDisp disp_onoff[3];
extern GVDisp disp_yesno[3];
extern FrontDef frontdefs[4];
#else
GVDisp disp_off[2] = { { 0, 113 }, { 0, 0 } };
GVDisp disp_none[2] = { { 0, 111 }, { 0, 0 } };
GVDisp disp_onoff[3] = { { 0, 113 }, { 1, 112 }, { 0, 0 } };
GVDisp disp_yesno[3] = { { 0, 115 }, { 1, 114 }, { 0, 0 } };
static unsigned int btnticks[4] = {
	0x08080808, 0x08080808, 0x08080808, 0x08080808
};
FrontDef frontdefs[4] = { { 0 } };
#endif

extern Box boxes[512];
extern Page pages[16];

__asm__(
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl speed_x.109\n"
	"speed_x.109:\n"
	"\t.space 4\n"
	"\t.globl speed_y.110\n"
	"speed_y.110:\n"
	"\t.space 4\n"
	"\t.popsection\n"
	".pushsection .bss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl boxes\n"
	"boxes:\n"
	"\t.space 12288\n"
	"\t.globl pages\n"
	"pages:\n"
	"\t.space 256\n"
	"\t.popsection\n"
);

extern char gvFmtFloatName[], gvFmtFloat[], gvFmtIntName[], gvFmtInt[];

char *gvGetStringValue(GameVar *gv)
{
	GVDisp *d;
	if (gv->disp) {
		for (d = gv->disp; d->disp_val; d++) {
			if (d->val == gv->value) {
#ifndef VERSION_US_1_1
				if (d->disp_val < 1246) {
					return languages[cur_language][d->disp_val];
				}
#endif
				return (char *)d->disp_val;
			}
		}
	}
	if (gv->flags & 2) {
		float f = gv->value * (1.0f / 65536.0f);
		if (gv->unk18) {
			return vafmt(gvFmtFloatName, f, gv->unk18);
		}
		return vafmt(gvFmtFloat, f);
	}
	if (gv->unk18) {
		return vafmt(gvFmtIntName, gv->value, gv->unk18);
	}
	return vafmt(gvFmtInt, gv->value);
}

void gvSetValue(GameVar *gv, int val) {
	int old = gv->value;
	if (val > gv->max) {
		if (gv->flags & 1) {
			val = gv->max;
		} else {
			val = gv->min;
		}
	} else if (val < gv->min) {
		if (gv->flags & 1) {
			val = gv->min;
		} else {
			val = gv->max;
		}
	}
	gv->value = val;
	if (gv->onchange != 0) {
		gv->onchange(gv, old);
	}
}

int gvDispIndex(GVDisp *d, int val) {
	int i = 0;
	while (d->disp_val) {
		if (d->val == val) {
			return i;
		}
		d++;
		i++;
	}
	return -1;
}

void frontGetPageSize(Page *p, int *rect) {
    int i;
    rect[0] = 2000;
    rect[2] = -1;
    rect[1] = 2000;
    rect[3] = -1;
    for (i = 0; i < p->numboxes; i++) {
        Box *b = &p->boxes[i];
        rect[0] = (rect[0] < b->x) ? rect[0] : b->x;
        rect[2] = (b->x + b->w < rect[2]) ? rect[2] : b->x + b->w;
        rect[1] = (rect[1] < b->y) ? rect[1] : b->y;
        rect[3] = (b->y + b->h < rect[3]) ? rect[3] : b->y + b->h;
    }
}

Box *frontGetBox(Page *p, unsigned short id) {
	int i;
	int n = p->numboxes;
	Box *b = p->boxes;
	for (i = 0; i < n; i++, b++) {
		if (b->id == id) {
			return b;
		}
	}
	return 0;
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/frontControlsTick.s\"\n"
	"\t.include \"asm/fn/frontMouseTick.s\"\n"
	"\t.popsection\n"
);

void frontFocusTick(Page *p) {
    int i;
    int n = p->numboxes;
    int mx = front->mouse_x >> 16;
    int my = front->mouse_y >> 16;
    Box *b = p->boxes;
    for (i = 0; i < n; i++, b++) {
        if (!(b->flags & 1)) {
            if ((unsigned int)(mx - b->x) < b->w && (unsigned int)(my - b->y) < b->h) {
                p->curbox = b->id;
                return;
            }
        }
    }
    p->curbox = 0xffff;
}

void frontSet(int idx);

void frontRestart(void) {
	int i;
	for (i = 0; i < 4; i++) {
		frontdefs[i].numpages = 0;
		frontdefs[i].nextpage_idx = 0;
	}
}

void frontReset(void) {
	int i;
	memset(frontdefs, 0, sizeof(frontdefs));
	for (i = 0; i < 4; i++) {
		frontdefs[i].index = i;
		frontdefs[i].pages = &pages[i * 4];
		frontdefs[i].boxes = &boxes[i * 128];
	}
	frontSet(0);
	frontRestart();
}

void frontSet(int idx) {
	front = &frontdefs[idx];
}

FrontDef *frontGet(int idx) {
	return &frontdefs[idx];
}

__asm__(".include \"asm/fn/frontTick.s\"");
void frontGfx(void) {
	int i, j, n;
	Page *p;
	Box *b;
	for (i = 0; i < front->numpages; i++) {
		p = &front->pages[i];
		n = p->numboxes;
		if (p->def->init) {
			p->def->init(p);
		}
		b = p->boxes;
		for (j = 0; j < n; j++, b++) {
			if (b->gfx) {
				b->gfx(b);
			}
		}
		if (p->def->draw) {
			p->def->draw(p);
		}
	}
	if (front->unk28) {
		if (front->numpages) {
			p = &front->pages[front->numpages - 1];
			b = 0;
			if (p && (front->flags & 1)) {
				b = frontGetBox(p, p->curbox);
			}
		} else {
			b = 0;
		}
		front->unk28(b);
	}
}

void frontEnd(void) {
	int i;
	for (i = 0; i < 4; i++) {
		frontdefs[i].nextpage_idx = 0;
		frontdefs[i].numpages = 0;
	}
}

void frontPageSet(Page *page, int idx) {
	front->nextpage_idx = idx;
	front->nextpage = page;
}
