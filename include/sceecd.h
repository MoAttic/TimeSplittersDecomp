#ifndef SCEECD_H
#define SCEECD_H

void cd_read(long long sectors, long long lsn, void *buf);
void GetRootDirDetails(int *lba, int *sectors);
int SCEECdSearchFile(int result[2], const char *path);
int IsFileInDir(int *lba, int *sectors, const char *name);
int makeInt(int sector, int offset);

#endif
