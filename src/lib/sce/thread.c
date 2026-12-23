#include "../../../include/thread.h"











static inline int currentThread(void)
{
	register int id __asm__("$2");

	__asm__ volatile("li $3,-47\n\tsyscall\n\tdaddu %0,$2,$0" : "=r"(id) : : "$3", "memory");
	return id;
}

int iWakeupThread(int thread)
{
	struct thread_status status;
	int priority;

	if (currentThread() != thread)
		return _iWakeupThread(thread);
	iReferThreadStatus(thread, &status);
	priority = status.priority;
	iSuspendThread(thread);
	_iWakeupThread(thread);
	iResumeThread(thread);
	if (currentThread() != thread) {
		do {
			RotateThreadReadyQueue(priority);
		} while (currentThread() != thread);
	}
	return thread;
}
