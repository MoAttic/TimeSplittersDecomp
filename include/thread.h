#ifndef THREAD_H
#define THREAD_H

/**
 * Kernel thread status block, seen only for the thread priority.
 * @behavior iWakeupThread puts one on its stack, has iReferThreadStatus fill it and reads priority.
 */
struct thread_status {
	/** Status words before the priority; not read. */
	int reserved[6];
	/** Priority of the queried thread, passed to RotateThreadReadyQueue. */
	int priority;
	/** Remaining status words; reserve room for the kernel to write. */
	int rest[5];
};

extern int _iWakeupThread(int thread);
extern int iReferThreadStatus(int thread, struct thread_status *status);
extern int iSuspendThread(int thread);
extern int iResumeThread(int thread);
extern int RotateThreadReadyQueue(int priority);

int iWakeupThread(int thread);

#endif
