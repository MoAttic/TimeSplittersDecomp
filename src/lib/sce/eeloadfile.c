#include "../../../include/eeloadfile.h"
#include "../../../include/sce_sif.h"

unsigned int _senddata[128] __attribute__((section(".bss"))) = {0};
static char cd[64] __attribute__((section(".bss"))) = {0};
struct exec_data;

int _bind_check __attribute__((section(".data"))) = -1;

#include "include/syscall.h"

#include "../../../include/sifrpc.h"

/* The EE reads the bind flag through a temporary high half while saving
   the register that will hold that address across RPC calls. */
__asm__(".macro sd saved,slot\n.purgem sd\n"
	".macro lui base,high\n.purgem lui\nlui $3,\\high\nsd \\saved,\\slot\n"
	".macro sd link,addr\n.purgem sd\n"
	".macro lw value,source\n.purgem lw\nlw \\value,%lo(_bind_check)($3)\n"
	"daddu \\base,$3,$0\nsd \\link,\\addr\n.endm\n.endm\n.endm\n.endm");

/**
 * Binds the IOP LOADFILE RPC server once.
 *
 * @behavior MUST retry service 0x80000006 after a delay until the server exists, then remember
 *   the binding.
 * @return 0 when bound, -1 when the bind request fails
 */
int _lf_bind(void)
{
	int delay;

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
		while (delay--)
			;
		goto retry;
	}
ready:
	return 0;
}

/**
 * Forgets the LOADFILE binding, for use after an IOP reset.
 *
 * @behavior MUST make the next call bind again.
 * @return always 0
 */
int sceSifLoadFileReset(void)
{
	_bind_check = -1;
	return 0;
}

#include "../../../include/game_libc.h"

/**
 * Request packet of the LOADFILE module and executable calls.
 *
 * @behavior Its size MUST stay 512 bytes, the size sent to the server.
 */
struct load_request {
	/** Argument length in bytes. */
	int length;
	/** Not used by this file. */
	int reserved;
	/** NUL terminated file path. */
	char path[252];
	/** Module argument block or section name. */
	char args[252];
};

#define req ((struct load_request *)_senddata)

/**
 * Asks the IOP to load and start a module.
 *
 * @behavior MUST send path and arguments to the LOADFILE server in the shared packet buffer,
 *   truncating each to its field.
 * @param path IOP module path, cut to 251 characters
 * @param arg_len argument block length in bytes, cut to 252
 * @param args argument block, or NULL for none
 * @param mode LOADFILE server function number (0 loads a module)
 * @return the server result, -65536 when binding fails, -65537 when the RPC fails
 * @hazard The shared packet buffer makes this call non reentrant.
 */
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

/**
 * Loads and starts an IOP module.
 *
 * @behavior MUST call _sceSifLoadModule with server function 0.
 * @param path IOP module path
 * @param arg_len argument block length in bytes
 * @param args argument block, or NULL for none
 * @return the value of _sceSifLoadModule
 */
int sceSifLoadModule(const char *path, int arg_len, const char *args)
{
	return _sceSifLoadModule(path, arg_len, args, 0);
}

/**
 * Start values of a loaded executable.
 *
 * @behavior Written only after a successful load.
 */
struct exec_data {
	/** Entry point address. */
	unsigned int entry;
	/** Initial global pointer. */
	unsigned int gpReg;
};

/**
 * Asks the IOP to load a named part of an EE executable.
 *
 * @behavior MUST store the entry point and global pointer in data only when the server returns
 *   a nonzero entry point.
 * @param path executable path, cut to 251 characters
 * @param part section name to load, cut to 251 characters
 * @param data receives the entry point and global pointer
 * @param mode LOADFILE server function number (1 loads an executable)
 * @return 0 on success, -65536 when binding fails, -65537 when the RPC fails, -65539 when the
 *   server reports no entry point
 * @hazard The shared packet buffer makes this call non reentrant.
 */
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
	data->gpReg = _senddata[1];
	return 0;
}

/**
 * Loads a named part of an EE executable.
 *
 * @behavior MUST call _sceSifLoadElfPart with server function 1.
 * @param path executable path
 * @param part section name to load
 * @param data receives the entry point and global pointer
 * @return 0 on success, -65536 when binding fails, -65537 when the RPC fails, -65539 when the
 *   server reports no entry point
 */
int sceSifLoadElfPart(const char *path, const char *part, struct exec_data *data)
{
	return _sceSifLoadElfPart(path, part, data, 1);
}

/**
 * Loads every part of an EE executable.
 *
 * @behavior MUST request the part named "all".
 * @param path executable path
 * @param data receives the entry point and global pointer
 * @return 0 on success, -65536 when binding fails, -65537 when the RPC fails, -65539 when the
 *   server reports no entry point
 */
int sceSifLoadElf(const char *path, struct exec_data *data)
{
	static const char all[8] __attribute__((section(".rodata"))) = "all";

	return _sceSifLoadElfPart(path, all, data, 1);
}

/**
 * Reads one value from IOP memory.
 *
 * @behavior MUST copy exactly the width selected by size into data.
 * @param address IOP address
 * @param data destination of the selected width
 * @param size width code: 0 is a byte, 1 a halfword, 2 a word
 * @return 0 on success, -65536 when binding fails, -65538 for a bad width code, -65537 when the
 *   RPC fails
 */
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

/**
 * Writes one value into IOP memory.
 *
 * @behavior MUST send the value of the selected width to the LOADFILE server.
 * @param address IOP address
 * @param data source of the selected width
 * @param size width code: 0 is a byte, 1 a halfword, 2 a word
 * @return 0 on success, -65536 when binding fails, -65538 for a bad width code, -65537 when the
 *   RPC fails
 */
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
