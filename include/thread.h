#ifndef THREAD_H
#define THREAD_H

/**
 * Kernel thread status block, seen only for the thread priority.
 * @behavior iWakeupThread puts one on its stack, has iReferThreadStatus fill it and reads priority.
 */
struct thread_status {
	/** Thread state. */
	int status;
	/** Entry function. */
	void *entry;
	/** Stack base. */
	void *stack;
	/** Stack size in bytes. */
	int stackSize;
	/** Global pointer of the thread. */
	void *gpReg;
	/** Priority at creation. */
	int initPriority;
	/** Priority of the queried thread, passed to RotateThreadReadyQueue. */
	int priority;
	/** Thread attributes. */
	unsigned int attr;
	/** Thread option word. */
	unsigned int option;
	/** Kind of wait. */
	int waitType;
	/** Object waited on. */
	int waitId;
	/** Pending wakeup requests. */
	int wakeupCount;
};

extern int _iWakeupThread(int thread);
extern int iReferThreadStatus(int thread, struct thread_status *status);
extern int iSuspendThread(int thread);
extern int iResumeThread(int thread);
extern int RotateThreadReadyQueue(int priority);

int iWakeupThread(int thread);

#endif
