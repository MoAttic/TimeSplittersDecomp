#include "../../include/front.h" /* TimeSplitters (USA) v2.00, front/front.c. */
#include "../../include/front_layout.h"
#include "../../include/boss.h"
#include "../../include/fx.h"


























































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



/**
 * Gets the display text of a game variable for its current value.
 *
 * @param gv Game variable to describe.
 * @return Display text, or the number formatted as text when no display table applies.
 */
char *gvGetStringValue(FrontGameVar *gv)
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
		if (gv->fmtArg) {
			return frontVafmt(gvFmtFloatName, f, gv->fmtArg);
		}
		return frontVafmt(gvFmtFloat, f);
	}
	if (gv->fmtArg) {
		return frontVafmt(gvFmtIntName, gv->value, gv->fmtArg);
	}
	return frontVafmt(gvFmtInt, gv->value);
}

/**
 * Sets a game variable and clamps or wraps it into its range.
 *
 * @param gv Game variable to change.
 * @param val New value.
 * @note Out of range values clamp when flag 1 is set and wrap around otherwise.
 */
void gvSetValue(FrontGameVar *gv, int val) {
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
 * Reads one player's controller and turns it into frontFront end movement and button events.
 *
 * @param player Player index.
 */
void frontControlsTick(int player) {
    float x, y;
    int buttons, i;
    unsigned char axis[4];
    if (frontFront->flags & 2) {
        x = y = 0.0f;
    } else {
        x = joyGetAxis(player, 0);
        y = joyGetAxis(player, 1);
    }
    buttons = joyBut(player);
    joyNewBut(player);
    frontFront->flags &= ~0x3c0;
    axis[0] = y > 0.5f;
    if ((buttons & 0x1000) || axis[0]) {
        frontFront->flags |= 0x40;
        btnticks[player][0]++;
        if (!frontFront->repeat_timer) frontFront->repeat_timer = 0;
        frontFront->repeat_timer--;
    } else {
        btnticks[player][0] = 12;
    }
    axis[1] = y < -0.5f;
    if ((buttons & 0x4000) || axis[1]) {
        frontFront->flags |= 0x80;
        btnticks[player][1]++;
        if (!frontFront->repeat_timer) frontFront->repeat_timer = 31;
        frontFront->repeat_timer++;
    } else {
        btnticks[player][1] = 12;
    }
    axis[2] = x < -0.5f;
    if ((buttons & 0x8000) || axis[2]) {
        frontFront->flags |= 0x100;
        btnticks[player][2]++;
        if (!frontFront->repeat_timer) frontFront->repeat_timer = 0;
        frontFront->repeat_timer--;
    } else {
        btnticks[player][2] = 12;
    }
    axis[3] = x > 0.5f;
    if ((buttons & 0x2000) || axis[3]) {
        frontFront->flags |= 0x200;
        btnticks[player][3]++;
        if (!frontFront->repeat_timer) frontFront->repeat_timer = 31;
        frontFront->repeat_timer++;
    } else {
        btnticks[player][3] = 12;
    }
    if (!(buttons & 0xa000) && (x >= 0 ? x : -x) <= 0.25f && (y >= 0 ? y : -y) <= 0.25f)
        frontFront->repeat_timer = 0;
    for (i = 0; i < 4; i++) {
        if (btnticks[player][i] > 12) {
            btnticks[player][i] = 0;
            frontFront->flags |= 4 << i;
        } else {
            frontFront->flags &= ~(4 << i);
        }
    }
}


/**
 * Moves the frontFront end pointer from the stick with a speed that builds up while held.
 */
void frontMouseTick(void) {
    if (frontFront->flags & 2) {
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
        frontFront->mouse_x += (int)(x * speed_x * 65536.0f);
        frontFront->mouse_y -= (int)(y * speed_y * 32768.0f);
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
    int mx = frontFront->mouse_x >> 16;
    int my = frontFront->mouse_y >> 16;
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
 * Clears the page stacks of all four frontFront end players.
 */
void frontRestart(void) {
	int i;
	for (i = 0; i < 4; i++) {
		frontdefs[i].numpages = 0;
		frontdefs[i].nextpage = 0;
	}
}

/**
 * Clears the frontFront end state and links each player to its page storage.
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
 * Selects the frontFront end of a player as the current one.
 *
 * @param idx Player index.
 */
void frontSet(int idx) {
	frontFront = &frontdefs[idx];
}

/**
 * Gets the frontFront end of a player.
 *
 * @param idx Player index.
 * @return Front end state of that player.
 */
FrontDef *frontGet(int idx) {
	return &frontdefs[idx];
}

void joyClearAll(int player);

/**
 * Per frame update of the current frontFront end, handling page changes, input and box ticks.
 */
void frontTick(void) {
    int player = frontFront - frontdefs;
    int unfocused = !(frontFront->flags & 1);
    int i, count;
    Page *p;

    if (frontFront->nextpage) {
        Page *next = (Page *)(frontFront->nextpage_idx * sizeof(Page) + (unsigned int)frontFront->pages);
        next->def = frontFront->nextpage;
        next->boxes = 0;
        next->numboxes = 0;
        frontFront->pages[frontFront->nextpage_idx].curbox = frontFront->nextpage->firstbox;
        if (frontFront->nextpage_idx == frontFront->numpages) frontFront->numpages++;
        frontFront->nextpage = 0;
    }
    if (!player) frontMouseTick();
    if (frontFront->numpages) {
        frontControlsTick(player);
        count = 0;
        for (i = frontFront->numpages - 1; i >= 0; i--) {
            p = frontFront->pages + i;
            p->numboxes = 0;
            p->boxes = &frontFront->boxes[count];
            if (p->def->tick) {
                p->def->tick(p);
                joyClearAll(player);
                frontFront->flags &= ~60;
            }
            if (!frontFront->numpages) goto done;
            count += p->numboxes;
        }
        if (frontFront->numpages > 0 && !unfocused && (frontFront->flags & 1)
            && frontFront->pages[frontFront->numpages - 1].numboxes) {
            frontFocusTick(&frontFront->pages[frontFront->numpages - 1]);
        }
    }
done:
    return;
}
/**
 * Draws the pages and boxes of the current frontFront end.
 */
void frontGfx(void) {
	int i, j, n;
	Page *p;
	Box *b;
	for (i = 0; i < frontFront->numpages; i++) {
		p = &frontFront->pages[i];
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
	if (frontFront->onDraw) {
		if (frontFront->numpages) {
			p = &frontFront->pages[frontFront->numpages - 1];
			b = 0;
			if (p && (frontFront->flags & 1)) {
				b = frontGetBox(p, p->curbox);
			}
		} else {
			b = 0;
		}
		frontFront->onDraw(b);
	}
}

/**
 * Clears the page stacks of all four frontFront end players at the end of the level.
 */
void frontEnd(void) {
	int i;
	for (i = 0; i < 4; i++) {
		frontdefs[i].nextpage = 0;
		frontdefs[i].numpages = 0;
	}
}

/**
 * Requests a page change for the current frontFront end.
 *
 * @param idx Index of the page slot.
 * @param page Definition of the page to show.
 */
void frontPageSet(int idx, PageDef *page) {
	frontFront->nextpage = page;
	frontFront->nextpage_idx = idx;
}
