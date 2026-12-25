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
void playerTick(void);
void playerHitPosGfx(void);
void playerEnd(void);
float anglediff(float a, float b);

extern int autoaimskipframes;
extern int nexttestfrom;
extern int nexttestto;
extern int playanim;
extern const char playerDeathFormat[];
extern const char playerThirdPerson[];
extern const float startMinimum[];
extern float viewMin[];
/** Highest float, the start value of a search for the smallest value. */
extern const float viewMax[];
/** Record of the player being processed; other modules declare it with their own view of the record. */
extern int *currentplayer;

extern PlayerSignon *signonarray;
extern StartPad *levelpads;
extern PscConfig demoplayer_prefs;
#if !defined(VERSION_US_1_1)
extern const char **languages[];
#endif
extern AaPlayer *players;
extern AaChr *chrinfo;

extern int curgameparms[];
extern int teamdata[][2];
extern int charcolours[];
extern PrChrDef chrs[];
extern PlayerHud hudparms[];

#endif

#ifdef PLAYER_NAMES_VIEW_MIN
/**
 * Names the scalar storage of player.c as the array viewMin. Only player.c asks for this, after its last use,
 * so that every use addresses an array of unknown size.
 */
extern float viewMin[1] __attribute__((alias("viewMinStorage")));
#endif
