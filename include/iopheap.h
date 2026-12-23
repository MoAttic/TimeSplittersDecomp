#ifndef IOPHEAP_H
#define IOPHEAP_H

int sceSifInitIopHeap(void);
void *sceSifAllocIopHeap(int size);
int sceSifFreeIopHeap(void *ptr);
int sceSifLoadIopHeap(const char *path, void *address);

#endif
