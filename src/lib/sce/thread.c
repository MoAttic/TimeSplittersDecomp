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
