#include "../../include/front.h" /* TimeSplitters (USA) v2.00, front/front.c. */
#include "../../include/front_globals.h"
#include "../../include/front_layout.h"
#include "../../include/boss.h"
#include "../../include/fx.h"
#include "../../include/misc.h"


























































#ifdef VERSION_US_1_1
/** A display table label: US 1.1 stores the English string itself. */
#define DISP_LABEL(id, english) ((int)(english))
#else
/** A display table label: later builds store the string table id. */
#define DISP_LABEL(id, english) (id)
#endif

/** Labels of a setting whose zero value reads as off. */
GVDisp disp_off[2] = { { 0, DISP_LABEL(113, "Off") }, { 0, 0 } };
/** Labels of a setting whose zero value reads as none. */
GVDisp disp_none[2] = { { 0, DISP_LABEL(111, "None") }, { 0, 0 } };
/** Labels of an off or on switch. */
GVDisp disp_onoff[3] = { { 0, DISP_LABEL(113, "Off") }, { 1, DISP_LABEL(112, "On") }, { 0, 0 } };
/** Labels of a no or yes choice. */
GVDisp disp_yesno[3] = { { 0, DISP_LABEL(115, "No") }, { 1, DISP_LABEL(114, "Yes") }, { 0, 0 } };
/** Frames each player has held up, down, left and right, for auto repeat. */
static signed char btnticks[4][4] = {
    {8,8,8,8}, {8,8,8,8}, {8,8,8,8}, {8,8,8,8}
};
/** Front end state of each of the four players. */
FrontDef frontdefs[4] = { { 0 } };

/** Format of a named fixed point value with a suffix. */
char gvFmtFloatName[] = "%.3f %s";
/** Format of a fixed point value. */
char gvFmtFloat[] = "%.3f";
/** Format of a whole value with a suffix. */
char gvFmtIntName[] = "%d %s";
/** Format of a whole value. */
char gvFmtInt[] = "%d";
/** Front end state of the player being handled. */
FrontDef *front = 0;


float speed_x __attribute__((section(".sbss"))) = 0;
float speed_y __attribute__((section(".sbss"))) = 0;
Box boxes[512] __attribute__((section(".bss"))) = { { 0 } };
Page pages[16] __attribute__((section(".bss"))) = { { 0 } };



/**
 * Produces the text a menu shows for the current value of a setting.
 *
 * @behavior Looks the value up in the display table of the variable and returns the matching
 *     label, translated when it is a text id below 1246 (not on US 1.1). Without a match it
 *     formats the number with the suffix, if any. Fixed point variables, flag 2, print as 16.16
 *     decimals.
 * @param gv Setting to describe. Its display table, if present, ends with a zero label.
 * @return A label or formatted string. A formatted string comes from `vafmt`, so callers MUST use
 *     or copy it before formatting again.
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
			return vafmt(gvFmtFloatName, f, gv->fmtArg);
		}
		return vafmt(gvFmtFloat, f);
	}
	if (gv->fmtArg) {
		return vafmt(gvFmtIntName, gv->value, gv->fmtArg);
	}
	return vafmt(gvFmtInt, gv->value);
}

/**
 * Changes a setting while keeping it inside its allowed range.
 *
 * @behavior Clamps to `min` or `max` when flag 1 is set and otherwise jumps to the opposite end.
 *     It stores the value and then calls `onchange`, if set, with the previous value, even when
 *     nothing changed.
 * @param gv Setting to change.
 * @param val Requested value, in the units of the variable.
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
 * Locates a value in a display table, for code that needs its position in the list.
 *
 * @behavior Scans the table in order until the zero label. It has no side effects.
 * @param d Display table that ends with a zero label.
 * @param val Value to look for.
 * @return Index of the first matching entry, or -1 when none matches.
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
 * Measures the area that the widgets of a page cover, so a frame can be drawn around them.
 *
 * @behavior Takes the union of the rectangles of all boxes on the page. It changes only `rect`.
 * @param p Page to measure.
 * @param rect Receives left, top, right and bottom, four ints. A page without boxes gives 2000,
 *     2000, -1, -1.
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
 * Looks up the widget of a page that carries a given id.
 *
 * @behavior Scans the boxes of the page in order. It has no side effects.
 * @param p Page to search.
 * @param id Box id.
 * @return The first matching box, or null when the page has none. The pointer is valid only until
 *     the next `frontTick` rebuilds the boxes.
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
 * Converts one player's d-pad and left stick into held directions and auto repeating menu presses.
 *
 * @behavior Updates `front->flags`: bits 0x40 to 0x200 mark up, down, left and right held, and
 *     bits 0x4 to 0x20 pulse on the first frame and then every 13 frames. It also grows
 *     `front->repeat_timer` downward for left and up and upward for right and down, for faster
 *     slider steps. The stick is ignored while flag 2 gives it to the pointer.
 * @param player Player index, 0 to 3.
 * @invariant `front` MUST be the front end of `player`.
 * @note The repeat counter is zeroed whenever left and right are released and the stick is near
 *     the center.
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


/**
 * Lets the first player's left stick drive an on screen pointer.
 *
 * @behavior Acts only when flag 2 of `front` is set. It moves `mouse_x` and `mouse_y`, in 16.16
 *     pixels, by the stick times a speed that starts at 4 and ramps to 8 while held. Vertical
 *     movement is half as fast.
 * @note The pointer position is not clamped to the screen.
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
 * Moves menu focus to whatever the pointer is over.
 *
 * @behavior Sets `curbox` to the id of the first box that contains the pointer and lacks flag 1,
 *     or to 0xffff when there is none.
 * @param p Page whose boxes are tested.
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
 * Closes every open front end page for all four players.
 *
 * @behavior Zeroes the page count and pending page request of each entry in `frontdefs`.
 */
void frontRestart(void) {
	int i;
	for (i = 0; i < 4; i++) {
		frontdefs[i].numpages = 0;
		frontdefs[i].nextpage = 0;
	}
}

/**
 * Builds the four per player front end states from scratch.
 *
 * @behavior Clears `frontdefs`, gives each player 4 page slots and 128 boxes of the shared pools,
 *     selects player 0 and then calls `frontRestart`.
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
 * Chooses which player's front end the menu code works on.
 *
 * @behavior Points `front` at the state of that player.
 * @param idx Player index, 0 to 3. It is not range checked.
 */
void frontSet(int idx) {
	front = &frontdefs[idx];
}

/**
 * Gives access to a player's front end without making it current.
 *
 * @behavior Returns the address of the entry. It has no side effects.
 * @param idx Player index, 0 to 3. It is not range checked.
 * @return Front end state of that player.
 */
FrontDef *frontGet(int idx) {
	return &frontdefs[idx];
}

void joyClearAll(int player);

/**
 * Runs one frame of the current player's menus: page changes, input and widget layout.
 *
 * @behavior Applies a pending `frontPageSet`, moves the pointer for player 0, reads controls and
 *     calls the tick of each open page from the top down, which rebuilds its boxes. After each
 *     tick it clears the player's input, so only the top page reacts. With flag 1 set it then
 *     focuses the box under the pointer.
 * @invariant `frontSet` MUST have selected the player.
 * @hazard Pages of one player share 128 boxes and nothing checks for overflow.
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
 * Draws the current player's open menus from the bottom page to the top.
 *
 * @behavior For each page it calls the `init` hook, which draws beneath, then every box draw
 *     function, then the `draw` hook. Last it calls `onDraw` with the focused box of the top page,
 *     or null when the pointer is off or no page is open.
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
	if (front->onDraw) {
		if (front->numpages) {
			p = &front->pages[front->numpages - 1];
			b = 0;
			if (p && (front->flags & 1)) {
				b = frontGetBox(p, p->curbox);
			}
		} else {
			b = 0;
		}
		front->onDraw(b);
	}
}

/**
 * Leaves no menu page open when the front end level is torn down.
 *
 * @behavior Zeroes the page count and pending page request of all four players.
 */
void frontEnd(void) {
	int i;
	for (i = 0; i < 4; i++) {
		frontdefs[i].nextpage = 0;
		frontdefs[i].numpages = 0;
	}
}

/**
 * Asks the current player's menus to show a different page.
 *
 * @behavior Records the request in `front`. The next `frontTick` installs the page in that slot
 *     with focus on its first box. A later request before then replaces this one.
 * @param idx Page slot, 0 to 3. A new page is added only when it equals the open page count,
 *     otherwise the slot is replaced.
 * @param page Page definition, which MUST stay valid while the page is open. Null drops a pending
 *     request.
 * @note Replacing a lower slot does not close the pages above it.
 */
void frontPageSet(int idx, PageDef *page) {
	front->nextpage = page;
	front->nextpage_idx = idx;
}
