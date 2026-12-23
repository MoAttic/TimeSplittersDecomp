#ifndef TTY_H
#define TTY_H

struct queue;

struct queue *QueueInit(int size);
void QueuePeekWriteDone(struct queue *queue);
void QueuePeekReadDone(struct queue *queue);
void sceTtyHandler(int event, int param, void *arg);
int sceTtyWrite(const char *data, int len);
int sceTtyRead(void *buf, int size);
int sceTtyInit(void);
extern const char ttyMessages[];

extern int ttySceDeci2ReqSend(int handle, int dest) __asm__("sceDeci2ReqSend");
extern void ttySceDeci2Poll(int handle) __asm__("sceDeci2Poll");
extern int ttySceDeci2ExSend(int handle, void *buf, unsigned short size) __asm__("sceDeci2ExSend");
extern int ttySceDeci2ExRecv(int handle, void *buf, unsigned short size) __asm__("sceDeci2ExRecv");
extern void ttyFlushCache(int mode) __asm__("FlushCache");
extern int ttySceDeci2Open(int protocol, void *info, void (*handler)(int, int, void *)) __asm__("sceDeci2Open");

#endif
