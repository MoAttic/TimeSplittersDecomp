#ifndef FILE_H
#define FILE_H
#include "eecdvd.h"

void fileLoadCD(int sector, void *dst, int size);
void packfileLoad(const char *name, int level, int flags);
void *fileGetMem(const char *name);
void pause(void);
int fileGetSector(const char *name);
int fileSize(const char *name);
void *fileLoad(const char *name, int flags, int *psize);
int fileLoadTo(const char *name, void *dst, int size);
void fileSave(const char *name, void *src, int size);
void fileCopy(const char *src, const char *dst);
void packfileMake(void);
void packfileRestart(void);
void packfileReset(void);
void packfileEnd(void);

extern const char packHostPrefix[];


#endif
