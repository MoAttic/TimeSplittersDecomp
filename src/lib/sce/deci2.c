#include "../../../include/deci2.h"
extern int Deci2Call(int operation, int *args);

static int userarea[22];

int sceDeci2Open(unsigned short protocol, void *opt, void (*handler)(int, int, void *))
{
	int args[4];

	args[0] = protocol;
	args[1] = (int)opt;
	args[2] = (int)handler;
	args[3] = (int)userarea | 0x20000000;
	return Deci2Call(1, args);
}

int sceDeci2Close(int socket)
{
	int args[1];

	args[0] = socket;
	return Deci2Call(2, args);
}

int sceDeci2ReqSend(int socket, signed char dest)
{
	int args[2];

	args[0] = socket;
	args[1] = dest;
	return Deci2Call(3, args);
}

int sceDeci2Poll(int socket)
{
	int args[1];

	args[0] = socket;
	return Deci2Call(4, args);
}

int sceDeci2ExRecv(int socket, void *buf, unsigned short len)
{
	int args[3];

	args[0] = socket;
	args[1] = (int)buf;
	args[2] = len;
	return Deci2Call(-5, args);
}

int sceDeci2ExSend(int socket, const void *buf, unsigned short len)
{
	int args[3];

	args[0] = socket;
	args[1] = (int)buf;
	args[2] = len;
	return Deci2Call(-6, args);
}

int sceDeci2ExReqSend(int socket, signed char dest)
{
	int args[2];

	args[0] = socket;
	args[1] = dest;
	return Deci2Call(-7, args);
}

int sceDeci2ExLock(int socket)
{
	int args[1];

	args[0] = socket;
	return Deci2Call(-8, args);
}

int sceDeci2ExUnLock(int socket)
{
	int args[1];

	args[0] = socket;
	return Deci2Call(-9, args);
}

int kputs(const char *str)
{
	int args[1];

	args[0] = (int)str;
	return Deci2Call(16, args);
}

__asm__(".text\n.align 3");
