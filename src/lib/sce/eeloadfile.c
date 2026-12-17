extern int _lf_bind(void);
extern int sceSifCallRpc(void *client, int function, int mode, void *send, int send_size,
			 void *recv, int recv_size, void (*end)(void *), void *arg);
unsigned int _senddata[128] __attribute__((section(".bss"))) = {0};
static char cd[64] __attribute__((section(".bss"))) = {0};
struct exec_data;

extern int _bind_check __attribute__((section(".data")));
extern int _sceSifLoadModule(const char *path, int arg_len, const char *args, int mode);
extern int _sceSifLoadElfPart(const char *path, const char *part, struct exec_data *data, int mode);

#include "include/syscall.h"

extern int sceSifBindRpc(void *client, int id, int mode);

/* The EE reads the bind flag through a temporary high half while saving
   the register that will hold that address across RPC calls. */
__asm__(".macro sd saved,slot\n.purgem sd\n"
	".macro lui base,high\n.purgem lui\nlui $3,\\high\nsd \\saved,\\slot\n"
	".macro sd link,addr\n.purgem sd\n"
	".macro lw value,source\n.purgem lw\nlw \\value,%lo(_bind_check)($3)\n"
	"daddu \\base,$3,$0\nsd \\link,\\addr\n.endm\n.endm\n.endm\n.endm");

int _lf_bind(void)
{
	register int delay __asm__("$2");

	if (_bind_check < 0) {
		char *client = cd;
retry:
		if (sceSifBindRpc(client, 0x80000006, 0) < 0)
			return -1;
		if (*(int *)(client + 36)) {
			_bind_check = 0;
			goto ready;
		}
		delay = 0x100000;
		RPC_BIND_DELAY(delay);
		goto retry;
	}
ready:
	return 0;
}

int sceSifLoadFileReset(void)
{
	_bind_check = -1;
	return 0;
}

extern char *strncpy(char *dst, const char *src, unsigned int length);
extern void *memcpy(void *dst, const void *src, unsigned int length);

struct load_request {
	int length;
	int reserved;
	char path[252];
	char args[252];
};

#define req ((struct load_request *)_senddata)

/* EE GCC pads both block copy loops even though they exceed the short loop limit. */
__asm__(".macro nop\n.endm\n"
	".macro addu dst,src,amount\n"
	".ifc \\dst\\src,$4$4\n"
	".macro bne lhs,rhs,target\n.purgem bne\n.set push\n.set noreorder\n"
	"bne \\lhs,\\rhs,\\target\naddiu \\dst,\\src,\\amount\n.set pop\n.endm\n"
	".else\naddiu \\dst,\\src,\\amount\n.endif\n.endm");

int _sceSifLoadModule(const char *path, int arg_len, const char *args, int mode)
{
	if (_lf_bind() < 0)
		return -65536;
	strncpy((char *)&_senddata[2], path, 252);
	req->path[251] = 0;
	if (args) {
		if (arg_len > 252) {
			memcpy(req->args, args, 252);
			req->length = 252;
		} else {
			memcpy(req->args, args, arg_len);
			req->length = arg_len;
		}
	} else {
		req->args[0] = 0;
		req->length = 0;
	}
	if (sceSifCallRpc(cd, mode, 0, req, sizeof(*req), req, 4, 0, 0) < 0)
		return -65537;
	return _senddata[0];
}

__asm__(".purgem nop\n.purgem addu");

int sceSifLoadModule(const char *path, int arg_len, const char *args)
{
	return _sceSifLoadModule(path, arg_len, args, 0);
}

struct exec_data {
	unsigned int entry;
	unsigned int gp;
};

int _sceSifLoadElfPart(const char *path, const char *part, struct exec_data *data, int mode)
{
	if (_lf_bind() < 0)
		return -65536;
	strncpy((char *)&_senddata[2], path, 252);
	req->path[251] = 0;
	strncpy(req->args, part, 252);
	req->args[251] = 0;
	if (sceSifCallRpc(cd, mode, 0, req, sizeof(*req), req, 16, 0, 0) < 0)
		return -65537;
	if (!_senddata[0])
		return -65539;
	data->entry = _senddata[0];
	data->gp = _senddata[1];
	return 0;
}

int sceSifLoadElfPart(const char *path, const char *part, struct exec_data *data)
{
	return _sceSifLoadElfPart(path, part, data, 1);
}

int sceSifLoadElf(const char *path, struct exec_data *data)
{
	static const char all[8] __attribute__((section(".rodata"))) = "all";

	return _sceSifLoadElfPart(path, all, data, 1);
}

int sceSifGetIopAddr(unsigned int address, void *data, int size)
{
	if (_lf_bind() < 0)
		return -65536;
	if ((unsigned int)size >= 3)
		return -65538;
	_senddata[0] = address;
	_senddata[1] = size;
	if (sceSifCallRpc(cd, 3, 0, _senddata, 32, _senddata, 32, 0, 0) < 0)
		return -65537;
	if (size == 0)
		*(unsigned char *)data = *(unsigned char *)_senddata;
	else if (size == 1)
		*(unsigned short *)data = *(unsigned short *)_senddata;
	else if (size == 2)
		*(unsigned int *)data = *(unsigned int *)_senddata;
	else
		return -65538;
	return 0;
}

int sceSifSetIopAddr(unsigned int address, const void *data, int size)
{
	unsigned int *args;
	register unsigned int high __asm__("$7");
	unsigned int *send;

	if (_lf_bind() < 0)
		return -65536;
	args = _senddata;
	args[0] = address;
	/* EE GCC keeps the high half of _senddata in $2 after the address store. */
	__asm__ volatile("daddu %0,$2,$0" : "=r"(high) : "r"(args) : "memory");
	args[1] = size;
	if (size == 0)
		*(unsigned char *)&args[2] = *(const unsigned char *)data;
	else if (size == 1)
		*(unsigned short *)&args[2] = *(const unsigned short *)data;
	else if (size == 2)
		args[2] = *(const unsigned int *)data;
	else
		return -65538;
	__asm__("addiu %0,%1,%%lo(_senddata)" : "=r"(send) : "r"(high));
	if (sceSifCallRpc(cd, 2, 0, send, 32, send, 16, 0, 0) < 0)
		return -65537;
	return 0;
}

__asm__(".include \"asm/data/lib/sce/eeloadfile.c.0/data.s\"");
