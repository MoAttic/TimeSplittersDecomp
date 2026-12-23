#ifndef LIBDMA_H
#define LIBDMA_H


#include "libdma_layout.h"
struct channel;
struct environment;

void memclr(unsigned char *p, int count);
struct channel *sceDmaGetChan(int index);
int sceDmaReset(int enable);
int sceDmaDebug(int mode);
int sceDmaPutEnv(struct environment *env);
struct environment *sceDmaGetEnv(struct environment *env);
void *sceDmaPutStallAddr(void *address);
void sceDmaSend(struct channel *chan, void *address);
void sceDmaSendN(struct channel *chan, void *address, int count);
void sceDmaSendI(struct channel *chan, void *address, int count);
void sceDmaRecv(struct channel *chan);
void sceDmaRecvN(struct channel *chan, void *address, int count);
void sceDmaRecvI(struct channel *chan, void *address, int count);
void sceDmaSendM(void);
int sceDmaSync(struct channel *chan, int mode, int retry);
int sceDmaWatch(struct channel *chan, void *end, int mode, int retry);
int sceDmaSyncN(void);
void sceDmaLastSyncTime(void);
int sceDmaPause(struct channel *chan);
int sceDmaRestart(struct channel *chan);
int sceDmaCallback(void);

extern int isclr[10];

extern struct channel *dch[10];
extern unsigned char ststbl[10], stdtbl[10], mfdtbl[10];

struct environment;
extern int sceDmaDebugMode __attribute__((section(".data")));
extern struct environment sceDmaCurrentEnv;

#endif
