#ifndef TEXTBOX_H
#define TEXTBOX_H

#include "textbox_layout.h"



/**
 * State of one on-screen keyboard: placement, key cursor, the buffer being edited and the result.
 * @behavior Four instances in tbinfo, one per player, selected by stringeditSet. stringeditStart initialises one,
 * stringeditTick edits it and stringeditDraw shows it. The caller owns buf.
 * @invariant buf MUST have room for maxlen characters and a terminator.
 */
typedef struct {
	/** Left edge relative to the window. */
	int x;
	/** Top edge relative to the window. */
	int y;
	/** Box width in pixels (280). */
	int w;
	/** Box height in pixels. */
	int h;
	/** Maximum text lines; below 2 is single-line, 3 or more also shortens the box. */
	int rows;
	/** Maximum width of a text line in pixels. */
	int pixelWidth;
	/** Current text length. */
	int len;
	/** Key layout in use (upper or lower case), 5 rows of 11 codes; codes 252 to 255 are case, space, delete and done. */
	unsigned char *chartab;
	/** Set to 1 when the user accepts non-empty text. */
	int gridx;
	/** Set to 1 when the user cancels or accepts empty text. */
	int gridy;
	/** Key cursor column, 0 to 10. */
	int cx;
	/** Key cursor row, 0 to 4. */
	int cy;
	/** Text being edited. */
	unsigned char *buf;
	/** Maximum text length. */
	int maxlen;
	/** Address of the heading string drawn above multi-line text; stringeditStart sets 0 and the caller fills it in. */
	int title;
} StringEdit;
void stringeditDraw(int idx, void *page, int active);
void stringeditTick(int idx);
void stringeditStart(int idx, unsigned char *buf, int maxlen, int mode, int, int x, int y);
void stringeditSet(int idx);

extern unsigned char chartab1[56];
extern unsigned char chartab2[56];
extern char editCursor[4];
extern int specialcharcol[4];
extern int specialcharw[4];
extern char textbox_help[];

#if !(defined(VERSION_US_1_1))
extern char **languages[];
#endif

extern StringEdit tbinfo[4];

extern textboxWindow2 window;
extern StringEdit *textbox;
extern unsigned char flashalpha;
extern unsigned int menuitem_fgcol;
extern unsigned int menuitem_bgcol;
#ifdef VERSION_US_1_1
extern char editDelete[];
extern char editSpace[];
extern char editCapsOn[];
extern char editCapsOff[] __asm__("textbox_help-16");
extern char editOK[];
#endif

#endif
