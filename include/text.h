#ifndef TEXT_H
#define TEXT_H

#include "text_layout.h"



/**
 * Accent glyph drawn over an accented letter.
 * @behavior The capsinfo table is static data indexed by the asciicaps value of a character minus one; the text
 * routines only read it.
 */
typedef struct {
	/** Left texel of the accent in the caps texture. */
	unsigned char x;
	/** Accent width in texels. */
	unsigned char w;
	/** Accent height in texels. */
	unsigned char h;
	/** Character whose glyph gives the advance when the accented code is a bare space. */
	unsigned char ch;
} CapsInfo;
void textPreload(void);
void textRestart(void);
void textReset(void);
void textEnd(void);
int textSelect(int idx);
int getXOffset(const char *s);
void textOutline(int x, int y, const char *s, unsigned int fg, unsigned int outline);
void textPrint(int *px, int *py, const char *str, int col);
int textWidth(const char *s);
int textHeight(const char *s);
void textSize(int *w, int *h, const char *str);

extern unsigned char ascii8to7[];
extern unsigned char asciicaps[];
extern char defaultfontextra[];
extern char defaultgrid[];
extern char h07font[];
extern int h07fontentries;
extern char h09font[];
extern int h09fontentries;
extern char itckabelfont[];
extern int itckabelfontentries;
extern char itckabelfontextra[];
extern char itckabelgrid[];
extern char newsfont[];
extern int newsfontentries;
extern char newsfontextra[];
extern char newsgrid[];
extern char *s_font07;
extern char *s_font09;
extern char *s_itckabelfont;
extern char *s_newsfont;
extern char *s_squarefont;
extern char squarefont[];
extern int squarefontentries;
extern char squarefontextra[];
extern char squaregrid[];

extern unsigned char done;
extern unsigned char fontflags;

extern CapsInfo capsinfo[];

#endif
