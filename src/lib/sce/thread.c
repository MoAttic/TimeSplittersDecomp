#include "../../../include/thread.h"











/**
 * Asks the kernel for the running thread from interrupt context.
 *
 * @behavior MUST issue system call -47.
 * @return the thread id
 */
static inline int currentThread(void)
{
	/* Hand-written assembly: system call -47 takes its number in $3 and answers in $2. */
	register int id __asm__("$2");

	__asm__ volatile("li $3,-47\n\tsyscall\n\tdaddu %0,$2,$0" : "=r"(id) : : "$3", "memory");
	return id;
}

/**
 * Wakes a thread from interrupt context, including the interrupted one.
 *
 * @behavior MUST, when the target is the current thread, suspend, wake and resume it, then
 *   rotate its ready queue until it runs.
 * @param thread thread id to wake
 * @return the _iWakeupThread result for another thread, else the thread id
 */
int iWakeupThread(int thread)
{
	/* Hand-written assembly: the inlined system call -47 takes its number in $3 and answers in $2. */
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
