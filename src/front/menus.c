/* TimeSplitters (USA) v2.00, front/menus.c. */
typedef struct {
	short x, y, w, h;
	unsigned short id;
	unsigned short flags;
	void (*gfx)(void *);
	int unk10;
	int unk14;
} Box;

typedef struct {
	void *def;
	unsigned short curbox;
	short unk06;
	Box *boxes;
	int numboxes;
} Page;

typedef struct {
	int index;
	void *pages;
	Box *boxes;
	int flags, repeat;
} FrontDef;

typedef struct MenuItem {
	unsigned short unk00[4];
	unsigned short id;
	unsigned short flags;
	void *data;
	unsigned short dir[4];
	int unk18[2];
} MenuItem;

typedef struct {
	unsigned short numitems;
	unsigned short unk02[7];
	MenuItem items[1];
} MenuList;

typedef struct {
	int numitems;
	int unk04[3];
	MenuItem items[1];
} Menu;

extern FrontDef *front;
extern void *memset(void *s, int c, unsigned int n);
extern Box *frontGetBox(Page *p, unsigned short id);
extern int highlightitem[4];

/**
 * Initializes a front end box.
 *
 * @param b Box to fill.
 * @param x Left edge.
 * @param y Top edge.
 * @param w Width.
 * @param h Height.
 * @param id Box id.
 * @param flags Box flags.
 * @param gfx Draw function of the box.
 */
void makebox(Box *b, short x, short y, short w, short h, unsigned short id, unsigned char flags, void (*gfx)(void *)) {
	memset(b, 0, sizeof(Box));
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
typedef struct {
	int pad0[3];
	int h;
} MenuFont;
typedef struct {
	int pad0[22];
	int xshift;
	int yshift;
} MenuWindow;
extern MenuWindow window;
extern MenuFont *curfont;
extern unsigned char fontflags;
extern int menuitem_normalfont;
extern int menuitem_bigfont;
extern int textSelect(int font);
extern int std_menulistmake(Box *b, MenuList *list);
extern void std_menuitemmake(Box *b, short *pos, MenuItem *it);
#endif
extern unsigned int menuitem_fgcol;
extern unsigned int menuitem_bgcol;
extern unsigned char flashalpha;
extern char menus_joyglyph[] __asm__("menujoy+8");
extern void textPrint(int *x, int *y, char *text, unsigned int rgba);
extern void textOutline(int x, int y, const char *str, unsigned int col1, unsigned int col2);
/**
 * Draws the text of a menu item with the font and color of its state.
 *
 * @param b Box of the item.
 */
void std_drawmenuitemtext(Box *b) {
	MenuItem *it = (MenuItem *)b->unk10;
	int old = textSelect((it->flags & 0x100) ? menuitem_bigfont : menuitem_normalfont);
	int pos[2];
	int x;
	unsigned int fg;
	unsigned int bg;
	pos[1] = window.pad0[5] + (unsigned short)b->y;
	x = window.pad0[0] + (unsigned short)b->x;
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
	{ int y = pos[1]; textOutline(x, y, (char *)b->unk14, fg, bg); }
	if (it->flags & 0x100) {
		textSelect(old);
	}
}
extern void dlFillRectangle(int, int, int, int, unsigned int);

/**
 * Draws a slider bar for a value.
 *
 * @param x Left edge in pixels.
 * @param y Top edge in pixels.
 * @param value Current value.
 * @param max Largest value.
 * @param enabled Non zero when the slider can be changed.
 */
void draw_slider(int x, int y, int value, int max, int enabled)
{
	int width = window.pad0[3] * 0.4f;
	int height = window.pad0[8] * 0.03f;
	register int portion __asm__("$16") = (value * 0.4f / max) * window.pad0[3];
	int right = x + width - 1;
	int bottom = y + height - 1;
	int split = x + portion;

	dlFillRectangle(x - 2, y - 1, right + 2, bottom + 1, 64);
	dlFillRectangle(x, y, split - 1, bottom, 0x287f147f);
	dlFillRectangle(split, y, right, bottom, 0x2840147f);
	if (!enabled)
		dlFillRectangle(x, y, right, bottom, 64);
}

typedef struct {
	int value, label;
} MenuChoice;

typedef struct {
	int value, min, max, flags;
	MenuChoice *choices;
	void (*onchange)(void *, int);
	char *suffix;
	int right, leftOffset, rightOffset;
} MenuVariable;

extern char menus_number[] __asm__("menujoy+16");
extern void restoreMenuFont(int) __asm__("textSelect");
extern char *gvGetStringValue(MenuVariable *);
extern char *vafmt(char *, ...);
extern void guiDrawImage(int, float, float, unsigned int);
extern int textWidth(char *s);

/**
 * Box draw function of a menu item, which draws its text and variable value.
 *
 * @param arg Box of the item.
 */
void draw_menuitem(void *arg) {
	Box *b = arg;
	MenuItem *it = (MenuItem *)b->unk10;
#ifdef VERSION_US_1_1
	register MenuVariable *var __asm__("$21");
#else
	register MenuVariable *var __asm__("$19");
#endif
	int right;
	int x;
	char *str;
	int old, y;
	unsigned int fg;
	unsigned int bg;

	if (it->flags & 0x200) return;
	if (b->unk14) std_drawmenuitemtext(b);
	if (!(it->flags & 4)) return;
	var = it->data;
	if (it->flags & 8) {
		draw_slider((unsigned short)b->x, (unsigned short)b->y + 14,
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
			right += (window.pad0[3] < 500 ? 320 : 448) + window.pad0[0];
		else
			right += (window.pad0[3] < 500 ? 256 : 384) + window.pad0[0];
	} else {
		right = var->right;
		
	}
	x = right;
	y = window.pad0[5] + (unsigned short)b->y;
	textOutline(x - textWidth(str), y, str, fg, bg);
	if (!(it->flags & 0x40)) {
		int found = 0;
		y = window.pad0[5] + (unsigned short)b->y + ((it->flags & 0x100) ? 4 : 2);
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
			register float ax __asm__("$f12") = x;
			register float ay __asm__("$f13") = y;
			register unsigned int color __asm__("$5") = fg;
			
			guiDrawImage(20, ax, ay, color);
		}
		if ((int)it == highlightitem[front->index])
			fg = (front->flags & 0x200) ? 0x7f7f7f80 : (0x800000 | ((flashalpha >> 1) + 64));
		else fg = 0x400030;
		x = var->rightOffset ? right + var->rightOffset : right + 16;
		guiDrawImage(21, x, y, fg);
	}
	if (!(it->flags & 0x100)) return;
	restoreMenuFont(old);
}
extern int cur_language;
extern char **languages[];
#define MENU_ITEXT(it) (*(char **)(it))
/**
 * Finds the left and right extent of a run of menu items.
 *
 * @param it First item.
 * @param n Number of items.
 * @param x Left origin.
 * @param margins Receives the smallest and largest edge.
 */
void std_menugetmargins(MenuItem *it, int n, short x, short *margins) {
	int i;
	int xx = x;
	margins[0] = 32767;
	margins[1] = -32768;
	for (i = 0; i < n; i++, it++) {
		short left;
		short w = 100;
		short right;
		int ofs = it->unk00[2];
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
extern void textSize(int *w, int *h, char *s);
/**
 * Creates the box of one menu item and advances the layout cursor.
 *
 * @param b Box to fill.
 * @param p Layout cursor, advanced past the item.
 * @param it Item to place.
 */
void std_menuitemmake(Box *b, short *p, MenuItem *it) {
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
		x = (window.pad0[3] - sz[0]) / 2 + p[0];
	}
	makebox(b, x, y, sz[0], sz[1], it->id, 0, draw_menuitem);
	b->unk10 = (int)it;
#ifdef VERSION_US_1_1
	b->unk14 = (int)MENU_ITEXT(it);
#else
	if ((int)MENU_ITEXT(it) < 1246) {
		b->unk14 = (int)languages[cur_language][(int)MENU_ITEXT(it)];
	} else {
		b->unk14 = (int)MENU_ITEXT(it);
	}
#endif
}
/**
 * Creates the boxes of a menu list.
 *
 * @param start First box to use.
 * @param menu List to lay out.
 * @return Number of boxes used.
 */
int std_menulistmake(Box *start, MenuList *menu)
{
	Box *b = start;
	MenuList *list = menu;
	MenuItem *it = list->items;
	register Box *boxes __asm__("$21") = b;
	short pos[2];
	unsigned char *first = (unsigned char *)&list->unk02[5];
	register int startIndex __asm__("$3");
	int i;
	register int shift __asm__("$4");
	register int advance __asm__("$3");

	shift = window.yshift;
	pos[1] = (short)list->unk02[2] >> shift;
	startIndex = first[front->index];
	i = startIndex;
	advance = startIndex << 5;
	it = (MenuItem *)((char *)it + advance);
	for (; i < first[front->index] + list->unk02[0] && i < list->numitems; i++, b++, it++) {
		pos[0] = ((short)list->unk02[1] + (short)it->unk00[2]) >> window.xshift;
		std_menuitemmake(b, pos, it);
		pos[1] += ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) - 1;
	}
	return b - boxes;
}
#ifndef MENUS_STD_DECLS
#define MENUS_STD_DECLS
typedef struct {
	int pad0[3];
	int h;
} MenuFont;
typedef struct {
	int pad0[22];
	int xshift;
	int yshift;
} MenuWindow;
extern MenuWindow window;
extern MenuFont *curfont;
extern unsigned char fontflags;
extern int menuitem_normalfont;
extern int menuitem_bigfont;
extern int textSelect(int font);
extern int std_menulistmake(Box *b, MenuList *list);
extern void std_menuitemmake(Box *b, short *pos, MenuItem *it);
#endif
/**
 * Creates the boxes of a whole menu.
 *
 * @param b First box to use.
 * @param m Menu to lay out.
 * @return Number of boxes used.
 */
int std_menumake(Box *b, Menu *m) {
	Box *boxes = b;
	int i;
	short pos[2];
	int old = textSelect(menuitem_normalfont);
	MenuItem *it = m->items;
	for (i = 0; i < m->numitems; i++, it++) {
		if (it->flags & 2) {
			b += std_menulistmake(b, (MenuList *)it->data);
			continue;
		}
		if (it->flags & 0x100) {
			textSelect(menuitem_bigfont);
		}
		pos[0] = ((short)m->unk04[0] + (short)it->unk00[2]) >> window.xshift;
		if (!(it->flags & 0x20)) {
			pos[1] = (((short *)m)[3] + (short)it->unk00[3]) >> window.yshift;
		} else {
			pos[1] += (((short)it->unk00[3] - 2) >> window.yshift) + ((fontflags & 1) ? (curfont->h >> 1) : curfont->h);
		}
		std_menuitemmake(b, pos, it);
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
 * Finds a menu item by id, searching inside lists too.
 *
 * @param m Menu to search.
 * @param id Item id.
 * @return The item, or null when none matches.
 */
MenuItem *menuitem(Menu *m, unsigned short id) {
	int i;
	MenuItem *it = m->items;
	for (i = 0; i < m->numitems; i++, it++) {
		if (it->flags & 2) {
			MenuList *list = (MenuList *)it->data;
			int j;
			MenuItem *sub = list->items;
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
 * Finds the item of a menu that is marked as selected.
 *
 * @param m Menu to search.
 * @return The selected item, or null.
 */
MenuItem *menuitemGetSelect(Menu *m) {
	int i;
	MenuItem *it = m->items;
	for (i = 0; i < m->numitems; i++, it++) {
		if (it->flags & 2) {
			MenuList *list = (MenuList *)it->data;
			int j;
			MenuItem *sub = list->items;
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
 * Marks one item as selected and clears the mark on others.
 *
 * @param m Menu to change.
 * @param id Id of the item to select.
 */
void menuitemSelect(Menu *m, unsigned short id) {
	MenuItem *it;
	while ((it = menuitemGetSelect(m))) {
		it->flags &= ~0x80;
	}
	it = menuitem(m, id);
	if (it) {
		it->flags |= 0x80;
	}
}

/**
 * Records the item under the focus of a page as the highlighted one.
 *
 * @param p Page to read.
 */
void menuitemHighlight(Page *p) {
	Box *b = frontGetBox(p, p->curbox);
	if (b) {
		highlightitem[front->index] = b->unk10;
	} else {
		highlightitem[front->index] = 0;
	}
}

/**
 * Finds the list of a menu that holds an item.
 *
 * @param m Menu to search.
 * @param id Item id.
 * @return The list, or null when the item is not in a list.
 */
MenuList *isinlist(Menu *m, unsigned short id) {
	int i;
	MenuItem *it = m->items;
	for (i = 0; i < m->numitems; i++, it++) {
		if (it->flags & 2) {
			MenuList *list = (MenuList *)it->data;
			int j;
			MenuItem *sub = list->items;
			for (j = 0; j < list->numitems; j++, sub++) {
				if (sub->id == id) {
					return list;
				}
			}
		}
	}
	return 0;
}

extern int menujoy;
int joyNewBut(int pad);
void frontPageSet(int index, void *page);
void gvSetValue(MenuVariable *var, int value);

/**
 * Standard tick of a menu page, which moves the focus and edits the focused item.
 *
 * @param p Page being ticked.
 * @param m Menu of the page.
 */
void std_menutick(Page *p, Menu *m) {
	MenuItem *it;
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
		MenuItem *items = list->items;
		int index = it - items;
		unsigned char *first = (unsigned char *)&list->unk02[5];
		int row = index - first[front->index];
		if (row <= 0) {
			first[front->index] = index - 1 > -1 ? index - 1 : 0;
		} else if (row >= list->unk02[0] - 1) {
			first[front->index] = index - list->unk02[0] + 2;
		}
		if (index >= list->numitems - 1) {
			first[front->index] = list->numitems - list->unk02[0];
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
		if (list && (list->unk02[3] & 1)) {
			menuitemSelect(m, p->curbox);
			list->unk02[4] = p->curbox;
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

__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.globl menujoy\n"
	"menujoy:\n"
	"\t.word 0x00000000, 0x00000000, 0x0000335e, 0x00000000\n"
	"\t.byte 0x25, 0x64, 0x00\n"
	"\t.globl menuitemflash\n"
	"menuitemflash:\n"
	"\t.byte 0x00\n"
	"\t.globl menuitem_fgcol\n"
	"menuitem_fgcol:\n"
	"\t.word 0x00000000\n"
	"\t.globl menuitem_bgcol\n"
	"menuitem_bgcol:\n"
	"\t.word 0x00000000\n"
	"\t.globl menuitem_normalfont\n"
	"menuitem_normalfont:\n"
	"\t.word 0x00000000\n"
	"\t.globl menuitem_bigfont\n"
	"menuitem_bigfont:\n"
	"\t.word 0x00000000\n"
	"\t.popsection\n"
);
