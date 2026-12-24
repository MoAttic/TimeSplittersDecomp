#include "../../../../../include/signal.h"
#include "../../../../../include/libc_reent.h"
typedef void (*handler)(int);

/* The signal functions keep their handler table in the Newlib 1.8.2 reentrancy
 * structure, as _sig_func, and report a bad signal number through _errno.
 * The whole structure is defined by newlib_reent.h, field by field
 * as the Newlib 1.8.2 of the PS2 EE lays it out. */
#include "../../../../../include/newlib_reent.h"

#include "../../../../../include/mallocr.h"

int _init_signal_r(struct _reent *r)
{
	int i;

	if (!r->_sig_func) {
		r->_sig_func = _malloc_r(r, 32 * sizeof(handler));
		if (!r->_sig_func)
			return -1;
		for (i = 31; i >= 0; i--)
			r->_sig_func[i] = 0;
	}
	return 0;
}

handler _signal_r(struct _reent *r, int number, handler action)
{
	handler old;

	if ((unsigned int)number >= 32) {
		r->_errno = 22;
		return (handler)-1;
	}
	if (!r->_sig_func && _init_signal_r(r))
		return (handler)-1;
	old = r->_sig_func[number];
	r->_sig_func[number] = action;
	return old;
}

int _raise_r(struct _reent *r, int number)
{
	handler action;
	int result = 0;

	if ((unsigned int)number >= 32) {
		r->_errno = 22;
		return -1;
	}
	if (!r->_sig_func && _init_signal_r(r))
		return -1;
	switch ((int)r->_sig_func[number]) {
	case 0:
		return _kill_r(r, _getpid_r(r), number);
	case 1:
		break;
	case -1:
		r->_errno = 22;
		result = 1;
		break;
	default:
		action = r->_sig_func[number];
		r->_sig_func[number] = 0;
		action(number);
	}
	return result;
}

int __sigtramp_r(struct _reent *r, int number)
{
	handler action;

	if ((unsigned int)number >= 32)
		return -1;
	if (!r->_sig_func && _init_signal_r(r))
		return -1;
	switch ((int)r->_sig_func[number]) {
	case 0:
		return 1;
	case -1:
		return 2;
	case 1:
		return 3;
	default:
		action = r->_sig_func[number];
		r->_sig_func[number] = 0;
		action(number);
		return 0;
	}
}

int raise(int number)
{
	return _raise_r(((struct _reent *)_impure_ptr), number);
}

handler signal(int number, handler action)
{
	return _signal_r(((struct _reent *)_impure_ptr), number, action);
}

int _init_signal(void)
{
	return _init_signal_r(((struct _reent *)_impure_ptr));
}

int __sigtramp(int number)
{
	return __sigtramp_r(((struct _reent *)_impure_ptr), number);
}
