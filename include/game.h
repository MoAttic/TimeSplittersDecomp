#ifndef GAME_H
#define GAME_H

#include "types.h"

#include "game_layout.h"

/**
 * Name and colour of one team.
 * @behavior Entries of the static teamdata table, indexed by team number minus 1; read only. gameGetTeamName and the
 * last kill warning read the name, and the map maker summary reads the colour.
 */
typedef struct {
#ifdef VERSION_US_1_1
    /** Team name text. */
    char *name;
#else
    /** Language string id of the name. */
    short textid;
    /** Alignment after textid. */
    short pad;
#endif
    /** Packed team colour. */
    int colour;
} TeamName;

/**
 * One bag prop placed in the level and the pad recorded for it.
 * @behavior The six-entry bagspawn array is cleared and appended to by enemy.c; the knockout tick, AI and radar read
 * the props. The props are not owned here.
 * @hazard enemyAddToBagList stops its count at 6 but still writes entry 6, past the end, on any further call.
 */
typedef struct {
    /** Pad index given when the bag was added. */
    int pad;
    /** The bag prop; flags bit 0 set while it is in play. */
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
extern int gameframe;
extern int gameranksizechr;
extern int gameranksizeteam;
extern int gamestate;
extern char gmLastStandCountdown[];
extern char gmLastStandFormat[];
extern char gmLastStandTooLate[];
extern TeamName teamdata[5];
extern char teamNameFirst[];
extern char teamNameFormat[];
extern char teamNameSecond[];
extern const char threeKillsLeft[];
extern const char twoKillsLeft[];

extern RankEntry *gameranksteam[108];
extern RankEntry *gamerankschr[108];
extern LastStandInfo lsdesc[5];

#ifndef VERSION_US_1_1
#endif
extern BagSpawn bagspawn[];
extern GameTickFront *front;

#endif
