#ifndef GAME_H
#define GAME_H

#include "game_layout.h"

char *gameGetTeamName(int team);
char *gameFormatBagTagTime(int ticks);
char *gameFormatTime(int ticks);
int gameModeDisplayRank(void);
int UnlockCombo(void);
int UnlockCombo2(void);
int gameStatusUpdated(void);
void gameEndLevelSound(void);
void gameLevelRestart(void);
void gameLevelQuit(void);
void gameLevelCompleted(void);
void gmStoryTick(void);
void gmDeathmatchTick(void);
void gmBagTagTick(void);
void gmCtfTick(void);
void knockoutSetup(void);
void gmKnockOutTick(void);
void gmEscortSetup(void);
int gmEscorteeReachedDest(void);
void gmEscortTick(void);
LastStandInfo *getLastStandInfo(int id);
int gmLastStandAllBasesDestroyed(void);
void gmLastStandTick(void);
int gameGetRankTeam(int id);
int gameGetRankChr(int id);
void gameLevelTick(void);
void gameDeferedReset(GameGameParms *parms);
void gameRestart(void);
void gameReset(void);
void gameResetAfter(void);
void gameTick(void);
void gameEnd(void);

#endif
