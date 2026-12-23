#include "../../../../../include/signal.h"
typedef void (*handler)(int);

struct _reent {
	int error;
	char reserved[464];
	handler *handlers;
};

extern struct _reent *_impure_ptr __attribute__((section(".data")));
extern void *_malloc_r(struct _reent *r, unsigned int size);

int _init_signal_r(struct _reent *r)
{
	int i;

	if (!r->handlers) {
		r->handlers = _malloc_r(r, 32 * sizeof(handler));
		if (!r->handlers)
			return -1;
		for (i = 31; i >= 0; i--)
			r->handlers[i] = 0;
	}
	return 0;
}

handler _signal_r(struct _reent *r, int number, handler action)
{
	handler old;

	if ((unsigned int)number >= 32) {
		r->error = 22;
		return (handler)-1;
	}
	if (!r->handlers && _init_signal_r(r))
		return (handler)-1;
	old = r->handlers[number];
	r->handlers[number] = action;
	return old;
}

extern int _getpid_r(struct _reent *r);
extern int _kill_r(struct _reent *r, int pid, int number);

int _raise_r(struct _reent *r, int number)
{
	handler action;
	int result = 0;

	if ((unsigned int)number >= 32) {
		r->error = 22;
		return -1;
	}
	if (!r->handlers && _init_signal_r(r))
		return -1;
	switch ((int)r->handlers[number]) {
	case 0:
		return _kill_r(r, _getpid_r(r), number);
	case 1:
		break;
	case -1:
		r->error = 22;
		result = 1;
		break;
	default:
		action = r->handlers[number];
		r->handlers[number] = 0;
		action(number);
	}
	return result;
}

int __sigtramp_r(struct _reent *r, int number)
{
	handler action;

	if ((unsigned int)number >= 32)
		return -1;
	if (!r->handlers && _init_signal_r(r))
		return -1;
	switch ((int)r->handlers[number]) {
	case 0:
		return 1;
	case -1:
		return 2;
	case 1:
		return 3;
	default:
		action = r->handlers[number];
		r->handlers[number] = 0;
		action(number);
		return 0;
	}
}

int raise(int number)
{
	return _raise_r(_impure_ptr, number);
}

handler signal(int number, handler action)
{
	return _signal_r(_impure_ptr, number, action);
}

int _init_signal(void)
{
	return _init_signal_r(_impure_ptr);
}

int __sigtramp(int number)
{
	return __sigtramp_r(_impure_ptr, number);
}

__asm__(".text\n.align 3");
