#ifndef SIGNON_H
#define SIGNON_H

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

#endif
