#include "include/syscall.h"

extern int sceSifCallRpc(void *client, int function, int mode, void *send, int send_size,
			 void *recv, int recv_size, void (*end)(void *), void *arg);

int _bind __attribute__((section(".data"))) = -1;
static char cd[64] __attribute__((section(".bss"))) = {0};
static int rdata[16] __attribute__((section(".bss"))) = {0};
int _aih_data[16] __attribute__((section(".bss"))) = {0};
void *_fih_data[16] __attribute__((section(".bss"))) = {0};
struct load_packet {
	void *address;
	char path[252];
};
struct load_packet _lih_data __attribute__((section(".bss"))) = {0};

extern int sceSifBindRpc(void *client, int id, int mode);

int sceSifInitIopHeap(void)
{
	register int i __asm__("$2");

	for (;;) {
		if (sceSifBindRpc(cd, 0x80000003, 0) < 0)
			return -1;
		if (*(int *)(cd + 36))
			break;
		i = 0x100000;
		RPC_BIND_DELAY(i);
	}
	_bind = 0;
	__asm__ volatile("" ::: "memory");
	return 0;
}

void *sceSifAllocIopHeap(int size)
{
	if (_bind < 0)
		return 0;
	_aih_data[0] = size;
	if (sceSifCallRpc(cd, 1, 0, _aih_data, 4, rdata, 4, 0, 0) < 0)
		return 0;
	return (void *)rdata[0];
}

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

int sceSifLoadIopHeap(const char *path, void *address)
{
	register int i __asm__("$8");
	register unsigned int high __asm__("$7");
	register struct load_packet *packet __asm__("$2");
	register char value __asm__("$3");
	register char *dest __asm__("$9");
	register int result __asm__("$2") = 0;

	if (_bind >= 0) {
		register unsigned int reply __asm__("$16");
		register int *response __asm__("$9");
		register struct load_packet *send __asm__("$7");
		register void *client __asm__("$4");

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
		__asm__("" : "+r"(i));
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
