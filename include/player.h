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

extern PlayerSignon *signonarray;
extern StartPad *levelpads;
extern RestartPlayer *restartPlayers __asm__("players");
extern RestartPlayer *restartCurrent __asm__("currentplayer");
extern PscConfig demoplayer_prefs;
extern RestartDef restartDefs[] __asm__("chrs");
extern RestartParms restartParms __asm__("curgameparms");
extern PrPlayer *prPlayer __asm__("currentplayer");
extern PrHud prHud[] __asm__("hudparms");
#if !defined(VERSION_US_1_1)
extern const char **languages[];
#endif
extern AaPlayer *players;
extern AaChr *chrinfo;
extern AaCur *aaCur __asm__("currentplayer");
extern ViewChr *viewChrs __asm__("chrinfo");
extern ViewPlayer *viewPlayer __asm__("currentplayer");

extern int curgameparms[];
extern PlayerPos *playerPlayers __asm__("players");
extern int teamdata[][2];
extern int charcolours[];
extern PrChrDef chrs[];
extern PlayerHud hudparms[];
extern TestPlayer *playerCurrentplayer __asm__("currentplayer");
extern DbgPlayer *dbgplayers __asm__("players");

#endif
