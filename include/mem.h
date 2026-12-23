#ifndef MEM_H
#define MEM_H

void memMark(unsigned char *from, unsigned char *to);
int memCheck(unsigned char *from);
void memMake(unsigned char *buf, int size);
void memRestart(void);
void memReset(void);
void memEnd(void);
void *memAlloc(int size, int type);
void *memAllocAlign64(int size, int type);
void memFree(void *ptr);
void memLocalFree(void);
int memGetFreeLevel(void);
int memGetFreeEter(void);
void memPrintFree(void);

#endif
