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
 * @note A compiler barrier remains. Without it the result register is set
 *   before the store of the flag, which changes the instruction order.
 */
int sceSifInitIopHeap(void)
{
	for (;;) {
		int delay;

		if (sceSifBindRpc(cd, 0x80000003, 0) < 0)
			return -1;
		if (*(int *)(cd + 36))
			break;
		delay = 0x100000;
		while (delay--)
			;
	}
	_bind = 0;
	/* Compiler barrier: the flag is stored before the result register is set. */
	__asm__ volatile("" ::: "memory");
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

/* Fill the unbound return delay slot with the zero result. */
__asm__(".macro sd reg,slot\n.purgem sd\nsd \\reg,\\slot\n"
	".macro daddu dst,a,b\n.purgem daddu\n"
	".macro bltz test,target\n.purgem bltz\n"
	".macro sd saved,addr\n.purgem sd\nsd \\saved,\\addr\n"
	"bltz \\test,\\target\ndaddu \\dst,\\a,\\b\n.endm\n.endm\n.endm\n.endm");

/**
 * Loads a file into IOP memory.
 *
 * @behavior MUST send the address and the path with server function 3.
 * @param path file path, cut to 251 characters
 * @param address destination IOP address
 * @return the server result, -1 when the RPC fails, or 0 when unbound
 * @hazard The static request packet makes this call non reentrant.
 * @note Inline assembly remains: plain C with this compiler orders the unbound
 *   return, the packet address and the RPC client address differently from the
 *   program.
 */
int sceSifLoadIopHeap(const char *path, void *address)
{
	int i;
	unsigned int high;
	struct load_packet *packet;
	register char value __asm__("$3");
	char *dest;
	register int result __asm__("$2") = 0;

	if (_bind >= 0) {
		unsigned int reply;
		int *response;
		struct load_packet *send;
		void *client;

		__asm__ volatile("lui %0,%%hi(_lih_data)\n\tlbu %1,0(%2)" : "=&r"(packet), "=r"(value) : "r"(path) : "memory");
		high = (unsigned int)packet;
		i = 0;
		__asm__("addiu %0,%0,%%lo(_lih_data)" : "+r"(packet) : "r"(i));
		__asm__ volatile("sll %0,%1,24\n\tsb %1,4(%2)" : "=r"(client) : "r"(value), "r"(packet) : "memory");
		__asm__ volatile(".macro beq test,z,target\n.purgem beq\nbeq \\test,\\z,\\target\n"
				 "lui %0,%%hi(rdata)\n"
				 ".endm" : "=r"(reply));
		if (client) {
			dest = packet->path;
			do {
				if (++i >= 252)
					break;
				__asm__("addu %0,%1,%2" : "=r"(client) : "r"(i), "r"(dest));
				value = path[i];
				*(char *)client = value;
			} while (value);
		}
		__asm__ volatile(".macro bne a,b,target\n.purgem bne\n.set push\n.set noreorder\n"
				 "bnel \\a,\\b,1f\nsw %0,%%lo(_lih_data)(%1)\n.set pop\n.endm"
				 : : "r"(address), "r"(high));
		if (i == 252) {
			i = 251;
			__asm__("addiu %0,%1,%%lo(_lih_data)" : "=r"(packet) : "r"(high));
			packet->path[251] = 0;
		}
		__asm__ volatile("sw %0,%%lo(_lih_data)(%1)" : : "r"(address), "r"(high) : "memory");
		__asm__ volatile("1:\n\taddiu %0,%1,%%lo(_lih_data)" : "=r"(packet) : "r"(high));
		/* Store the terminator between the two halves of the client address.
		   The packet length includes the address word and the trailing zero. */
		__asm__ volatile("lui %0,%%hi(cd)\n\tsb $0,255(%1)\n\taddiu %0,%0,%%lo(cd)"
				 : "=r"(client) : "r"(packet) : "memory");
		__asm__ volatile("daddu %0,%2,$0\n\taddiu %1,%1,5"
				 : "=r"(send), "+r"(i) : "r"(packet));
		__asm__ volatile(".macro daddu mode,zero,other\n.purgem daddu\ndaddu \\mode,\\zero,\\other\n"
				 "addiu %0,%1,%%lo(rdata)\n.endm" : "=r"(response) : "r"(reply));
		result = sceSifCallRpc(client, 3, 0, send, i, response, 4, 0, 0);
		__asm__ volatile(".set push\n.set noreorder\nbgez %0,1f\n\tlw %0,%%lo(rdata)(%1)\n\tli %0,-1\n1:\n.set pop"
				 : "+r"(result) : "r"(reply) : "memory");
	}
	return result;
}
