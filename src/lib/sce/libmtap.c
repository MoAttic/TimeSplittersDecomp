#include "../../../include/libmtap.h"
#include "../../../include/sce_sif.h"
#include "../../../include/libgcc2.h"

const char mtap_bind_error[] __attribute__((aligned(8))) = "libmtap: bind failed\n";

/* The library stamp is padded to 24 bytes. */
static char __ps2_libinfo__[24] __attribute__((section(".data"))) = "PsIIlibmtap 1620";

char port_open[40] __attribute__((section(".bss"))) = {0};
char port_close[40] __attribute__((section(".bss"))) = {0};
char get_connection[40] __attribute__((section(".bss"))) = {0};
char get_slot_number[40] __attribute__((section(".bss"))) = {0};
char change_slot[40] __attribute__((section(".bss"))) = {0};
int sif_buffer[32] __attribute__((section(".bss"), aligned(64))) = {0};

/**
 * Debug print entry that produces no output here.
 *
 * @behavior Ignores every argument.
 * @param fmt format string
 */
void DPRINT(const char *fmt, ...)
{
}

#include "../../../include/sifrpc.h"

/**
 * Initialises the multitap library.
 *
 * @behavior MUST bind the five multitap RPC servers, exiting the program when a bind request
 *   fails.
 * @return always 1
 */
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
	for (;;) {
		if (sceSifBindRpc(port_close, 0x80000902, 0) < 0) {
			DPRINT(mtap_bind_error);
			exit(-1);
		}
		if (*(int *)(port_close + 36))
			break;
		delay = 0x10000;
		while (delay--)
			;
	}
	for (;;) {
		if (sceSifBindRpc(get_connection, 0x80000903, 0) < 0) {
			DPRINT(mtap_bind_error);
			exit(-1);
		}
		if (*(int *)(get_connection + 36))
			break;
		delay = 0x10000;
		while (delay--)
			;
	}
	for (;;) {
		if (sceSifBindRpc(get_slot_number, 0x800009fe, 0) < 0) {
			DPRINT(mtap_bind_error);
			exit(-1);
		}
		if (*(int *)(get_slot_number + 36))
			break;
		delay = 0x10000;
		while (delay--)
			;
	}
	for (;;) {
		if (sceSifBindRpc(change_slot, 0x800009ff, 0) < 0) {
			DPRINT(mtap_bind_error);
			exit(-1);
		}
		if (*(int *)(change_slot + 36))
			break;
		delay = 0x10000;
		while (delay--)
			;
	}
	return 1;
}

/**
 * Opens the multitap on a port.
 *
 * @behavior MUST call the port_open server with the port in the shared buffer.
 * @param port controller port number
 * @return the server reply word, or 0 when the RPC fails
 */
int sceMtapPortOpen(int port)
{
	sif_buffer[0] = port;
	if (sceSifCallRpc(port_open, 1, 0, sif_buffer, 128, sif_buffer, 128, 0, 0) < 0) {
		DPRINT("sceMtapPortOpen: rpc error\n");
		return 0;
	}
	return sif_buffer[1];
}

/**
 * Closes the multitap on a port.
 *
 * @behavior MUST call the port_close server with the port in the shared buffer.
 * @param port controller port number
 * @return the server reply word, or 0 when the RPC fails
 */
int sceMtapPortClose(int port)
{
	sif_buffer[0] = port;
	if (sceSifCallRpc(port_close, 1, 0, sif_buffer, 128, sif_buffer, 128, 0, 0) < 0) {
		DPRINT("sceMtapPortClose: rpc error\n");
		return 0;
	}
	return sif_buffer[1];
}

/**
 * Asks whether a multitap is connected to a port.
 *
 * @behavior MUST call the get_connection server with the port in the shared buffer.
 * @param port controller port number
 * @return the server reply word, or 0 when the RPC fails
 */
int sceMtapGetConnection(int port)
{
	sif_buffer[0] = port;
	if (sceSifCallRpc(get_connection, 1, 0, sif_buffer, 128, sif_buffer, 128, 0, 0) < 0) {
		DPRINT("sceMtapGetConnection: rpc error\n");
		return 0;
	}
	return sif_buffer[1];
}

/**
 * Asks how many slots a port offers.
 *
 * @behavior MUST call the get_slot_number server with the port in the shared buffer.
 * @param port controller port number
 * @return the server reply word, or 0 when the RPC fails
 */
int sceMtapGetSlotNumber(int port)
{
	sif_buffer[0] = port;
	if (sceSifCallRpc(get_slot_number, 1, 0, sif_buffer, 128, sif_buffer, 128, 0, 0) < 0) {
		DPRINT("sceMtapGetSlotNumber: rpc error\n");
		return 0;
	}
	return sif_buffer[1];
}

/**
 * Selects the active slot of a multitap.
 *
 * @behavior MUST call the change_slot server with port and slot.
 * @param port controller port number
 * @param slot slot number
 * @return the server reply word, or 0 when the RPC fails
 */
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
