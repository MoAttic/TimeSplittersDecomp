#ifndef TEXT_H
#define TEXT_H

void textPreload(void);
void textRestart(void);
void textReset(void);
void textEnd(void);
int textSelect(int idx);
int GetXOffset(const char *s);
void textOutline(int x, int y, const char *s, unsigned int fg, unsigned int outline);
void textPrint(int *px, int *py, const char *str, int col);
int textWidth(const char *s);
int textHeight(const char *s);
void textSize(int *w, int *h, const char *str);

#endif
