#ifndef GAME_GLOBALS_H
#define GAME_GLOBALS_H

#include "game.h"

/* The program globals game.c reads, with the types it reads them through. */
extern int allowedcheats;
extern ChrInfo *chrinfo;
extern GameGameParms curgameparms;
extern EscortObject *escort[];
extern char **languages[];
extern BagPad *levelpads;
extern struct PlayerRecord *players;
extern int selectedcheats;
extern int unlockedcheats;

#endif
