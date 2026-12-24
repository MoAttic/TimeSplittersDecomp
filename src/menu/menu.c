/* TimeSplitters (USA) v2.00, menu/menu.c. */
#include "../../include/menu_layout.h"
#include "../../include/menu.h"
#include "../../include/boss.h"
#include "../../include/ilink.h"
#include "../../include/debugmenu.h"
#include "../../include/gui.h"
#include "../../include/joy.h"




#include "../../include/text.h"
#include "../../include/dl.h"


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


/**
 * Swaps between the game menu state and the debug menu state.
 *
 * @behavior Exchanges both 10 entry menu stacks, their depths and the current menu, and flips
 *   debugmode.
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
 * Moves the focus to the next focusable item of the current menu.
 *
 * @behavior Picks the next item with flag bit 1, wrapping to the first. Sets no focus when there
 *   is none. curmenu MUST be set.
 */
void focusnext(void) {
	MenuMenuItem *first = 0;
	MenuMenuItem *next = 0;
	int found = 0;
	int i;
	for (i = 0; i < curmenu->numitems; i++) {
		MenuMenuItem *it = &((MenuMenuItem *)(curmenu + 1))[i];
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
 * Moves the focus to the previous focusable item of the current menu.
 *
 * @behavior Picks the previous item with flag bit 1, wrapping to the last. Sets no focus when
 *   there is none. curmenu MUST be set.
 */
void focusprev(void) {
	MenuMenuItem *last = 0;
	MenuMenuItem *prev = 0;
	int found = 0;
	int i = curmenu->numitems - 1;
	for (; i >= 0; i--) {
		MenuMenuItem *it = &((MenuMenuItem *)(curmenu + 1))[i];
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
 * Tells whether a menu label value is text rather than a label function.
 *
 * @behavior Compares the address with textDataSplit. No side effects.
 * @param ptr Label value of a menu item.
 * @return 1 when it lies above the split between code and data, else 0.
 */
int istext(unsigned int ptr) {
	return ptr > (unsigned int)textDataSplit;
}

/**
 * Gets the label of a menu item from its label function.
 *
 * @behavior Calls fn with the item.
 * @param fn Label function.
 * @param it Item passed to it.
 * @return Whatever the function returns.
 */
void *gettextfromfunction(void *(*fn)(MenuMenuItem *), MenuMenuItem *it) {
	return fn(it);
}

/**
 * Measures the label of a menu item.
 *
 * @behavior Resolves a label function and, except in us-1.1, a language string number below 1246,
 *   then calls textSize.
 * @param it Item to measure.
 * @param sz Receives the width in sz[0] and the height in sz[1], in pixels.
 */
void menuitemCalcSize(MenuMenuItem *it, int *sz) {
	unsigned int text = (unsigned int)it->text;
	if (!istext(text)) {
		text = (unsigned int)gettextfromfunction((void *(*)(MenuMenuItem *))text, it);
	}
#ifndef VERSION_US_1_1
	if ((int)text < 1246) {
		text = (unsigned int)languages[cur_language][(int)text];
	}
#endif
	textSize(sz, sz + 1, (char *)text);
}

/**
 * Computes one coordinate of an item from its alignment mode.
 *
 * @behavior Modes 0 to 3 offset from nothing, r1, the middle or r2. Modes 4 to 6 also back off
 *   half the size, and 7 to 9 the whole size, from r1, the middle or r2. No side effects.
 * @param align Alignment mode, 0 through 9.
 * @param x Offset from the anchor.
 * @param sz Size of the item along this axis.
 * @param r1 Start of the reference range.
 * @param r2 End of the reference range.
 * @return The position, or 0 for any other mode.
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
 * Resolves the aligned position of a menu item into coordinates.
 *
 * @behavior Places x and y relative to the reference items and then sets both alignment modes to
 *   0.
 * @param it Item to place. Its reference items MUST already be placed.
 * @hazard With no reference item on an axis, modes other than 0 use stale or unset reference
 *   values.
 */
void menuitemInit(MenuMenuItem *it) {
	int sz[2];
	int refsz[2];
	int refpos = 0;
	MenuMenuItem *ref;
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
 * Opens a menu on top of the menu stack.
 *
 * @behavior Switches to the debug stack when the joy mode is 1, pushes m, places its items,
 *   focuses the first focusable one and clears the pad.
 * @param m Menu followed in memory by its items.
 * @hazard The stack holds 10 menus and the depth is not checked.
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
		menuitemInit(&((MenuMenuItem *)(curmenu + 1))[i]);
	}
	if (!curmenu->focus) {
		focusnext();
	}
	joyClearAll(currentplayer->joynum);
}

/**
 * Closes the top menu.
 *
 * @behavior Pops the stack and clears the pad. Emptying the debug stack switches back and calls
 *   debugmenuEnd.
 * @hazard A menu MUST be open, since the depth is not checked.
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
 * Handles the controller for the current menu.
 *
 * @behavior Buttons 0x1000 and 0x4000 move the focus, 0x40 runs the focused item (an action, a
 *   submenu or a close) and 0x800 closes the menu.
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
			MenuMenuItem *item = curmenu->focus;
			unsigned char flags = item->flags;

			if (flags & 4) {
				((void (*)(MenuMenuItem *))item->func)(item);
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
 * Draws one menu item.
 *
 * @behavior Prints its label at the window offset, highlighted when it or the item it labels has
 *   the focus.
 * @param it Item to draw. curmenu MUST be set.
 */
void menuitemGfx(MenuMenuItem *it) {
	int pos[2];
	unsigned int col;
	unsigned int text;
	pos[0] = window.x + it->x;
	pos[1] = window.yoff + it->y;
	if (it == curmenu->focus || ((it->flags & 2) && (MenuMenuItem *)it->func == curmenu->focus)) {
		col = 0x557f557f;
	} else {
		col = 0x007f0070;
	}
	text = (unsigned int)it->text;
	if (!istext(text)) {
		text = (unsigned int)gettextfromfunction((void *(*)(MenuMenuItem *))text, it);
	}
#ifndef VERSION_US_1_1
	if ((int)text < 1246) {
		text = (unsigned int)languages[cur_language][(int)text];
	}
#endif
	textPrint(&pos[0], &pos[1], (char *)text, col);
}

/**
 * Draws the crosshair and the current menu.
 *
 * @behavior Draws the crosshair when the player has one, then a bordered panel around the items
 *   with the title above them and every item.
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
			MenuMenuItem *item = &((MenuMenuItem *)(curmenu + 1))[i];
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
		for (i = 0; i < curmenu->numitems; i++) menuitemGfx(&((MenuMenuItem *)(curmenu + 1))[i]);
	}
}

void menuEndMessage(void);

/**
 * Closes the message box on a button press.
 *
 * @behavior When a button in 0x8f0 is newly pressed, clears the pad and calls menuEndMessage.
 */
void menuDefMsgWaitFunc(void) {
	if (joyNewBut(currentplayer->joynum) & 0x8f0) {
		joyClearButs(currentplayer->joynum, 0xffff);
		menuEndMessage();
	}
}

/**
 * Shows a message box.
 *
 * @behavior Stores the text and ticker and clears the pad. Does nothing while a message is
 *   already shown.
 * @param msg Message text. The pointer is kept, so it MUST stay valid while shown.
 * @param tick Function debugmenuTick runs every frame, or null.
 */
void menuStartMessage(char *msg, void (*tick)(void)) {
	if (!in_message) {
		in_message = msg;
		in_message_ticker = tick;
		joyClearButs(currentplayer->joynum, 0xffff);
	}
}

/**
 * Closes the message box.
 *
 * @behavior Clears the message and its ticker.
 */
void menuEndMessage(void) {
	in_message = 0;
	in_message_ticker = 0;
}

/**
 * Draws the message box.
 *
 * @behavior Draws a box sized to the message in the middle of the window and prints the message
 *   in it. Does nothing with no message.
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
