#ifndef SCEECD_H
#define SCEECD_H

void cdRead(long long sectors, long long lsn, void *buf);
void getRootDirDetails(int *lba, int *sectors);
int sceeCdSearchFile(int result[2], const char *path);
int isFileInDir(int *lba, int *sectors, const char *name);
int makeInt(int sector, int offset);

extern long long readDirectoryInt(int sector, int offset) __asm__("makeInt");
#endif
