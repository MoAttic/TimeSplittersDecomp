#ifndef TTY_H
#define TTY_H
#include "deci2.h"
#include "game_libc.h"

struct queue;

struct queue *QueueInit(int size);
void QueuePeekWriteDone(struct queue *queue);
void QueuePeekReadDone(struct queue *queue);
void sceTtyHandler(int event, int param, void *arg);
int sceTtyWrite(const char *data, int len);
int sceTtyRead(void *buf, int size);
int sceTtyInit(void);
extern const char ttyMessages[];

#endif
