#include "../../../include/iopheap.h"
#include "include/syscall.h"
#include "../../../include/sce_sif.h"


int _bind __attribute__((section(".data"))) = -1;
static char cd[64] __attribute__((section(".bss"))) = {0};
static int rdata[16] __attribute__((section(".bss"))) = {0};
int _aih_data[16] __attribute__((section(".bss"))) = {0};
void *_fih_data[16] __attribute__((section(".bss"))) = {0};
/**
 * Request packet that loads a file into IOP memory.
 *
 * @behavior Only the address word and the terminated path MUST be sent.
 */
struct load_packet {
	/** Destination IOP address. */
	void *address;
	/** NUL terminated file path. */
	char path[252];
};
struct load_packet _lih_data __attribute__((section(".bss"))) = {0};

#include "../../../include/sifrpc.h"

/**
 * Binds the IOP heap RPC server.
 *
 * @behavior MUST retry service 0x80000003 after a delay until the server exists.
 * @return 0 when bound, -1 when the bind request fails
 */
int sceSifInitIopHeap(void)
{
	for (;;) {
		int delay;

		if (sceSifBindRpc(cd, 0x80000003, 0) < 0)
			return -1;
		if (*(int *)(cd + 36)) {
			_bind = 0;
			break;
		}
		delay = 0x100000;
		while (delay--)
			;
	}
	return 0;
}

/**
 * Allocates memory on the IOP.
 *
 * @behavior MUST send the size with server function 1.
 * @param size byte count
 * @return the IOP address, or 0 when unbound, when the RPC fails or when the IOP has no room
 */
void *sceSifAllocIopHeap(int size)
{
	if (_bind < 0)
		return 0;
	_aih_data[0] = size;
	if (sceSifCallRpc(cd, 1, 0, _aih_data, 4, rdata, 4, 0, 0) < 0)
		return 0;
	return (void *)rdata[0];
}

/**
 * Frees memory on the IOP.
 *
 * @behavior MUST send the address with server function 2.
 * @param ptr IOP address returned by sceSifAllocIopHeap
 * @return the server result, -1 when the RPC fails, or 0 when unbound
 */
int sceSifFreeIopHeap(void *ptr)
{
	if (_bind < 0)
		return 0;
	_fih_data[0] = ptr;
	if (sceSifCallRpc(cd, 2, 0, _fih_data, 4, rdata, 4, 0, 0) < 0)
		return -1;
	return rdata[0];
}

/**
 * Loads a file into IOP memory.
 *
 * @behavior MUST send the address and the path with server function 3.
 * @param path file path, cut to 251 characters
 * @param address destination IOP address
 * @return the server result, -1 when the RPC fails, or 0 when unbound
 * @hazard The static request packet makes this call non reentrant.
 */
int sceSifLoadIopHeap(const char *path, void *address)
{
	int i;

	if (_bind < 0)
		return 0;
	for (i = 0; i < 252; i++)
		if (!(_lih_data.path[i] = path[i]))
			break;
	if (i == 252) {
		i = 251;
		_lih_data.path[251] = 0;
	}
	_lih_data.address = address;
	_lih_data.path[251] = 0;
	if (sceSifCallRpc(cd, 3, 0, &_lih_data, i + 5, rdata, 4, 0, 0) < 0)
		return -1;
	return rdata[0];
}
