#ifndef SIGNON_H
#define SIGNON_H

#include "signon_layout.h"

/**
 * Where one player profile of the main list is stored: its memory card slot and save file id.
 * @behavior The static table signoninfo parallels signonarray by index; signonDelete shifts both together. signonNew
 * marks a new profile as unsaved, and the sign on screens update the entry when a file is loaded or saved.
 * @note signonDelete does not clear the last signoninfo entry after shifting.
 */
typedef struct {
	/** Memory card slot holding the profile; -1 for a new profile not yet saved, 8 for one kept in memory only. */
	int slot;
	/** Id of the save file the profile belongs to, copied from the file header; 0 for a new profile. */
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

extern int multiplayer_gamestatus[702];
extern int signonGet(int idx);

extern SignonGameParms curgameparms;
extern int tickframenum;
extern Signon *signonarray;

extern SignonInfo signoninfo[144];


#endif
