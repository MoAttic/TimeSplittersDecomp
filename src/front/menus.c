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
	short curbox;
	short unk06;
	Box *boxes;
	int numboxes;
} Page;

typedef struct {
	int index;
} FrontDef;

typedef struct MenuItem {
	unsigned short unk00[4];
	unsigned short id;
	unsigned short flags;
	void *data;
	int unk10[4];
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

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/std_drawmenuitemtext.s\"\n"
	"\t.include \"asm/fn/draw_slider.s\"\n"
	"\t.include \"asm/fn/draw_menuitem.s\"\n"
	"\t.include \"asm/fn/std_menugetmargins.s\"\n"
	"\t.include \"asm/fn/std_menuitemmake.s\"\n"
	"\t.include \"asm/fn/std_menulistmake.s\"\n"
	"\t.popsection\n"
);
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

void menuitemHighlight(Page *p) {
	Box *b = frontGetBox(p, p->curbox);
	if (b) {
		highlightitem[front->index] = b->unk10;
	} else {
		highlightitem[front->index] = 0;
	}
}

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

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.include \"asm/fn/std_menutick.s\"\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
);

int highlightitem[4] = { 0 };

__asm__(
	".pushsection .lit4,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.word 0x3ecccccd, 0x3cf5c28f\n"
	"\t.popsection\n"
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
