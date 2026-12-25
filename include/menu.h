#ifndef MENU_H
#define MENU_H

#include "menu_layout.h"
#include "player_layout.h"

/**
 * The current player's record as the menu code reads it: the controller number and the aiming crosshair.
 * @behavior Reached through currentplayer by the menu code; read only there. index picks the controller, a non-zero
 * aiming makes menuGfx draw the crosshair, and lookDelta[2] and lookDelta[3] place it from the window centre.
 */
typedef PlayerRecord MenuPlayer;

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
