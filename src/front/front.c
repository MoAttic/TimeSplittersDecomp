#include "../../include/front.h" /* TimeSplitters (USA) v2.00, front/front.c. */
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
	unsigned short firstbox;
	unsigned short unk0a;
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


#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/front.c.0/data.s\"");
extern GVDisp disp_off[2];
extern GVDisp disp_none[2];
extern GVDisp disp_onoff[3];
extern GVDisp disp_yesno[3];
extern FrontDef frontdefs[4];
extern signed char btnticks[4][4] __asm__("btnticks.105");
#else
GVDisp disp_off[2] = { { 0, 113 }, { 0, 0 } };
GVDisp disp_none[2] = { { 0, 111 }, { 0, 0 } };
GVDisp disp_onoff[3] = { { 0, 113 }, { 1, 112 }, { 0, 0 } };
GVDisp disp_yesno[3] = { { 0, 115 }, { 1, 114 }, { 0, 0 } };
static signed char btnticks[4][4] = {
	{8,8,8,8}, {8,8,8,8}, {8,8,8,8}, {8,8,8,8}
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

/**
 * Gets the display text of a game variable for its current value.
 *
 * @param gv Game variable to describe.
 * @return Display text, or the number formatted as text when no display table applies.
 */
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

/**
 * Sets a game variable and clamps or wraps it into its range.
 *
 * @param gv Game variable to change.
 * @param val New value.
 * @note Out of range values clamp when flag 1 is set and wrap around otherwise.
 */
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

/**
 * Finds the index of a value in a display table.
 *
 * @param d Display table, ended by an entry with no text.
 * @param val Value to look up.
 * @return Index of the entry, or the table length when none matches.
 */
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

/**
 * Computes the bounding rectangle of the boxes of a page.
 *
 * @param p Page to measure.
 * @param rect Receives left, top, right and bottom.
 */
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

/**
 * Finds a box of a page by id.
 *
 * @param p Page to search.
 * @param id Box id.
 * @return The box, or null when the page has none with that id.
 */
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

int joyBut(int player);
int joyNewBut(int player);
float joyGetAxis(int player, int axis);

/**
 * Reads one player's controller and turns it into front end movement and button events.
 *
 * @param player Player index.
 */
void frontControlsTick(int player) {
    float x, y;
    int buttons, i;
    unsigned char axis[4];
    if (front->flags & 2) {
        x = y = 0.0f;
    } else {
        x = joyGetAxis(player, 0);
        y = joyGetAxis(player, 1);
    }
    buttons = joyBut(player);
    joyNewBut(player);
    front->flags &= ~0x3c0;
    axis[0] = y > 0.5f;
    if ((buttons & 0x1000) || axis[0]) {
        front->flags |= 0x40;
        btnticks[player][0]++;
        if (!front->repeat_timer) front->repeat_timer = 0;
        front->repeat_timer--;
    } else {
        btnticks[player][0] = 12;
    }
    axis[1] = y < -0.5f;
    if ((buttons & 0x4000) || axis[1]) {
        front->flags |= 0x80;
        btnticks[player][1]++;
        if (!front->repeat_timer) front->repeat_timer = 31;
        front->repeat_timer++;
    } else {
        btnticks[player][1] = 12;
    }
    axis[2] = x < -0.5f;
    if ((buttons & 0x8000) || axis[2]) {
        front->flags |= 0x100;
        btnticks[player][2]++;
        if (!front->repeat_timer) front->repeat_timer = 0;
        front->repeat_timer--;
    } else {
        btnticks[player][2] = 12;
    }
    axis[3] = x > 0.5f;
    if ((buttons & 0x2000) || axis[3]) {
        front->flags |= 0x200;
        btnticks[player][3]++;
        if (!front->repeat_timer) front->repeat_timer = 31;
        front->repeat_timer++;
    } else {
        btnticks[player][3] = 12;
    }
    if (!(buttons & 0xa000) && (x >= 0 ? x : -x) <= 0.25f && (y >= 0 ? y : -y) <= 0.25f)
        front->repeat_timer = 0;
    for (i = 0; i < 4; i++) {
        if (btnticks[player][i] > 12) {
            btnticks[player][i] = 0;
            front->flags |= 4 << i;
        } else {
            front->flags &= ~(4 << i);
        }
    }
}

extern float speed_x __asm__("speed_x.109");
extern float speed_y __asm__("speed_y.110");

/**
 * Moves the front end pointer from the stick with a speed that builds up while held.
 */
void frontMouseTick(void) {
    if (front->flags & 2) {
        float x = joyGetAxis(0, 0);
        float y = joyGetAxis(0, 1);
        if (x >= 0.0f ? x >= 0.1f : -x >= 0.1f) {
            if (speed_x < 8.0f) speed_x += 0.1f;
        } else {
            speed_x = 4.0f;
        }
        if (y >= 0.0f ? y >= 0.1f : -y >= 0.1f) {
            if (speed_y < 8.0f) speed_y += 0.1f;
        } else {
            speed_y = 4.0f;
        }
        front->mouse_x += (int)(x * speed_x * 65536.0f);
        front->mouse_y -= (int)(y * speed_y * 32768.0f);
    }
}

/**
 * Focuses the box of a page under the pointer.
 *
 * @param p Page to test.
 */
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

/**
 * Clears the page stacks of all four front end players.
 */
void frontRestart(void) {
	int i;
	for (i = 0; i < 4; i++) {
		frontdefs[i].numpages = 0;
		frontdefs[i].nextpage = 0;
	}
}

/**
 * Clears the front end state and links each player to its page storage.
 */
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

/**
 * Selects the front end of a player as the current one.
 *
 * @param idx Player index.
 */
void frontSet(int idx) {
	front = &frontdefs[idx];
}

/**
 * Gets the front end of a player.
 *
 * @param idx Player index.
 * @return Front end state of that player.
 */
FrontDef *frontGet(int idx) {
	return &frontdefs[idx];
}

void joyClearAll(int player);

/**
 * Per frame update of the current front end, handling page changes, input and box ticks.
 */
void frontTick(void) {
    int player = front - frontdefs;
    int unfocused = !(front->flags & 1);
    int i, count;
    Page *p;

    if (front->nextpage) {
        Page *next = (Page *)(front->nextpage_idx * sizeof(Page) + (unsigned int)front->pages);
        next->def = front->nextpage;
        next->boxes = 0;
        next->numboxes = 0;
        front->pages[front->nextpage_idx].curbox = front->nextpage->firstbox;
        if (front->nextpage_idx == front->numpages) front->numpages++;
        front->nextpage = 0;
    }
    if (!player) frontMouseTick();
    if (front->numpages) {
        frontControlsTick(player);
        count = 0;
        for (i = front->numpages - 1; i >= 0; i--) {
            p = front->pages + i;
            p->numboxes = 0;
            p->boxes = &front->boxes[count];
            if (p->def->tick) {
                p->def->tick(p);
                joyClearAll(player);
                front->flags &= ~60;
            }
            if (!front->numpages) goto done;
            count += p->numboxes;
        }
        if (front->numpages > 0 && !unfocused && (front->flags & 1)
            && front->pages[front->numpages - 1].numboxes) {
            frontFocusTick(&front->pages[front->numpages - 1]);
        }
    }
done:
    return;
}
/**
 * Draws the pages and boxes of the current front end.
 */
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

/**
 * Clears the page stacks of all four front end players at the end of the level.
 */
void frontEnd(void) {
	int i;
	for (i = 0; i < 4; i++) {
		frontdefs[i].nextpage = 0;
		frontdefs[i].numpages = 0;
	}
}

/**
 * Requests a page change for the current front end.
 *
 * @param idx Index of the page slot.
 * @param page Definition of the page to show.
 */
void frontPageSet(int idx, PageDef *page) {
	front->nextpage = page;
	front->nextpage_idx = idx;
}
