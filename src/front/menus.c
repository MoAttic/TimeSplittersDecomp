/* TimeSplitters (USA) v2.00, front/menus.c. */
#include "../../include/boss.h"
#include "../../include/gui.h"
#include "../../include/misc.h"





















#include "../../include/menus_layout.h"
#include "../../include/menus.h"

#include "../../include/fx.h"

/**
 * Describes one clickable, drawable widget in a single call.
 *
 * @behavior Zeroes the box and then stores the geometry, id, flags and draw function. `item` and
 *     `text` stay zero.
 * @param b Box to fill.
 * @param x Left edge relative to the window.
 * @param y Top edge relative to the window.
 * @param w Width in pixels.
 * @param h Height in pixels.
 * @param id Id used for focus and lookup.
 * @param flags Box flags. Flag 1 hides the box from the pointer.
 * @param gfx Draw function called with the box, or null.
 */
void makebox(MenusBox *b, short x, short y, short w, short h, unsigned short id, unsigned char flags, void (*gfx)(void *)) {
	memset(b, 0, sizeof(MenusBox));
	b->x = x;
	b->y = y;
	b->w = w;
	b->h = h;
	b->id = id;
	b->flags = flags;
	b->gfx = gfx;
}

#ifndef MENUS_STD_DECLS
#define MENUS_STD_DECLS


#include "../../include/text.h"


#endif
/**
 * Draws the label of a menu row so that its state is visible at a glance.
 *
 * @behavior Prints the text outlined at the box position, colored for selected (flag 0x80),
 *     disabled (flag 0x40), highlighted (pulsing with `flashalpha`) or normal. The back item, id
 *     0x8000, gets a controller glyph in front. Items with flag 0x100 use the big font.
 * @param b Box of the item. Its `text` MUST be a string.
 * @note A normal font item leaves `menuitem_normalfont` selected. Only a big font item restores
 *     the earlier font.
 */
void stdDrawmenuitemtext(MenusBox *b) {
	MenusMenuItem *it = (MenusMenuItem *)b->item;
	int old = textSelect((it->flags & 0x100) ? menuitem_bigfont : menuitem_normalfont);
	int pos[2];
	int x;
	unsigned int fg;
	unsigned int bg;
	pos[1] = window.y0 + (unsigned short)b->y;
	x = window.x0 + (unsigned short)b->x;
	if (it->flags & 0x80) {
		fg = 0x80802880;
		bg = 0x20200a80;
	} else if (it->flags & 0x40) {
		fg = 0x1e1e1e80;
		bg = 64;
	} else if ((int)it == highlightitem[front->index]) {
		fg = (flashalpha << 24) | 0x787880;
		bg = 20608;
	} else {
		fg = menuitem_fgcol;
		bg = menuitem_bgcol;
	}
	if (it->id == 0x8000) {
		pos[0] = x;
		textPrint(&pos[0], &pos[1], menus_joyglyph, 0x7f7f7f80);
		x += 32;
	}
	{ int y = pos[1]; textOutline(x, y, (char *)b->text, fg, bg); }
	if (it->flags & 0x100) {
		textSelect(old);
	}
}
#include "../../include/dl.h"
char *gvGetStringValue(MenuVariable *);
MenusBox *frontGetBox(MenusPage *p, unsigned short id);

/**
 * Shows a numeric setting as a partly filled bar.
 *
 * @behavior Draws a dark backing, a bright bar up to the value and a darker rest, and dims the
 *     whole bar when disabled. The bar is 40 percent of the window width and 3 percent of its
 *     height.
 * @param x Left edge in screen pixels.
 * @param y Top edge in screen pixels.
 * @param value Value above the minimum.
 * @param max Span of the setting. It MUST NOT be 0.
 * @param enabled Non zero when the slider can be changed.
 */
void drawSlider(int x, int y, int value, int max, int enabled)
{
	int width = window.w * 0.4f;
	int height = window.h * 0.03f;
	register int portion __asm__("$16") = (value * 0.4f / max) * window.w;
	int right = x + width - 1;
	int bottom = y + height - 1;
	int split = x + portion;

	dlFillRectangle(x - 2, y - 1, right + 2, bottom + 1, 64);
	dlFillRectangle(x, y, split - 1, bottom, 0x287f147f);
	dlFillRectangle(split, y, right, bottom, 0x2840147f);
	if (!enabled)
		dlFillRectangle(x, y, right, bottom, 64);
}






/**
 * Renders one menu row: its label and, for settings, the current value or slider.
 *
 * @behavior Skips items with flag 0x200. A value item, flag 4, draws a slider with flag 8,
 *     otherwise the value text right aligned with left and right arrows unless disabled. The
 *     arrows pulse when highlighted and brighten while that direction is held.
 * @param arg The `MenusBox` of the item.
 * @note The slider does not add the window origin, unlike the text.
 * @note Outside US 1.1 the arrow spacing measures the current value once per choice instead of
 *     each choice label, so the left arrow can move as the value changes.
 */
void drawMenuitem(void *arg) {
	MenusBox *b = arg;
	MenusMenuItem *it = (MenusMenuItem *)b->item;
#ifdef VERSION_US_1_1
	register MenuVariable *var;
#else
	register MenuVariable *var;
#endif
	int right;
	int x;
	char *str;
	int old, y;
	unsigned int fg;
	unsigned int bg;

	if (it->flags & 0x200) return;
	if (b->text) stdDrawmenuitemtext(b);
	if (!(it->flags & 4)) return;
	var = it->data;
	if (it->flags & 8) {
		drawSlider((unsigned short)b->x, (unsigned short)b->y + 14,
			var->value - var->min, var->max - var->min, !(it->flags & 0x40));
		return;
	}
	fg = (it->flags & 0x40) ? 0x1e1e1e80 : menuitem_fgcol;
	bg = (it->flags & 0x40) ? 64 : menuitem_bgcol;
	old = 0;
	str = gvGetStringValue(var);
	if (it->flags & 0x100) old = textSelect(menuitem_bigfont);
	if (!var->right) {
		right = (unsigned short)b->x;
		if (it->flags & 0x100)
			right += (window.w < 500 ? 320 : 448) + window.x0;
		else
			right += (window.w < 500 ? 256 : 384) + window.x0;
	} else {
		right = var->right;
		
	}
	x = right;
	y = window.y0 + (unsigned short)b->y;
	textOutline(x - textWidth(str), y, str, fg, bg);
	if (!(it->flags & 0x40)) {
		int found = 0;
		y = window.y0 + (unsigned short)b->y + ((it->flags & 0x100) ? 4 : 2);
		if (!var->leftOffset) {
			int width = 8;
			if (var->choices) {
				int i;
				for (i = 0; var->choices[i].label; i++) {
#ifdef VERSION_US_1_1
					int w = textWidth((char *)var->choices[i].label);
#else
					int w = textWidth(gvGetStringValue(var));
#endif
					if (w > width) width = w;
					found |= var->choices[i].value == var->value;
				}
			}
			if (!found)
				width = textWidth(vafmt(menus_number, var->value)) < width ?
					width : textWidth(vafmt(menus_number, var->value));
			x = right - width - 32;
		} else {
			x += var->leftOffset;
		}
		if ((int)it == highlightitem[front->index])
			fg = (front->flags & 0x100) ? 0x7f7f7f80 : (0x800000 | ((flashalpha >> 1) + 64));
		else fg = 0x400030;
		{
			register float ax = x;
			register float ay __asm__("$f13") = y;
			register unsigned int color = fg;
			
			guiDrawImage(20, ax, ay, color);
		}
		if ((int)it == highlightitem[front->index])
			fg = (front->flags & 0x200) ? 0x7f7f7f80 : (0x800000 | ((flashalpha >> 1) + 64));
		else fg = 0x400030;
		x = var->rightOffset ? right + var->rightOffset : right + 16;
		guiDrawImage(21, x, y, fg);
	}
	if (!(it->flags & 0x100)) return;
	textSelect(old);
}

#define MENU_ITEXT(it) (*(char **)(it))
/**
 * Finds how far a group of menu rows reaches sideways, for sizing its frame.
 *
 * @behavior Measures each label, or 100 pixels without one, at least 300 for value items, at its
 *     horizontal offset from `x`. It uses the current font and changes only `margins`.
 * @param it First item of the run.
 * @param n Number of items.
 * @param x Left origin of the menu.
 * @param margins Receives the smallest left edge and the largest right edge.
 */
void stdMenugetmargins(MenusMenuItem *it, int n, short x, short *margins) {
	int i;
	int xx = x;
	margins[0] = 32767;
	margins[1] = -32768;
	for (i = 0; i < n; i++, it++) {
		short left;
		short w = 100;
		short right;
		int ofs = it->rect[2];
		left = xx + ofs;
		if (MENU_ITEXT(it) != 0) {
#ifdef VERSION_US_1_1
			w = textWidth(MENU_ITEXT(it));
#else
			if ((int)MENU_ITEXT(it) < 1246) {
				w = textWidth(languages[cur_language][(int)MENU_ITEXT(it)]);
			} else {
				w = textWidth(MENU_ITEXT(it));
			}
#endif
		}
		if (it->flags & 4) {
			if (w < 300) {
				w = 300;
			}
		}
		right = left + w;
		if (left < margins[0]) {
			margins[0] = left;
		}
		if (margins[1] < right) {
			margins[1] = right;
		}
	}
}
/**
 * Turns a menu item into the box that will draw it at the given place.
 *
 * @behavior Measures the label, widens value items to 300 pixels, shifts the back item left by 32
 *     and centers items with flag 0x10. It then fills the box with `drawMenuitem` as its draw
 *     function, the item and the translated label.
 * @param b Box to fill.
 * @param p Position as x and y. It is not changed.
 * @param it Item to place. It MUST outlive the box.
 */
void stdMenuitemmake(MenusBox *b, short *p, MenusMenuItem *it) {
	int x;
	int y = p[1];
	int sz[2];
	sz[0] = 0;
	sz[1] = 0;
	x = p[0];
	if (MENU_ITEXT(it)) {
		int sel = (it->flags & 0x100) ? textSelect(menuitem_bigfont) : -1;
#ifdef VERSION_US_1_1
		textSize(&sz[0], &sz[1], MENU_ITEXT(it));
#else
		if ((int)MENU_ITEXT(it) < 1246) {
			textSize(&sz[0], &sz[1], languages[cur_language][(int)MENU_ITEXT(it)]);
		} else {
			textSize(&sz[0], &sz[1], MENU_ITEXT(it));
		}
#endif
		if (sel != -1) {
			textSelect(sel);
		}
	}
	if (it->flags & 4) {
		if (sz[0] < 300) {
			sz[0] = 300;
		}
	}
	if (it->id == 0x8000) {
		x -= 32;
		sz[0] += 32;
	}
	if (it->flags & 0x10) {
		x = (window.w - sz[0]) / 2 + p[0];
	}
	makebox(b, x, y, sz[0], sz[1], it->id, 0, drawMenuitem);
	b->item = (int)it;
#ifdef VERSION_US_1_1
	b->text = (int)MENU_ITEXT(it);
#else
	if ((int)MENU_ITEXT(it) < 1246) {
		b->text = (int)languages[cur_language][(int)MENU_ITEXT(it)];
	} else {
		b->text = (int)MENU_ITEXT(it);
	}
#endif
}
/**
 * Lays out the visible rows of a scrolling list.
 *
 * @behavior Makes a box for each row from the current player's first visible row, up to the row
 *     count of the list, spaced by the current font height.
 * @param start First box to fill.
 * @param menu List to lay out.
 * @return Number of boxes used.
 * @invariant The boxes MUST have room for the visible rows.
 */
int stdMenulistmake(MenusBox *start, MenuList *menu)
{
	MenusBox *b = start;
	MenuList *list = menu;
	MenusMenuItem *it = list->items;
	MenusBox *boxes = b;
	unsigned char *first = (unsigned char *)&list->params[5];
	short pos[2];
	int startIndex;
	int i;

	pos[1] = (short)list->params[2] >> window.yshift;
	startIndex = first[front->index];
	it += startIndex;
	i = startIndex;
	for (; i < first[front->index] + list->params[0] && i < list->numitems; i++, b++, it++) {
		pos[0] = ((short)list->params[1] + (short)it->rect[2]) >> window.xshift;
		stdMenuitemmake(b, pos, it);
		pos[1] += ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) - 1;
	}
	return b - boxes;
}
#ifndef MENUS_STD_DECLS
#define MENUS_STD_DECLS




#endif
/**
 * Lays out every row of a menu for this frame.
 *
 * @behavior Creates a box for each plain item and for the visible rows of each list. Items with
 *     flag 0x20 sit below the previous one, others at their own offset from the menu origin, and
 *     sliders take an extra line. The font is restored.
 * @param b First box to fill.
 * @param m Menu to lay out. Its first plain item MUST NOT use flag 0x20.
 * @return Number of boxes used.
 * @hazard The number of boxes is not checked against the room behind `b`.
 */
int stdMenumake(MenusBox *b, MenusMenu *m) {
	MenusBox *boxes = b;
	int i;
	short pos[2];
	int old = textSelect(menuitem_normalfont);
	MenusMenuItem *it = m->items;
	for (i = 0; i < m->numitems; i++, it++) {
		if (it->flags & 2) {
			b += stdMenulistmake(b, (MenuList *)it->data);
			continue;
		}
		if (it->flags & 0x100) {
			textSelect(menuitem_bigfont);
		}
		pos[0] = ((short)m->origin[0] + (short)it->rect[2]) >> window.xshift;
		if (!(it->flags & 0x20)) {
			pos[1] = (((short *)m)[3] + (short)it->rect[3]) >> window.yshift;
		} else {
			pos[1] += (((short)it->rect[3] - 2) >> window.yshift) + ((fontflags & 1) ? (curfont->h >> 1) : curfont->h);
		}
		stdMenuitemmake(b, pos, it);
		b++;
		if (it->flags & 8) {
			pos[1] += (fontflags & 1) ? (curfont->h >> 1) : curfont->h;
		}
		if (it->flags & 0x100) {
			textSelect(menuitem_normalfont);
		}
	}
	textSelect(old);
	return b - boxes;
}

/**
 * Resolves a focus id to its menu item, looking inside lists as well.
 *
 * @behavior Searches in menu order. A list entry itself never matches, only its rows.
 * @param m Menu to search.
 * @param id Item id.
 * @return The first matching item, or null.
 */
MenusMenuItem *menuitem(MenusMenu *m, unsigned short id) {
	int i;
	MenusMenuItem *it = m->items;
	for (i = 0; i < m->numitems; i++, it++) {
		if (it->flags & 2) {
			MenuList *list = (MenuList *)it->data;
			int j;
			MenusMenuItem *sub = list->items;
			for (j = 0; j < list->numitems; j++, sub++) {
				if (sub->id == id) {
					return sub;
				}
			}
		} else {
			if (it->id == id) {
				return it;
			}
		}
	}
	return 0;
}

/**
 * Finds which item currently carries the chosen mark.
 *
 * @behavior Searches the items and list rows for flag 0x80. It has no side effects.
 * @param m Menu to search.
 * @return The first marked item, or null.
 */
MenusMenuItem *menuitemGetSelect(MenusMenu *m) {
	int i;
	MenusMenuItem *it = m->items;
	for (i = 0; i < m->numitems; i++, it++) {
		if (it->flags & 2) {
			MenuList *list = (MenuList *)it->data;
			int j;
			MenusMenuItem *sub = list->items;
			for (j = 0; j < list->numitems; j++, sub++) {
				if (sub->flags & 0x80) {
					return sub;
				}
			}
		} else {
			if (it->flags & 0x80) {
				return it;
			}
		}
	}
	return 0;
}

/**
 * Makes one item the only chosen one of a menu.
 *
 * @behavior Clears flag 0x80 on every marked item and then sets it on the item with `id`, if there
 *     is one.
 * @param m Menu to change.
 * @param id Id of the item to mark.
 */
void menuitemSelect(MenusMenu *m, unsigned short id) {
	MenusMenuItem *it;
	while ((it = menuitemGetSelect(m))) {
		it->flags &= ~0x80;
	}
	it = menuitem(m, id);
	if (it) {
		it->flags |= 0x80;
	}
}

/**
 * Remembers which row has the focus so it can be drawn pulsing.
 *
 * @behavior Stores the item of the focused box in `highlightitem` for the current player, or 0
 *     when nothing is focused.
 * @param p Page whose `curbox` is read.
 */
void menuitemHighlight(MenusPage *p) {
	MenusBox *b = frontGetBox(p, p->curbox);
	if (b) {
		highlightitem[front->index] = b->item;
	} else {
		highlightitem[front->index] = 0;
	}
}

/**
 * Tells whether a focused row belongs to a scrolling list, and to which one.
 *
 * @behavior Searches only the rows of list entries. It has no side effects.
 * @param m Menu to search.
 * @param id Item id.
 * @return The containing list, or null when the id is a plain item or unknown.
 */
MenuList *isinlist(MenusMenu *m, unsigned short id) {
	int i;
	MenusMenuItem *it = m->items;
	for (i = 0; i < m->numitems; i++, it++) {
		if (it->flags & 2) {
			MenuList *list = (MenuList *)it->data;
			int j;
			MenusMenuItem *sub = list->items;
			for (j = 0; j < list->numitems; j++, sub++) {
				if (sub->id == id) {
					return list;
				}
			}
		}
	}
	return 0;
}


int joyNewBut(int pad);
void frontPageSet(int index, void *page);
void gvSetValue(MenuVariable *var, int value);

/**
 * Gives a menu page its standard controls: moving focus, changing settings, choosing and going
 * back.
 *
 * @behavior Follows the item links on direction pulses and scrolls lists to keep the focus
 *     visible. Left and right change a value item through `gvSetValue`. Cross on the `menujoy` pad
 *     marks a selectable list row or opens the page of a link item, and Triangle follows the back
 *     item 0x8000.
 * @param p Page being ticked. Nothing happens while its `curbox` is 0.
 * @param m Menu shown on the page.
 * @hazard A list whose row count exceeds its item count stores a negative first row, which wraps
 *     in its byte field.
 * @note Cross never activates the back item itself.
 */
void stdMenutick(MenusPage *p, MenusMenu *m) {
	MenusMenuItem *it;
	MenuList *list;
	int i;
	if (!p->curbox) goto done;
	it = menuitem(m, p->curbox);
	if (!it) return;
	for (i = 0; i < 4; i++) {
		if ((front->flags & (4 << i)) && it->dir[i]) {
			p->curbox = it->dir[i];
			it = menuitem(m, p->curbox);
			front->flags &= ~60;
			break;
		}
	}
	list = isinlist(m, p->curbox);
	if (list) {
		MenusMenuItem *items = list->items;
		int index = it - items;
		unsigned char *first = (unsigned char *)&list->params[5];
		int row = index - first[front->index];
		if (row <= 0) {
			first[front->index] = index - 1 > -1 ? index - 1 : 0;
		} else if (row >= list->params[0] - 1) {
			first[front->index] = index - list->params[0] + 2;
		}
		if (index >= list->numitems - 1) {
			first[front->index] = list->numitems - list->params[0];
		}
	}
	if ((front->flags & 0x30) && (it->flags & 4) && !(it->flags & 0x40)) {
		MenuVariable *var = it->data;
		int step = front->repeat;
		if (var->flags & 2) step *= 655;
		step >>= 5;
		if (step) {
			gvSetValue(var, var->value + step);
			return;
		}
	}
	if (joyNewBut(menujoy) & 0x40) {
		if (it->flags & 0x40) return;
		list = isinlist(m, p->curbox);
		if (list && (list->params[3] & 1)) {
			menuitemSelect(m, p->curbox);
			list->params[4] = p->curbox;
		} else if (!(it->flags & 0x40) && (it->flags & 1) && it->id != 0x8000) {
			frontPageSet(0, it->data);
			return;
		}
	} else if (joyNewBut(menujoy) & 0x10) {
		it = menuitem(m, 0x8000);
		if (it) {
			frontPageSet(0, it->data);
			return;
		}
	}
done:
	return;
}

int highlightitem[4] = { 0 };

/** Nonzero bits for the pads that drive the menu being handled. */
int menujoy __attribute__((section(".sdata"))) = 0;
/** Button glyph drawn beside a menu item, caret code 3. */
char menus_joyglyph[] = "^3";
/** Format of a number drawn by a menu item. */
char menus_number[] = "%d";
/** Phase of the flashing highlight. */
u8 menuitemflash __attribute__((section(".sdata"))) = 0;
/** Text colour of menu items. */
unsigned int menuitem_fgcol __attribute__((section(".sdata"))) = 0;
/** Outline colour of menu items. */
unsigned int menuitem_bgcol __attribute__((section(".sdata"))) = 0;
/** Font of ordinary menu items. */
int menuitem_normalfont __attribute__((section(".sdata"))) = 0;
/** Font of large menu items. */
int menuitem_bigfont __attribute__((section(".sdata"))) = 0;
