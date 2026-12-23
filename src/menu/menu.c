/* TimeSplitters (USA) v2.00, menu/menu.c. */
typedef struct MenuItem {
	void *text;
	unsigned char xalign;
	unsigned char pad05;
	unsigned short x;
	struct MenuItem *xref;
	unsigned char yalign;
	unsigned char pad0d;
	unsigned short y;
	struct MenuItem *yref;
	unsigned char flags;
	unsigned char pad15[3];
	void *func;
	void *arg;
} MenuItem;

typedef struct Menu {
	char *title;
	unsigned char numitems;
	unsigned char pad05[3];
	MenuItem *focus;
	void *unk0c;
} Menu;

typedef struct {
	int joynum;
	int pad[199];
	int crosshair;
	int pad204[2];
	float crosshair_x;
	float crosshair_y;
} Player;

typedef struct {
	int x;
	int y;
	int pad08;
	int w;
	int xoff;
	int yoff;
	int pad18[2];
	int h;
	int w2;
} Window;

extern void text_data_split(void);
extern char **languages[];
extern Window window;
extern Player *currentplayer;
extern int debugmenuGetJoyMode(void);
extern void debugmenuEnd(void);
extern int joyNewBut(int joy);
extern void joyClearAll(int joy);
extern void joyClearButs(int joy, int mask);
extern void textSize(int *w, int *h, char *text);
extern void textPrint(int *x, int *y, char *text, unsigned int rgba);
extern void dlFillRectangle(int x1, int y1, int x2, int y2, unsigned int rgba);
extern void guiDrawBox(int x1, int y1, int x2, int y2, unsigned int c1, unsigned int c2);

Menu *menustack[10] = { 0 };
Menu *debugmenustack[10] = { 0 };
int menu_stackpos = 0;
int debugmenu_stackpos = 0;
Menu *curmenu = 0;
Menu *debugcurmenu = 0;
int debugmode = 0;
char *in_message = 0;
void (*in_message_ticker)(void) = 0;

/* Split boundary helper for debugmenu/ontext until sections.tsv split is adjusted */
static const int on_str_pad = 0;
static const int on_str_word = 0x000a6e4f;

/* Language index GP variable */
extern int cur_language;

/**
 * Swaps the active menu stack with the saved debug stack.
 */
void toggledebug(void) {
	int i;
	Menu *tmp_cur;
	int tmp_pos;
	for (i = 0; i < 10; i++) {
		Menu *m = menustack[i];
		menustack[i] = debugmenustack[i];
		debugmenustack[i] = m;
	}
	tmp_pos = menu_stackpos;
	menu_stackpos = debugmenu_stackpos;
	debugmenu_stackpos = tmp_pos;
	tmp_cur = curmenu;
	curmenu = debugcurmenu;
	debugcurmenu = tmp_cur;
	debugmode = 1 - debugmode;
}

/**
 * Moves the focus to the next focusable item, wrapping around.
 */
void focusnext(void) {
	MenuItem *first = 0;
	MenuItem *next = 0;
	int found = 0;
	int i;
	for (i = 0; i < curmenu->numitems; i++) {
		MenuItem *it = &((MenuItem *)(curmenu + 1))[i];
		if (it->flags & 1) {
			if (!first) {
				first = it;
			}
			if (!next) {
				if (found) {
					next = it;
				}
			}
			if (it == curmenu->focus) {
				found = 1;
			}
		}
	}
	curmenu->focus = next ? next : first;
}

/**
 * Moves the focus to the previous focusable item, wrapping around.
 */
void focusprev(void) {
	MenuItem *last = 0;
	MenuItem *prev = 0;
	int found = 0;
	int i = curmenu->numitems - 1;
	for (; i >= 0; i--) {
		MenuItem *it = &((MenuItem *)(curmenu + 1))[i];
		if (it->flags & 1) {
			if (!last) {
				last = it;
			}
			if (!prev) {
				if (found) {
					prev = it;
				}
			}
			if (it == curmenu->focus) {
				found = 1;
			}
		}
	}
	curmenu->focus = prev ? prev : last;
}

/**
 * Tells whether a pointer value points at text data rather than at a function.
 *
 * @param ptr Pointer value to test.
 * @return 1 when the value lies above the text and data split marker, else 0.
 * @note Menu item labels can be either a string or a function that returns one, and this test
 *   tells them apart by address.
 */
int istext(unsigned int ptr) {
	return ptr > (unsigned int)text_data_split;
}

/**
 * Calls a label function of a menu item.
 *
 * @param fn Label function.
 * @param it Item to pass to it.
 * @return The text the function returns.
 */
void *gettextfromfunction(void *(*fn)(MenuItem *), MenuItem *it) {
	return fn(it);
}

/**
 * Measures the size of a menu item from its text.
 *
 * @param it Item to measure.
 * @param sz Receives the width and height in pixels.
 */
void menuitemCalcSize(MenuItem *it, int *sz) {
	unsigned int text = (unsigned int)it->text;
	if (!istext(text)) {
		text = (unsigned int)gettextfromfunction((void *(*)(MenuItem *))text, it);
	}
#ifndef VERSION_US_1_1
	if ((int)text < 1246) {
		text = (unsigned int)languages[cur_language][(int)text];
	}
#endif
	textSize(sz, sz + 1, (char *)text);
}

/**
 * Computes one coordinate of an item from its alignment.
 *
 * @param align Alignment mode.
 * @param x Anchor coordinate.
 * @param sz Item size along this axis.
 * @param r1 Start of the reference range.
 * @param r2 End of the reference range.
 * @return Position along this axis.
 */
int menuitemCalcPos(int align, int x, int sz, int r1, int r2) {
	int res = 0;
	switch (align) {
	case 0:
		res = x;
		break;
	case 1:
		res = r1 + x;
		break;
	case 2:
		res = (r1 + r2) / 2 + x;
		break;
	case 3:
		res = r2 + x;
		break;
	case 4:
		res = (r1 + x) - sz / 2;
		break;
	case 5:
		res = ((r1 + r2) / 2 + x) - sz / 2;
		break;
	case 6:
		res = (r2 + x) - sz / 2;
		break;
	case 7:
		res = (r1 + x) - sz;
		break;
	case 8:
		res = ((r1 + r2) / 2 + x) - sz;
		break;
	case 9:
		res = (r2 + x) - sz;
		break;
	}
	return res;
}

/**
 * Measures an item and places it relative to its reference item.
 *
 * @param it Item to place.
 */
void menuitemInit(MenuItem *it) {
	int sz[2];
	int refsz[2];
	int refpos = 0;
	MenuItem *ref;
	menuitemCalcSize(it, sz);
	ref = it->xref;
	if (ref) {
		menuitemCalcSize(ref, refsz);
		refpos = ref->x;
	}
	it->x = menuitemCalcPos(it->xalign, it->x, sz[0], refpos, refpos + refsz[0]);
	it->xalign = 0;
	ref = it->yref;
	if (ref) {
		menuitemCalcSize(ref, refsz);
		refpos = ref->y;
	}
	it->y = menuitemCalcPos(it->yalign, it->y, sz[1], refpos, refpos + refsz[1]);
	it->yalign = 0;
}

void menuEnd(void);
void focusprev(void);

/**
 * Pushes a menu on the stack, lays out its items and focuses the first one.
 *
 * @param m Menu to open.
 */
void menuStart(Menu *m) {
	int i;
	int pos;
	if (debugmenuGetJoyMode() == 1 && !debugmode) {
		toggledebug();
	}
	pos = menu_stackpos;
	menustack[pos] = m;
	menu_stackpos = pos + 1;
	curmenu = m;
	for (i = 0; i < curmenu->numitems; i++) {
		menuitemInit(&((MenuItem *)(curmenu + 1))[i]);
	}
	if (!curmenu->focus) {
		focusnext();
	}
	joyClearAll(currentplayer->joynum);
}

/**
 * Pops the top menu, and closes the debug menu when the stack is empty.
 */
void menuEnd(void) {
	menu_stackpos--;
	if (menu_stackpos == 0) {
		if (debugmenuGetJoyMode() == 1) {
			toggledebug();
			debugmenuEnd();
		}
		curmenu = 0;
	} else {
		curmenu = menustack[menu_stackpos - 1];
	}
	joyClearAll(currentplayer->joynum);
}

/**
 * Reads the controller each frame and moves the focus or runs the focused item.
 */
void menuTick(void) {
	if (curmenu != 0) {
		if (joyNewBut(currentplayer->joynum) & 0x1000) {
			focusprev();
		}
		if (joyNewBut(currentplayer->joynum) & 0x4000) {
			focusnext();
		}
		if (joyNewBut(currentplayer->joynum) & 0x40) {
			MenuItem *item = curmenu->focus;
			unsigned char flags = item->flags;

			if (flags & 4) {
				((void (*)(MenuItem *))item->func)(item);
			} else if (flags & 0x40) {
				menuStart((Menu *)item->func);
			} else if (flags & 0x80) {
				menuEnd();
			}
		}
		if (joyNewBut(currentplayer->joynum) & 0x800) {
			menuEnd();
		}
	}
}

/**
 * Draws one menu item, highlighted when focused.
 *
 * @param it Item to draw.
 */
void menuitemGfx(MenuItem *it) {
	int pos[2];
	unsigned int col;
	unsigned int text;
	pos[0] = window.x + it->x;
	pos[1] = window.yoff + it->y;
	if (it == curmenu->focus || ((it->flags & 2) && (MenuItem *)it->func == curmenu->focus)) {
		col = 0x557f557f;
	} else {
		col = 0x007f0070;
	}
	text = (unsigned int)it->text;
	if (!istext(text)) {
		text = (unsigned int)gettextfromfunction((void *(*)(MenuItem *))text, it);
	}
#ifndef VERSION_US_1_1
	if ((int)text < 1246) {
		text = (unsigned int)languages[cur_language][(int)text];
	}
#endif
	textPrint(&pos[0], &pos[1], (char *)text, col);
}

/**
 * Draws the active menu and its crosshair.
 */
void menuGfx(void) {
	if (currentplayer->crosshair) {
		register int scaledHeight asm("$2");
		int x = window.x;
		int y = window.yoff;
		register int w asm("$3") = window.xoff;
		int h = window.w2;
		x += w;
		y += h;
		w = (int)(w * 0.8f);
		scaledHeight = (int)(h * 0.8f);
		x += (int)(currentplayer->crosshair_x * w);
		y += (int)(currentplayer->crosshair_y * scaledHeight);
		dlFillRectangle(x, y - 8, x, y - 3, 0xff0080);
		dlFillRectangle(x, y + 3, x, y + 8, 0xff0080);
		dlFillRectangle(x - 15, y, x - 5, y, 0xff0080);
		dlFillRectangle(x + 5, y, x + 15, y, 0xff0080);
	}
	if (curmenu) {
		int size[2], titleWidth, titleHeight, titleX, titleY;
		register int left asm("$22") = 1000;
		int top = 1000;
		register int right asm("$23") = 0;
		register int bottom asm("$20") = 0;
		int i;
		register int y asm("$16");
		register int x1 asm("$2");
		register int x2 asm("$3");
		register int y1 asm("$17");
		register int y2 asm("$19");
		register int fillLeft asm("$18");
		register int fillRight asm("$20");
		register int borderLeft asm("$22");
		register int borderRight asm("$23");
		register int borderBottom asm("$20");
		for (i = 0; i < curmenu->numitems; i++) {
			MenuItem *item = &((MenuItem *)(curmenu + 1))[i];
			menuitemCalcSize(item, size);
			if (item->x < left) left = item->x;
			if (item->y < top) top = item->y;
			if (item->x + size[0] > right) right = item->x + size[0];
			if (item->y + size[1] > bottom) bottom = item->y + size[1];
		}
		textSize(&titleWidth, &titleHeight, curmenu->title);
		titleX = (left + right - titleWidth) >> 1;
		titleY = top - titleHeight - 4;
		if (titleX < left) left = titleX;
		if (titleX + titleWidth > right) right = titleX + titleWidth;
		titleX += window.x;
		y2 = window.yoff;
		y = titleY += y2;
		x1 = window.x + left;
		x2 = window.x + right;
		y1 = y2 + top;
		y2 += bottom;
		top = y1 - 2;
		fillRight = x2 + 5;
		fillLeft = x1 - 5;
		borderLeft = x1 - 6;
		borderRight = x2 + 6;
		dlFillRectangle(fillLeft, y + 1, fillRight, y1 - 3, 96);
		dlFillRectangle(fillLeft, y1 - 1, fillRight, y2 + 5, 96);
		borderBottom = y2 + 6;
		dlFillRectangle(borderLeft, y, borderRight, y, 0x7f0070);
		dlFillRectangle(borderLeft, top, borderRight, top, 0x7f0070);
		dlFillRectangle(borderLeft, borderBottom, borderRight, borderBottom, 0x7f0070);
		dlFillRectangle(borderLeft, y, borderLeft, borderBottom, 0x7f0070);
		dlFillRectangle(borderRight, y, borderRight, borderBottom, 0x7f0070);
		textPrint(&titleX, &titleY, curmenu->title, 0x7f0070);
		for (i = 0; i < curmenu->numitems; i++) menuitemGfx(&((MenuItem *)(curmenu + 1))[i]);
	}
}

void menuEndMessage(void);

/**
 * Default message ticker that ends the message on a button press.
 */
void menuDefMsgWaitFunc(void) {
	if (joyNewBut(currentplayer->joynum) & 0x8f0) {
		joyClearButs(currentplayer->joynum, 0xffff);
		menuEndMessage();
	}
}

/**
 * Shows a message box and clears the pressed buttons.
 *
 * @param msg Message text.
 * @param tick Ticker run every frame while the message is shown, or null.
 * @note Ignored when a message is already shown.
 */
void menuStartMessage(char *msg, void (*tick)(void)) {
	if (!in_message) {
		in_message = msg;
		in_message_ticker = tick;
		joyClearButs(currentplayer->joynum, 0xffff);
	}
}

/**
 * Closes the current message box.
 */
void menuEndMessage(void) {
	in_message = 0;
	in_message_ticker = 0;
}

/**
 * Draws the message box text on a centered panel.
 */
void menuTextBoxGfx(void) {
	int w;
	int h;
	int x;
	int y;
	if (!in_message) {
		return;
	}
	textSize(&w, &h, in_message);
	x = window.x + (((window.w - w) - 12) >> 1);
	y = window.yoff + (((window.h - h) - 4) >> 1);
	guiDrawBox(x, y, x + w + 11, y + h + 3, 0x007f0070, 0x00200060);
	x += 6;
	y += 2;
	textPrint(&x, &y, in_message, 0x007f0070);
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
	".pushsection .rodata,\"a\",@progbits\n"
	".globl viewPropText\nviewPropText:\n"
	"\t.asciz \"ViewProp\"\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
);
