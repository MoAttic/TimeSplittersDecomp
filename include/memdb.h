#ifndef MEMDB_H
#define MEMDB_H

void memdbRestart(int which);
void memdbReset(int which);
void memdbTick(void);
char *memdbAlloc(int n);
void memdbPrintFree(void);

#endif
