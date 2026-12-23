#include "../../include/streamrpc.h"
#include "../../include/sce_sif.h"

typedef struct {
	char rpcd[36];
	void *serve;
} sceSifClientData;

extern int sceSifBindRpc(sceSifClientData *client, int rpc_number, int mode);

static int sbuf[16] __attribute__((section(".bss")));
static sceSifClientData cd __attribute__((section(".bss")));

/**
 * Binds to the stream RPC server on the IOP.
 *
 * @return 0 on success, -1 when the bind fails.
 */
int stream_RPCinit(void)
{
	do {
		if (sceSifBindRpc(&cd, 0x534a4521, 0) < 0)
			return -1;
	} while (cd.serve == 0);
	return 0;
}

/**
 * Sends one command to the stream server and returns its answer.
 *
 * @param command Command code.
 * @param data Argument value, or a file name pointer for the open command.
 * @return First word of the server reply.
 */
int stream_RPC(int command, int *data)
{
	if ((command & 0xfff0) == 0x8020) {
		sceSifCallRpc(&cd, command, 0, data, 64, sbuf, 64, 0, 0);
	} else {
		sbuf[0] = (int)data;
		sceSifCallRpc(&cd, command, 0, sbuf, 16, sbuf, 64, 0, 0);
	}
	return sbuf[0];
}
