#ifndef MENU_H
#define MENU_H

#include "menu_layout.h"

void toggledebug(void);
void focusnext(void);
void focusprev(void);
int istext(unsigned int ptr);
void *gettextfromfunction(void *(*fn)(MenuMenuItem *), MenuMenuItem *it);
void menuitemCalcSize(MenuMenuItem *it, int *sz);
int menuitemCalcPos(int align, int x, int sz, int r1, int r2);
void menuitemInit(MenuMenuItem *it);
void menuStart(Menu *m);
void menuEnd(void);
void menuTick(void);
void menuitemGfx(MenuMenuItem *it);
void menuGfx(void);
void menuDefMsgWaitFunc(void);
void menuStartMessage(char *msg, void (*tick)(void));
void menuEndMessage(void);
void menuTextBoxGfx(void);

extern int debugmode;
extern void (*in_message_ticker)(void);

extern char **languages[];
extern MenuWindow window;
extern MenuPlayer *currentplayer;
#endif
