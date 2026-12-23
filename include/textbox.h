#ifndef TEXTBOX_H
#define TEXTBOX_H

#include "textbox_layout.h"



typedef struct {
	int x;
	int y;
	int w;
	int h;
	int rows;
	int pixelWidth;
	int len;
	unsigned char *chartab;
	int gridx;
	int gridy;
	int cx;
	int cy;
	unsigned char *buf;
	int maxlen;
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

extern unsigned char chartab1[56];
extern unsigned char chartab2[56];
#if !(defined(VERSION_US_1_1))
extern char **languages[];
#endif

extern StringEdit tbinfo[4];

extern textboxWindow2 textboxWindow __asm__("window");
extern StringEdit *textboxTextbox __asm__("textbox");
extern unsigned char textboxFlashalpha __asm__("flashalpha");
extern unsigned int textboxMenuitem_fgcol __asm__("menuitem_fgcol");
extern unsigned int textboxMenuitem_bgcol __asm__("menuitem_bgcol");
#ifdef VERSION_US_1_1
extern char editDelete[] __asm__("textbox-28");
extern char editSpace[] __asm__("textbox-20");
extern char editCapsOn[] __asm__("textbox-12");
extern char editCapsOff[] __asm__("textbox_help-16");
extern char editOK[] __asm__("textbox-4");
#endif

#endif
