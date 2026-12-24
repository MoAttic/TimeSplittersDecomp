#include "../../../include/deci2.h"

static int userarea[22];

/**
 * Opens a DECI2 debug protocol socket.
 *
 * @behavior MUST pass the protocol, option, handler and the uncached address of the shared work
 *   area to Deci2Call function 1.
 * @param protocol DECI2 protocol number
 * @param opt value handed to the handler as its last argument
 * @param handler function the kernel calls on socket events
 * @return the kernel Deci2Call result, a socket number or a negative error
 */
int sceDeci2Open(unsigned short protocol, void *opt, void (*handler)(int, int, void *))
{
	int args[4];

	args[0] = protocol;
	args[1] = (int)opt;
	args[2] = (int)handler;
	args[3] = (int)userarea | 0x20000000;
	return Deci2Call(1, args);
}

/**
 * Closes a DECI2 socket.
 *
 * @behavior MUST issue Deci2Call function 2.
 * @param socket socket number returned by sceDeci2Open
 * @return the kernel Deci2Call result
 */
int sceDeci2Close(int socket)
{
	int args[1];

	args[0] = socket;
	return Deci2Call(2, args);
}

/**
 * Requests a send on a DECI2 socket.
 *
 * @behavior MUST issue Deci2Call function 3.
 * @param socket socket number returned by sceDeci2Open
 * @param dest destination node character
 * @return the kernel Deci2Call result
 */
int sceDeci2ReqSend(int socket, signed char dest)
{
	int args[2];

	args[0] = socket;
	args[1] = dest;
	return Deci2Call(3, args);
}

/**
 * Polls a DECI2 socket for pending work.
 *
 * @behavior MUST issue Deci2Call function 4.
 * @param socket socket number returned by sceDeci2Open
 * @return the kernel Deci2Call result
 */
int sceDeci2Poll(int socket)
{
	int args[1];

	args[0] = socket;
	return Deci2Call(4, args);
}

/**
 * Receives socket data from inside a DECI2 handler.
 *
 * @behavior MUST issue Deci2Call function -5.
 * @param socket socket number returned by sceDeci2Open
 * @param buf destination buffer of at least len bytes
 * @param len byte count to receive
 * @return the kernel Deci2Call result
 */
int sceDeci2ExRecv(int socket, void *buf, unsigned short len)
{
	int args[3];

	args[0] = socket;
	args[1] = (int)buf;
	args[2] = len;
	return Deci2Call(-5, args);
}

/**
 * Sends socket data from inside a DECI2 handler.
 *
 * @behavior MUST issue Deci2Call function -6.
 * @param socket socket number returned by sceDeci2Open
 * @param buf data of at least len bytes
 * @param len byte count to send
 * @return the kernel Deci2Call result
 */
int sceDeci2ExSend(int socket, const void *buf, unsigned short len)
{
	int args[3];

	args[0] = socket;
	args[1] = (int)buf;
	args[2] = len;
	return Deci2Call(-6, args);
}

/**
 * Requests a send from inside a DECI2 handler.
 *
 * @behavior MUST issue Deci2Call function -7.
 * @param socket socket number returned by sceDeci2Open
 * @param dest destination node character
 * @return the kernel Deci2Call result
 */
int sceDeci2ExReqSend(int socket, signed char dest)
{
	int args[2];

	args[0] = socket;
	args[1] = dest;
	return Deci2Call(-7, args);
}

/**
 * Locks a DECI2 socket from inside a handler.
 *
 * @behavior MUST issue Deci2Call function -8.
 * @param socket socket number returned by sceDeci2Open
 * @return the kernel Deci2Call result
 */
int sceDeci2ExLock(int socket)
{
	int args[1];

	args[0] = socket;
	return Deci2Call(-8, args);
}

/**
 * Unlocks a DECI2 socket from inside a handler.
 *
 * @behavior MUST issue Deci2Call function -9.
 * @param socket socket number returned by sceDeci2Open
 * @return the kernel Deci2Call result
 */
int sceDeci2ExUnLock(int socket)
{
	int args[1];

	args[0] = socket;
	return Deci2Call(-9, args);
}

/**
 * Prints a string through the kernel debug channel.
 *
 * @behavior MUST issue Deci2Call function 16 with the string address.
 * @param str NUL terminated text
 * @return the kernel Deci2Call result
 */
int kputs(const char *str)
{
	int args[1];

	args[0] = (int)str;
	return Deci2Call(16, args);
}
