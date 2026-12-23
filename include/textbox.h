#ifndef TEXTBOX_H
#define TEXTBOX_H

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
#endif
