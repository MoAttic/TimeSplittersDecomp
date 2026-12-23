#ifndef FILE_H
#define FILE_H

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

extern void *fileMalloc(unsigned int size) __asm__("malloc");
extern int fileFileInflate(void *src, int dst_off, void *dst) __asm__("fileInflate");
extern int fileSceCdRead(unsigned int lsn, unsigned int sectors, void *buf, void *mode) __asm__("sceCdRead");
extern int fileSceCdSync(int mode) __asm__("sceCdSync");
extern int fileSceCdGetError(void) __asm__("sceCdGetError");
extern void fileBcopy(const void *src, void *dst, int n) __asm__("bcopy");
extern int fileSceeCdSearchFile(void *fp, const char *name) __asm__("sceeCdSearchFile");

#endif
