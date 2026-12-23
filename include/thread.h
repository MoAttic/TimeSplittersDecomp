#ifndef THREAD_H
#define THREAD_H

struct thread_status {
	int reserved[6];
	int priority;
	int rest[5];
};

extern int _iWakeupThread(int thread);
extern int iReferThreadStatus(int thread, struct thread_status *status);
extern int iSuspendThread(int thread);
extern int iResumeThread(int thread);
extern int RotateThreadReadyQueue(int priority);

int iWakeupThread(int thread);

#endif
