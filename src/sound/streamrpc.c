#include "../../include/streamrpc.h"
#include "../../include/sce_sif.h"

/**
 * Client record of the music stream RPC binding.
 * @behavior streamRpcInit binds it and streamRpc calls the server through it.
 */
typedef struct {
	/** RPC library header, not accessed by this unit. */
	char rpcd[36];
	/** Server record on the IOP; null until the bind reaches the server. */
	void *serve;
} sceSifClientData;

#include "../../include/sifrpc.h"

static int sbuf[16] __attribute__((section(".bss")));
static sceSifClientData cd __attribute__((section(".bss")));

/**
 * Binds to the music stream RPC server on the IOP.
 *
 * @behavior Calls sceSifBindRpc for server 0x534a4521 repeatedly until the server pointer is set.
 * @return 0 once bound, -1 when a bind call fails
 * @hazard Loops forever while the bind succeeds but the server never appears.
 */
int streamRpcInit(void)
{
	do {
		if (sceSifBindRpc(&cd, 0x534a4521, 0) < 0)
			return -1;
	} while (cd.serve == 0);
	return 0;
}

/**
 * Sends one command to the music stream server and returns its reply.
 *
 * @behavior Makes a blocking RPC. Commands 0x8020 to 0x802f send 64 bytes read from `data`; all
 *   others send the value of `data` itself in a 16 byte packet. The reply overwrites the shared
 *   send buffer.
 * @param command stream command code
 * @param data for 0x802x, a buffer of at least 64 readable bytes holding a file name; otherwise an
 *   integer value passed as a pointer
 * @return the first word of the server reply
 * @note The client MUST be bound by streamRpcInit first.
 */
int streamRpc(int command, int *data)
{
	if ((command & 0xfff0) == 0x8020) {
		sceSifCallRpc(&cd, command, 0, data, 64, sbuf, 64, 0, 0);
	} else {
		sbuf[0] = (int)data;
		sceSifCallRpc(&cd, command, 0, sbuf, 16, sbuf, 64, 0, 0);
	}
	return sbuf[0];
}
