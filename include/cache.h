#ifndef CACHE_H
#define CACHE_H

void _sceSDC(unsigned int start, unsigned int end);
void SyncDCache(void *start, void *end);
void iSyncDCache(void *start, void *end);
void _sceIDC(unsigned int start, unsigned int end);
void InvalidDCache(void *start, void *end);
void iInvalidDCache(void *start, void *end);

#endif
