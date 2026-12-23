#ifndef GAME_H
#define GAME_H

#include "types.h"

#include "game_layout.h"

typedef struct {
#ifdef VERSION_US_1_1
    char *name;
#else
    short textid;
    short pad;
#endif
    int colour;
} TeamName;

typedef struct {
    int pad;
    BagProp *prop;
} BagSpawn;

char *gameGetTeamName(int team);
char *gameFormatBagTagTime(int ticks);
char *gameFormatTime(int ticks);
int gameModeDisplayRank(void);
int unlockCombo(void);
int unlockCombo2(void);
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

extern char bagTagEmptyTime[];
extern char bagTagPickupFormat[];
extern const char bagTagPickupMessage[];
extern char bagTagTimeFormat[];
extern char firstKillFormat[];
extern char gameLevelTickFormat[];
extern char gameOneMinuteLeft[];
extern char gameTenSecondsLeft[];
extern char gameTimeHoursFormat[];
extern char gameTimeMinutesFormat[];
extern char gameTimeSecondsFormat[];
extern char gameTimeZero[];
extern int gameframe;
extern int gameranksizechr;
extern int gameranksizeteam;
extern int gamestate;
extern char gmLastStandCountdown[];
extern char gmLastStandFormat[];
extern char gmLastStandTooLate[];
extern char teamNameFirst[];
extern char teamNameFormat[];
extern char teamNameSecond[];
extern const char threeKillsLeft[];
extern const char twoKillsLeft[];

extern RankEntry *gameranksteam[108];
extern RankEntry *gamerankschr[108];
extern LastStandInfo lsdesc[5];
extern StatusPlayer *statusPlayers __asm__("players");
extern LsPlayer *lsPlayers __asm__("players");

extern ChrInfo *gameChrinfo __asm__("chrinfo");
extern EscortObject *gameEscort[] __asm__("escort");
extern GameGameParms gameCurgameparms __asm__("curgameparms");
extern TeamName gameTeamNames[] __asm__("teamNames");
#ifndef VERSION_US_1_1
extern char **gameLanguages[] __asm__("languages");
#endif
extern int gameAllowedcheats __asm__("allowedcheats");
extern int gameSelectedcheats __asm__("selectedcheats");
extern int gameUnlockedcheats __asm__("unlockedcheats");
extern BagTagPlayer *gamePlayers __asm__("players");
extern BagSpawn bagspawn[];
extern BagPad *gameLevelpads __asm__("levelpads");
extern GameTickFront *gameFront __asm__("front");

#endif
