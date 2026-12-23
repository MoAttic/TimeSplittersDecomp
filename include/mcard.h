#ifndef MCARD_H
#define MCARD_H

void makeIconSys(int type);
int mcardIconClusters(int type);
void mcardMake(void);
void mcardReset(void);
void mcardEnd(void);
void mcardTick(void);
void mcunformat(void);
void mcardCheckCards(void *cards, void *frees, void *states);
void mcardSelectCard(int p, int s);
void mcardFormat(void);
void mcardGetEntSpace(char *path, int *ret);
void mcardMkdir(int type, int overwrite, int copyprot);
void mcardCheckDir(int type);
void mcardFileExists(const char *name);
void mcardFileRead(const char *name, void *buf, int len, int seek);
void mcardFileWrite(const char *name, void *buf, int len, int overwrite, int seek);
void mcardFileDelete(const char *name);
int mcardGetResult(void);
int memcardFileSize(int size);
void *memcardFileAlloc(int size);
void memcardFileMakeCRC(char *buf, int version, int size);
int memcardFileCheck(char *buf, int version, int size);

#endif
