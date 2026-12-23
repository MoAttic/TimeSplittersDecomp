#ifndef SIGNON_H
#define SIGNON_H

#include "signon_layout.h"

typedef struct {
	int slot;
	int fileid;
} SignonInfo;

void playerprefsNew(PlayerPrefs *prefs);
int signonFileGetFree(Signon *s);
int signonFileGetName(Signon *s, const char *name);
int signonFileCount(Signon *s);
void signonFileDelete(Signon *s, int idx);
void statsCombine(int numplayers);
int statsGet(void);
int *statsGetPlayer(int idx);
void statsDebug(void);
void statsNew(int *stats);
int *settingsGet(void);
void settingsNew(int *s);
int signonGetFree(void);
int signonMakeFileId(void);
int signonNew(const char *name);
int signonGetName(const char *name);
void signonCheckSlot(int *file, int slot);
void signonAddFile(int *header, int source);
int signonFileSize(void);
void signonDelete(int idx);
int signonCount(void);
int signonMemCount(void);
void signonSet(int idx, int val);
void signonMake(void);
void debugsignon(void);

extern int curgamestatus;
extern int multiplayer_gamestatus[702];
extern int playersignon[4];
extern int signonGet(int idx);

extern SignonGameParms curgameparms;
extern int tickframenum;
extern Signon *signonarray;

extern SignonInfo signoninfo[144];

extern signonGVDisp signonDisp_yesno[] __asm__("disp_yesno");
extern StatsData statsTotal __asm__("multiplayer_gamestatus");
extern void signonStatsLifeReset(void *life) __asm__("statsLifeReset");

#endif
