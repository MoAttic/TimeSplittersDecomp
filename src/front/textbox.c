/* TimeSplitters (USA) v2.00, front/textbox.c. */
typedef struct {
	int x;
	int y;
	int w;
	int h;
	int unk10;
	int unk14;
	int len;
	unsigned char *chartab;
	int gridx;
	int gridy;
	int cx;
	int cy;
	unsigned char *buf;
	int maxlen;
	int unk38;
} StringEdit;

typedef struct {
	int x0, x1, xc, w, hw;
	int y0, y1, yc, h, hh;
} Window;

extern Window window;
extern StringEdit *textbox;
extern StringEdit tbinfo[4];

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

extern unsigned char chartab1[56];
extern unsigned char chartab2[56];
extern struct FrontState { int pad[3]; int flags; } *front;
void stringeditSet(int idx);
int joyNewBut(int idx);
void soundStart(int id, int arg);
int textSelect(int font);
int textWidth(char *text);
extern int specialcharcol[4], specialcharw[4];
extern unsigned char fontflags, flashalpha;
extern struct EditFont { int pad[3], height; } *curfont;
extern int tickframenum, framenum;
extern unsigned int menuitem_fgcol, menuitem_bgcol;
#ifdef VERSION_US_1_1
__asm__(".set editCursor, textbox - 36");
#else
__asm__(".set editCursor, textbox - 4");
#endif
extern char editCursor[4];
void zoomboxDraw(int, int, int, int, unsigned int, unsigned int);
void dlFillRectangle(int, int, int, int, unsigned int);
void textSize(int *, int *, char *);
void textPrint(int *, int *, char *, unsigned int);
void textOutline(int, int, char *, unsigned int, unsigned int);

#ifdef VERSION_US_1_1
extern char textbox_help[];
extern char editDelete[] __asm__("textbox-28");
extern char editSpace[] __asm__("textbox-20");
extern char editCapsOn[] __asm__("textbox-12");
extern char editCapsOff[] __asm__("textbox_help-16");
extern char editOK[] __asm__("textbox-4");
#else
extern int cur_language;
extern char **languages[];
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
	left = window.x0 + textbox->x;
	top = window.y0 + textbox->y;
	zoomboxDraw(left, top, left + textbox->w, top + textbox->h,
		0x2880, active ? 0x7f7f7f80 : 0x20202080);
	i = textbox->chartab[textbox->cy * 11 + textbox->cx];
	start = left + 8;
	{
#ifdef VERSION_US_1_1
		register int row __asm__("$2") = textbox->cy * 12 + 4;
#else
		int row = textbox->cy * 12 + 4;
#endif
		keyY = top + row;
	}
	if ((int)i >= 252) {
		keyX = start + specialcharcol[i - 252] * 24;
		keyWidth = specialcharw[i - 252] * 24;
	} else {
		keyX = start + textbox->cx * 24;
		keyWidth = 24;
	}
	{
#ifdef VERSION_US_1_1
		register int dx __asm__("$3") = textbox->cx * 24 + 8;
#else
		int dx = textbox->cx * 24 + 8;
#endif
#ifdef VERSION_US_1_1
		register int dy __asm__("$7") = textbox->cy * 12 + 4;
#else
		int dy = textbox->cy * 12 + 4;
#endif
		x = left + dx;
		y = top + dy;
	}
	keyRight = keyX + keyWidth;
	keyBottom = keyY + 11;
	dlFillRectangle(keyX, keyY, keyRight - 1, keyBottom, 0x8000 | flashalpha);
	col = 0;
	x = left + 20;
	label = 0;
	y = top + 10 - EDIT_HEIGHT / 2;
	helpY = top - 14;
	str[1] = 0;
	for (i = 0; i < 55; i++) {
		if (textbox->chartab[i] >= 252) {
			int special = textbox->chartab[i] - 252;
			if (col == specialcharcol[special]) {
				pos[0] = specialcharw[special] * 12 - 12;
				pos[0] = x + pos[0];
				fontflags |= 1;
				switch (textbox->chartab[i]) {
				case 254: label = editDelete; break;
				case 253: label = editSpace; break;
				case 252: label = textbox->chartab == chartab1 ? editCapsOn : editCapsOff; break;
				case 255: label = editOK; break;
				}
				pos[0] -= textWidth(label) / 2;
				pos[1] = y + 3;
				textPrint(pos, pos + 1, label, 0x407f4080);
				fontflags &= ~1;
			}
		} else {
			str[0] = textbox->chartab[i];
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
	if (textbox->unk10 < 2) {
		int width;
		x = left + (textbox->w - textbox->unk14) / 2;
		{
#ifdef VERSION_US_1_1
			register int line __asm__("$3") = top - 26;
#else
			int line = top - 26;
#endif
			y = line + textbox->h;
		}
		dlFillRectangle(x, y, x + textbox->unk14, y + 10, 0x5080);
		width = textbox->buf ? textWidth((char *)textbox->buf) : 0;
		if (width) textOutline(x, y, (char *)textbox->buf, 0x40787880, 0x5080);
		if (active && (tickframenum & 16))
			textOutline(x + width, y, editCursor, 0x40787880, 0x5080);
	} else {
		int width = textbox->unk14;
		int height = textbox->unk10 * EDIT_HEIGHT;
		textSize(pos + 2, pos + 3, (char *)textbox->buf);
		x = left;
		y = top + textbox->h + 8;
		zoomboxDraw(x, y, x + width + 32, y + (height + EDIT_HEIGHT) + 8,
			0x2880, active ? 0x7f7f7f80 : 0x20202080);
		x += 16;
		y += 4;
		textOutline(x, y - 1, (char *)textbox->unk38, menuitem_fgcol, menuitem_bgcol);
		y += EDIT_HEIGHT;
		dlFillRectangle(x, y, x + width - 1, y + height - 1, 0x5080);
		textPrint(&x, &y, (char *)textbox->buf, 0x40787880);
		if (active && (framenum & 16))
			textOutline(x, y, editCursor, 0x40787880, 0x5080);
	}
	textOutline(start, helpY + textbox->h, textbox_help, menuitem_fgcol, menuitem_bgcol);
	textSelect(old);
	if (!active)
		dlFillRectangle(left, top, left + textbox->w - 1, top + textbox->h - 1, 0x2860);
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
		row = textbox->chartab + textbox->cy * 11;
		ch = row[textbox->cx];
		while (row[textbox->cx] == ch) {
			if (--textbox->cx < 0) textbox->cx = 10;
		}
	} else if (front->flags & 0x20) {
		row = textbox->chartab + textbox->cy * 11;
		ch = row[textbox->cx];
		while (row[textbox->cx] == ch) {
			if (++textbox->cx >= 11) textbox->cx = 0;
		}
	} else if (front->flags & 4) {
		if (--textbox->cy < 0) textbox->cy = 4;
	} else if (front->flags & 8) {
		if (++textbox->cy >= 5) textbox->cy = 0;
	} else if (joyNewBut(idx) & 0x80) {
		goto erase;
	} else if (joyNewBut(idx) & 0x40) {
		pos = textbox->cy * 11 + textbox->cx;
		if (pos < 44) {
			str[0] = textbox->chartab[pos];
append:
			str[1] = 0;
			if (textbox->len < textbox->maxlen) {
				ok = 1;
				line = textbox->buf;
				lines = 1;
				{
					register int k __asm__("$6");
					for (k = 0; textbox->buf[k]; k++) {
						if (textbox->buf[k] == '\n') {
							line = &textbox->buf[k] + 1;
							lines++;
						}
					}
				}
				textbox->buf[textbox->len++] = str[0];
				textbox->buf[textbox->len] = 0;
				font = textSelect(1);
				if (textWidth((char *)line) > textbox->unk14) {
					if (lines >= textbox->unk10) goto reject;
					{
						if (str[0] == ' ') {
							textbox->buf[textbox->len - 1] = '\n';
						} else {
							p = &textbox->buf[textbox->len - 1];
							while (p >= line && *p != ' ') p--;
							if (p < line && textbox->len < textbox->maxlen) {
								textbox->buf[textbox->len - 1] = '\n';
								textbox->buf[textbox->len++] = str[0];
								textbox->buf[textbox->len] = 0;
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
					textbox->buf[--textbox->len] = 0;
					soundStart(142, 0);
				}
				textSelect(font);
			} else {
				soundStart(142, 0);
			}
		} else {
			register unsigned char key __asm__("$4") = textbox->chartab[pos];
			if (key == 0xfe) {
erase:
				if (textbox->len > 0) {
					textbox->buf[--textbox->len] = 0;
					soundStart(142, 0);
				}
			} else if (key == 0xfd) {
				str[0] = ' ';
				goto append;
			} else if (key == 0xfc) {
				textbox->chartab = textbox->chartab == chartab1 ? chartab2 : chartab1;
				soundStart(141, 0);
			} else if (key == 0xff) {
				for (i = 0; textbox->buf[i]; i++) {}
				while (i > 0 && textbox->buf[i - 1] == ' ') {
					textbox->buf[i - 1] = 0;
					i--;
				}
				if (!i) textbox->gridy = 1;
				else textbox->gridx = 1;
				soundStart(143, 0);
			}
		}
	} else if (joyNewBut(idx) & 0x10) {
		textbox->gridy = 1;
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
 * @param unk20 Extra mode value.
 * @param x Left edge of the box.
 * @param y Top edge of the box.
 */
void stringeditStart(int idx, unsigned char *buf, int maxlen, int mode, int unk20, int x, int y) {
	stringeditSet(idx);
	textbox->maxlen = maxlen;
	textbox->buf = buf;
	textbox->x = x;
	textbox->y = y;
	textbox->gridx = 0;
	textbox->gridy = 0;
	textbox->len = 0;
	while (buf[textbox->len]) {
		textbox->len++;
	}
	textbox->unk10 = mode;
	textbox->unk14 = unk20;
	if (!x) {
		textbox->x = (window.xc - window.x0) - 140;
	}
	if (!y) {
		textbox->y = (window.yc - window.y0) - 46;
	}
	textbox->w = 280;
	textbox->h = 92;
	if (mode >= 3) {
		textbox->h = 79;
	}
	textbox->cx = 0;
	textbox->cy = 0;
	textbox->chartab = chartab1;
	textbox->unk38 = 0;
}

/**
 * Selects the text box that later calls act on.
 *
 * @param idx Text box index.
 */
void stringeditSet(int idx) {
	textbox = &tbinfo[idx];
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
