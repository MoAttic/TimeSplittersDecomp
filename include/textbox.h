#ifndef TEXTBOX_H
#define TEXTBOX_H

void stringeditDraw(int idx, void *page, int active);
void stringeditTick(int idx);
void stringeditStart(int idx, unsigned char *buf, int maxlen, int mode, int, int x, int y);
void stringeditSet(int idx);

#endif
