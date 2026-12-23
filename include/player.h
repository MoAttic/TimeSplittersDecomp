#ifndef PLAYER_H
#define PLAYER_H

#include "player_layout.h"

void playerprintpos(void);
void playerSetWindow(PlayerWin *w);
void playerSetStartPos(void *player);
void playerPreload(void);
void playerSetControls(PscPlayer *p);
void playerRestart(void);
void playerReset(void);
void playerDie(PlayerDie *p, PlayerDieProp *killer, int param1, int param2, int param3, int param4, int param5);
void playerMessage(PlayerWin *player, const unsigned char *message);
void playerAutoAimTick(void);

extern int autoaimskipframes;
extern int nexttestfrom;
extern int nexttestto;
extern int playanim;
extern const char playerDeathFormat[];
extern const char playerThirdPerson[];
extern void *restartCases[];
extern const float startMinimum[];
extern float viewMin[];

#endif
