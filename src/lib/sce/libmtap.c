#include "../../../include/libmtap.h"
#include "include/syscall.h"
#include "../../../include/sce_sif.h"
#include "../../../include/libgcc2.h"

const char mtap_bind_error[] __attribute__((aligned(8))) = "libmtap: bind failed\n";

void DPRINT(const char *fmt, ...)
{
	sceArgs(__builtin_next_arg(fmt));
}

#include "../../../include/sifrpc.h"

static inline void bindPort(char *client, int id)
{
	int delay;

	for (;;) {
		if (sceSifBindRpc(client, id, 0) < 0) {
			DPRINT(mtap_bind_error);
			exit(-1);
		}
		if (*(int *)(client + 36))
			break;
		delay = 0x10000;
		while (delay--)
			;
	}
}

int sceMtapInit(void)
{
	int delay;

	sceSifInitRpc(0);
	for (;;) {
		if (sceSifBindRpc(port_open, 0x80000901, 0) < 0) {
			DPRINT(mtap_bind_error);
			exit(-1);
		}
		if (*(int *)(port_open + 36))
			break;
		delay = 0x10000;
		while (delay--)
			;
	}
	bindPort(port_close, 0x80000902);
	bindPort(get_connection, 0x80000903);
	bindPort(get_slot_number, 0x800009fe);
	bindPort(change_slot, 0x800009ff);
	return 1;
}

int sceMtapPortOpen(int port)
{
	sif_buffer[0] = port;
	if (sceSifCallRpc(port_open, 1, 0, sif_buffer, 128, sif_buffer, 128, 0, 0) < 0) {
		DPRINT("sceMtapPortOpen: rpc error\n");
		return 0;
	}
	return sif_buffer[1];
}

int sceMtapPortClose(int port)
{
	sif_buffer[0] = port;
	if (sceSifCallRpc(port_close, 1, 0, sif_buffer, 128, sif_buffer, 128, 0, 0) < 0) {
		DPRINT("sceMtapPortClose: rpc error\n");
		return 0;
	}
	return sif_buffer[1];
}

int sceMtapGetConnection(int port)
{
	sif_buffer[0] = port;
	if (sceSifCallRpc(get_connection, 1, 0, sif_buffer, 128, sif_buffer, 128, 0, 0) < 0) {
		DPRINT("sceMtapGetConnection: rpc error\n");
		return 0;
	}
	return sif_buffer[1];
}

int sceMtapGetSlotNumber(int port)
{
	sif_buffer[0] = port;
	if (sceSifCallRpc(get_slot_number, 1, 0, sif_buffer, 128, sif_buffer, 128, 0, 0) < 0) {
		DPRINT("sceMtapGetSlotNumber: rpc error\n");
		return 0;
	}
	return sif_buffer[1];
}

int sceMtapChangeSlot(int port, int slot)
{
	sif_buffer[0] = port;
	sif_buffer[1] = slot;
	if (sceSifCallRpc(change_slot, 1, 0, sif_buffer, 128, sif_buffer, 128, 0, 0) < 0) {
		DPRINT("sceMtapChangeSlot: rpc error\n");
		return 0;
	}
	return sif_buffer[2];
}

__asm__(".include \"asm/data/lib/sce/libmtap.c.0/data.s\"");
__asm__(".include \"asm/data/lib/sce/libmtap.c.0/bss.s\"");
