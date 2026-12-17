#include "include/syscall.h"

extern int sceSifCallRpc(void *client, int function, int mode, void *send, int send_size,
			 void *recv, int recv_size, void (*end)(void *), void *arg);
extern char port_open[], port_close[], get_connection[], get_slot_number[], change_slot[];
extern int sif_buffer[32];

const char mtap_bind_error[] __attribute__((aligned(8))) = "libmtap: bind failed\n";

void DPRINT(const char *fmt, ...)
{
	sceArgs(__builtin_next_arg(fmt));
}

extern void sceSifInitRpc(int mode);
extern int sceSifBindRpc(void *client, int id, int mode);
extern void exit(int status);

static inline void bindPort(char *client, int id)
{
	register int delay __asm__("$2");

	for (;;) {
		if (sceSifBindRpc(client, id, 0) < 0) {
			DPRINT(mtap_bind_error);
			exit(-1);
		}
		if (*(int *)(client + 36))
			break;
		delay = 0x10000;
		RPC_BIND_DELAY(delay);
	}
}

int sceMtapInit(void)
{
	register int delay __asm__("$2");
	register unsigned int high __asm__("$17");

	sceSifInitRpc(0);
	/* The first bind keeps only the high half across retries. */
	__asm__ volatile("lui %0,%%hi(port_open)" : "=r"(high));
	for (;;) {
		register char *client __asm__("$16");

		__asm__ volatile("addiu %0,%1,%%lo(port_open)" : "=r"(client) : "r"(high));
		if (sceSifBindRpc(client, 0x80000901, 0) < 0) {
			register const char *error __asm__("$4");

			__asm__ volatile("lui %0,%%hi(mtap_bind_error)" : "=r"(error));
			__asm__ volatile("addiu %0,%0,%%lo(mtap_bind_error)" : "+r"(error));
			DPRINT(error);
			exit(-1);
		}
		if (*(int *)(client + 36))
			break;
		delay = 0x10000;
		RPC_BIND_DELAY(delay);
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

__asm__(".section .rodata\n.align 3");
__asm__(".include \"asm/data/lib/sce/libmtap.c.0/data.s\"");
__asm__(".include \"asm/data/lib/sce/libmtap.c.0/bss.s\"");
