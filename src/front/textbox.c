#include "../../include/textbox.h" /* TimeSplitters (USA) v2.00, front/textbox.c. */
#include "../../include/boss.h"


#ifdef VERSION_US_2_0
__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
	"\t.globl textbox\n"
	"textbox:\n"
	"\t.word 0x00000000\n"
	"\t.globl textbox_dash\n"
	"textbox_dash:\n"
	"\t.word 0x00000a2d\n"
	"\t.popsection\n"
	".pushsection .bss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl tbinfo\n"
	"tbinfo:\n"
	"\t.space 240\n"
	"\t.popsection\n"
);
#else
__asm__(
	".include \"asm/data/front/textbox.c.0/sdata.s\"\n"
	".include \"asm/data/front/textbox.c.0/bss.s\"\n"
#ifdef VERSION_US_1_1
	".pushsection .rodata\ntextbox_help:\n.popsection\n"
	".include \"asm/data/front/textbox.c.0/rodata.s\"\n"
#endif
);
#endif

#include "../../include/textbox_layout.h"
void stringeditSet(int idx);
int joyNewBut(int idx);
void soundStart(int id, int arg);
int textSelect(int font);
int textWidth(char *text);
#include "../../include/gui.h"
#include "../../include/timer.h"
#ifdef VERSION_US_1_1
__asm__(".set editCursor, textbox - 36");
#else
__asm__(".set editCursor, textbox - 4");
#endif

void zoomboxDraw(int, int, int, int, unsigned int, unsigned int);
void dlFillRectangle(int, int, int, int, unsigned int);
void textSize(int *, int *, char *);
void textPrint(int *, int *, char *, unsigned int);
void textOutline(int, int, char *, unsigned int, unsigned int);

#ifndef VERSION_US_1_1

#define editDelete languages[cur_language][492]
#define editSpace languages[cur_language][493]
#define editCapsOn languages[cur_language][494]
#define editCapsOff languages[cur_language][495]
#define editOK languages[cur_language][496]
#define textbox_help languages[cur_language][497]
#endif

#define EDIT_HEIGHT ((fontflags & 1) ? curfont->height >> 1 : curfont->height)

#ifdef VERSION_US_1_1
/* The early build finishes the row coordinate before adding the column inset. */
__asm__(".macro editGridOrder\n"
	".macro addu dst,lhs,rhs\n.purgem addu\n"
	".ifc \\dst-\\lhs-\\rhs,$3-$3-8\n"
	".macro addu row,top,offset\n.purgem addu\n"
	"addu \\row,\\top,\\offset\n"
	"addiu \\dst,\\lhs,\\rhs\n.endm\n"
	".else\naddu \\dst,\\lhs,\\rhs\neditGridOrder\n.endif\n"
	".endm\n.endm\neditGridOrder");
#endif

/**
 * Draws the on screen keyboard and the text being edited.
 *
 * @param idx Text box index.
 * @param page Page the keyboard is on.
 * @param active Non zero when the box has the focus.
 */
void stringeditDraw(int idx, void *page, int active) {
	char str[16];
	int pos[4], x, y;
	int old = textSelect(1);
	int left, top;
	int keyX, keyY, keyWidth, col;
	int keyRight, keyBottom, helpY, start;
	unsigned int i;
	char *label;

	stringeditSet(idx);
	left = textboxWindow.x0 + textboxTextbox->x;
	top = textboxWindow.y0 + textboxTextbox->y;
	zoomboxDraw(left, top, left + textboxTextbox->w, top + textboxTextbox->h,
		0x2880, active ? 0x7f7f7f80 : 0x20202080);
	i = textboxTextbox->chartab[textboxTextbox->cy * 11 + textboxTextbox->cx];
	start = left + 8;
	{
#ifdef VERSION_US_1_1
		register int row __asm__("$2") = textboxTextbox->cy * 12 + 4;
#else
		int row = textboxTextbox->cy * 12 + 4;
#endif
		keyY = top + row;
	}
	if ((int)i >= 252) {
		keyX = start + specialcharcol[i - 252] * 24;
		keyWidth = specialcharw[i - 252] * 24;
	} else {
		keyX = start + textboxTextbox->cx * 24;
		keyWidth = 24;
	}
	{
#ifdef VERSION_US_1_1
		register int dx __asm__("$3") = textboxTextbox->cx * 24 + 8;
#else
		int dx = textboxTextbox->cx * 24 + 8;
#endif
#ifdef VERSION_US_1_1
		register int dy __asm__("$7") = textboxTextbox->cy * 12 + 4;
#else
		int dy = textboxTextbox->cy * 12 + 4;
#endif
		x = left + dx;
		y = top + dy;
	}
	keyRight = keyX + keyWidth;
	keyBottom = keyY + 11;
	dlFillRectangle(keyX, keyY, keyRight - 1, keyBottom, 0x8000 | textboxFlashalpha);
	col = 0;
	x = left + 20;
	label = 0;
	y = top + 10 - EDIT_HEIGHT / 2;
	helpY = top - 14;
	str[1] = 0;
	for (i = 0; i < 55; i++) {
		if (textboxTextbox->chartab[i] >= 252) {
			int special = textboxTextbox->chartab[i] - 252;
			if (col == specialcharcol[special]) {
				pos[0] = specialcharw[special] * 12 - 12;
				pos[0] = x + pos[0];
				fontflags |= 1;
				switch (textboxTextbox->chartab[i]) {
				case 254: label = editDelete; break;
				case 253: label = editSpace; break;
				case 252: label = textboxTextbox->chartab == chartab1 ? editCapsOn : editCapsOff; break;
				case 255: label = editOK; break;
				}
				pos[0] -= textWidth(label) / 2;
				pos[1] = y + 3;
				textPrint(pos, pos + 1, label, 0x407f4080);
				fontflags &= ~1;
			}
		} else {
			str[0] = textboxTextbox->chartab[i];
			pos[0] = x - textWidth(str) / 2;
			pos[1] = y;
			textPrint(pos, pos + 1, str, 0x64646480);
		}
		x += 24;
		if (++col == 11) {
			x -= 264;
			col = 0;
			y += 12;
		}
	}
	if (active) zoomboxDraw(keyX, keyY, keyRight, keyBottom, 0, 0x7f7f80);
	if (textboxTextbox->rows < 2) {
		int width;
		x = left + (textboxTextbox->w - textboxTextbox->pixelWidth) / 2;
		{
#ifdef VERSION_US_1_1
			register int line __asm__("$3") = top - 26;
#else
			int line = top - 26;
#endif
			y = line + textboxTextbox->h;
		}
		dlFillRectangle(x, y, x + textboxTextbox->pixelWidth, y + 10, 0x5080);
		width = textboxTextbox->buf ? textWidth((char *)textboxTextbox->buf) : 0;
		if (width) textOutline(x, y, (char *)textboxTextbox->buf, 0x40787880, 0x5080);
		if (active && (tickframenum & 16))
			textOutline(x + width, y, editCursor, 0x40787880, 0x5080);
	} else {
		int width = textboxTextbox->pixelWidth;
		int height = textboxTextbox->rows * EDIT_HEIGHT;
		textSize(pos + 2, pos + 3, (char *)textboxTextbox->buf);
		x = left;
		y = top + textboxTextbox->h + 8;
		zoomboxDraw(x, y, x + width + 32, y + (height + EDIT_HEIGHT) + 8,
			0x2880, active ? 0x7f7f7f80 : 0x20202080);
		x += 16;
		y += 4;
		textOutline(x, y - 1, (char *)textboxTextbox->title, textboxMenuitem_fgcol, textboxMenuitem_bgcol);
		y += EDIT_HEIGHT;
		dlFillRectangle(x, y, x + width - 1, y + height - 1, 0x5080);
		textPrint(&x, &y, (char *)textboxTextbox->buf, 0x40787880);
		if (active && (framenum & 16))
			textOutline(x, y, editCursor, 0x40787880, 0x5080);
	}
	textOutline(start, helpY + textboxTextbox->h, textbox_help, textboxMenuitem_fgcol, textboxMenuitem_bgcol);
	textSelect(old);
	if (!active)
		dlFillRectangle(left, top, left + textboxTextbox->w - 1, top + textboxTextbox->h - 1, 0x2860);
}

#ifdef VERSION_US_1_1
__asm__(".purgem editGridOrder");
#endif

/**
 * Processes controller input for the on screen keyboard.
 *
 * @param idx Text box index.
 */
void stringeditTick(int idx) {
	unsigned char ch;
	unsigned char str[2], *row;
	unsigned int pos;
	int i, lines, ok;
	register int font __asm__("$19");
	unsigned char *line, *p;

	stringeditSet(idx);
	if (front->flags & 0x3c) soundStart(141, 0);
	if (front->flags & 0x10) {
		row = textboxTextbox->chartab + textboxTextbox->cy * 11;
		ch = row[textboxTextbox->cx];
		while (row[textboxTextbox->cx] == ch) {
			if (--textboxTextbox->cx < 0) textboxTextbox->cx = 10;
		}
	} else if (front->flags & 0x20) {
		row = textboxTextbox->chartab + textboxTextbox->cy * 11;
		ch = row[textboxTextbox->cx];
		while (row[textboxTextbox->cx] == ch) {
			if (++textboxTextbox->cx >= 11) textboxTextbox->cx = 0;
		}
	} else if (front->flags & 4) {
		if (--textboxTextbox->cy < 0) textboxTextbox->cy = 4;
	} else if (front->flags & 8) {
		if (++textboxTextbox->cy >= 5) textboxTextbox->cy = 0;
	} else if (joyNewBut(idx) & 0x80) {
		goto erase;
	} else if (joyNewBut(idx) & 0x40) {
		pos = textboxTextbox->cy * 11 + textboxTextbox->cx;
		if (pos < 44) {
			str[0] = textboxTextbox->chartab[pos];
append:
			str[1] = 0;
			if (textboxTextbox->len < textboxTextbox->maxlen) {
				ok = 1;
				line = textboxTextbox->buf;
				lines = 1;
				{
					register int k __asm__("$6");
					for (k = 0; textboxTextbox->buf[k]; k++) {
						if (textboxTextbox->buf[k] == '\n') {
							line = &textboxTextbox->buf[k] + 1;
							lines++;
						}
					}
				}
				textboxTextbox->buf[textboxTextbox->len++] = str[0];
				textboxTextbox->buf[textboxTextbox->len] = 0;
				font = textSelect(1);
				if (textWidth((char *)line) > textboxTextbox->pixelWidth) {
					if (lines >= textboxTextbox->rows) goto reject;
					{
						if (str[0] == ' ') {
							textboxTextbox->buf[textboxTextbox->len - 1] = '\n';
						} else {
							p = &textboxTextbox->buf[textboxTextbox->len - 1];
							while (p >= line && *p != ' ') p--;
							if (p < line && textboxTextbox->len < textboxTextbox->maxlen) {
								textboxTextbox->buf[textboxTextbox->len - 1] = '\n';
								textboxTextbox->buf[textboxTextbox->len++] = str[0];
								textboxTextbox->buf[textboxTextbox->len] = 0;
							} else if (p < line) {
reject:
								ok = 0;
							} else {
								*p = '\n';
							}
						}
					}
				}
				if (ok) {
					soundStart(140, 0);
				} else {
					textboxTextbox->buf[--textboxTextbox->len] = 0;
					soundStart(142, 0);
				}
				textSelect(font);
			} else {
				soundStart(142, 0);
			}
		} else {
			register unsigned char key __asm__("$4") = textboxTextbox->chartab[pos];
			if (key == 0xfe) {
erase:
				if (textboxTextbox->len > 0) {
					textboxTextbox->buf[--textboxTextbox->len] = 0;
					soundStart(142, 0);
				}
			} else if (key == 0xfd) {
				str[0] = ' ';
				goto append;
			} else if (key == 0xfc) {
				textboxTextbox->chartab = textboxTextbox->chartab == chartab1 ? chartab2 : chartab1;
				soundStart(141, 0);
			} else if (key == 0xff) {
				for (i = 0; textboxTextbox->buf[i]; i++) {}
				while (i > 0 && textboxTextbox->buf[i - 1] == ' ') {
					textboxTextbox->buf[i - 1] = 0;
					i--;
				}
				if (!i) textboxTextbox->gridy = 1;
				else textboxTextbox->gridx = 1;
				soundStart(143, 0);
			}
		}
	} else if (joyNewBut(idx) & 0x10) {
		textboxTextbox->gridy = 1;
		soundStart(142, 0);
	}
}

/**
 * Starts editing a text buffer.
 *
 * @param idx Text box index.
 * @param buf Buffer to edit.
 * @param maxlen Maximum length of the text.
 * @param mode Edit mode.
 * @param pixelWidth Extra mode value.
 * @param x Left edge of the box.
 * @param y Top edge of the box.
 */
void stringeditStart(int idx, unsigned char *buf, int maxlen, int mode, int pixelWidth, int x, int y) {
	stringeditSet(idx);
	textboxTextbox->maxlen = maxlen;
	textboxTextbox->buf = buf;
	textboxTextbox->x = x;
	textboxTextbox->y = y;
	textboxTextbox->gridx = 0;
	textboxTextbox->gridy = 0;
	textboxTextbox->len = 0;
	while (buf[textboxTextbox->len]) {
		textboxTextbox->len++;
	}
	textboxTextbox->rows = mode;
	textboxTextbox->pixelWidth = pixelWidth;
	if (!x) {
		textboxTextbox->x = (textboxWindow.xc - textboxWindow.x0) - 140;
	}
	if (!y) {
		textboxTextbox->y = (textboxWindow.yc - textboxWindow.y0) - 46;
	}
	textboxTextbox->w = 280;
	textboxTextbox->h = 92;
	if (mode >= 3) {
		textboxTextbox->h = 79;
	}
	textboxTextbox->cx = 0;
	textboxTextbox->cy = 0;
	textboxTextbox->chartab = chartab1;
	textboxTextbox->title = 0;
}

/**
 * Selects the text box that later calls act on.
 *
 * @param idx Text box index.
 */
void stringeditSet(int idx) {
	textboxTextbox = &tbinfo[idx];
}

__asm__(
	".pushsection .text,\"ax\",@progbits\n"
	"\tnop\n"
	"\t.popsection\n"
);

int specialcharcol[4] = { 0, 3, 7, 9 };
int specialcharw[4] = { 3, 4, 2, 2 };

unsigned char chartab1[56] = {
	'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P',
	'Q','R','S','T','U','V','W','X','Y','Z','+','-','.','(',')','&',
	'?','1','2','3','4','5','6','7','8','9','0','!',0xfc,0xfc,0xfc,0xfd,
	0xfd,0xfd,0xfd,0xfe,0xfe,0xff,0xff,0
};

unsigned char chartab2[56] = {
	'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p',
	'q','r','s','t','u','v','w','x','y','z','+','-','.','(',')','&',
	'?','1','2','3','4','5','6','7','8','9','0','!',0xfc,0xfc,0xfc,0xfd,
	0xfd,0xfd,0xfd,0xfe,0xfe,0xff,0xff,0
};
