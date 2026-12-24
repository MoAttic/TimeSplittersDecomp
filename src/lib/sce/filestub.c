#include "../../../include/filestub.h"
#include "include/syscall.h"
#include "../../../include/sce_sif.h"

/* Start forming the shared table address in the interrupt loop delay slot. */
#define LOCK_TABLE(high, table) \
	__asm__ volatile(".set push\n.set arch=r5900\n.set noreorder\n" \
		"li $3,0x10000\n.align 3\n1:\n\tdi\n\tsync.p\n\tmfc0 $2,$12\n\t" \
		"and $2,$2,$3\n\tnop\n\tbnez $2,1b\n\tlui %0,%%hi(%1)\n.set pop" \
		: "=r"(high) : "i"(&(table)) : "$3", "memory")
#define TABLE_BASE(base, high, table) \
	__asm__("addiu %0,%1,%%lo(%2)" : "=r"(base) : "r"(high), "i"(&(table)))

/**
 * One slot of the EE table of open IOP files.
 * @behavior A slot is free when flags is 0. The table has 16 slots and a file
 *   descriptor is a slot index.
 */
struct iob {
	/** File handle on the IOP side. */
	int handle;
	/** Open flags plus the used mark 0x10000000; 0 means free. */
	int flags;
	/** Never read or written by this unit. */
	int position, length;
};

int _send_data[272] __attribute__((section(".bss"))) = {0};
int _rcv_data[16] __attribute__((section(".bss"))) = {0};
char _intr_data[144] __attribute__((section(".bss"))) = {0};
struct iob _iob[16] __attribute__((section(".bss"))) = {{0}};
char _cd[48] __attribute__((section(".bss"))) = {0};
int _fs_init __attribute__((section(".data"))) = 0;


/**
 * Claims a free file slot.
 * @behavior With interrupts disabled, finds the first slot with zero flags and
 *   marks it used with 0x10000000. Interrupts are enabled on return, even if the
 *   caller had them disabled.
 * @return the claimed slot, or null when all 16 are used
 * @note The interrupt disable loop is assembly: di, sync.p and mfc0 have no C
 *   form, and the table address is split across the loop branch delay slot.
 */
struct iob *new_iob(void)
{
	struct iob *file;
	register int high;
	struct iob *base;

	LOCK_TABLE(high, _iob);
	TABLE_BASE(base, high, _iob);
	for (file = base; file < base + 16; file++) {
		if (!file->flags) {
			file->flags = 0x10000000;
			restoreInterrupts(1);
			return file;
		}
	}
	restoreInterrupts(1);
	return 0;
}

/**
 * Looks up the slot of a file descriptor.
 * @behavior Checks the range only, not whether the slot is in use.
 * @param fd descriptor, 0 to 15
 * @return the slot, or null when fd is out of range
 */
struct iob *get_iob(int fd)
{
	if ((unsigned int)fd >= 16)
		return 0;
	return &_iob[fd];
}

#include "../../../include/sifrpc.h"
#include "../../../include/sifcmd.h"

/**
 * Connects to the IOP file service and resets the file table.
 * @behavior Initialises SIF RPC and binds service 0x80000001, retrying with a
 *   delay until the IOP server exists. Then clears the flags of all 16 slots,
 *   writes back 64 bytes of the interrupt data from the cache and marks the
 *   library initialised.
 * @note Blocks forever if the server never registers. Open descriptors are
 *   lost.
 * @return 0 on success, -1 if the bind request fails
 * @note Inline assembly remains for the loop that clears the flags, whose
 *   padding and branch likely delay slot plain C did not reproduce, and for
 *   the register of the initialised mark.
 */
int sceFsInit(void)
{
	int delay;
	struct iob *file;
	register struct iob *end;

	sceSifInitRpc(0);
	for (;;) {
		if (sceSifBindRpc(_cd, 0x80000001, 0) < 0)
			return -1;
		if (*(int *)(_cd + 36))
			break;
		delay = 0x100000;
		while (delay--)
			;
	}
	/* The EE clears the next flag only in the taken branch delay slot. */
	file = _iob;
	end = file + 16;
	if (file < end) {
		__asm__ volatile(".set push\n\t.set noreorder\n\t"
			"sw $0,4(%0)\n\t.align 3\n\t"
			"1:\n\taddiu %0,%0,%2\n\tsltu $2,%0,%1\n\t"
			"nop\n\tnop\n\tnop\n\tbnezl $2,1b\n\tsw $0,4(%0)\n\t"
			".set pop"
			: "+&r"(file) : "r"(end), "i"(sizeof(*file)) : "$2", "memory");
	}
	sceSifWriteBackDCache(_intr_data, 64);
	{
		register int ready __asm__("$4") = 1;
		register unsigned int high __asm__("$3");

		__asm__ volatile("lui %0,%%hi(_fs_init)" : "=r"(high) : "r"(ready));
		__asm__ volatile("sw %0,%%lo(_fs_init)(%1)" : : "r"(ready), "r"(high) : "memory");
	}
	return 0;
}

/**
 * Marks the file library as not initialised.
 * @behavior Clears _fs_init only, with no IOP traffic. The next sceOpen runs
 *   sceFsInit again.
 * @return always 0
 */
int sceFsReset(void)
{
	_fs_init = 0;
	return 0;
}

/**
 * Argument block of the open RPC, overlaid on _send_data.
 * @behavior Sent to the IOP with only the used part of name.
 */
struct open_request {
	/** Open flags, low 28 bits. */
	int flags;
	/** NUL terminated path. */
	char name[1024];
};

/* Save the high half of the request address across filesystem calls. */
__asm__(".macro lui init,addr\n.purgem lui\nlui \\init,\\addr\nlui $3,%hi(_send_data)\n"
	".macro lui saved,hi\n.purgem lui\ndaddu \\saved,$3,$0\n"
	".macro addiu dst,base,lo\n.purgem addiu\naddiu \\dst,$3,\\lo\n.endm\n.endm\n.endm");

/**
 * Opens a file through the IOP file service.
 * @behavior Initialises the library if needed, claims a slot and calls RPC
 *   function 0 with the flags limited to the low 28 bits and the path cut to
 *   1023 characters. Blocks until the IOP replies. On success the slot stores
 *   the IOP handle and the flags.
 * @bug A failed RPC returns -1 without releasing the claimed slot.
 * @param path NUL terminated path on an IOP device
 * @param flags open flags; bit 0x8000 makes later transfers asynchronous and
 *   bit 0x20000000 skips their data cache write back
 * @return descriptor 0 to 15, -19 if no slot is free, -1 if the RPC fails, or
 *   the negative error of the IOP
 * @note Inline assembly remains: the program keeps the high half of the
 *   request address across calls, which plain C did not reproduce.
 */
int sceOpen(const char *path, int flags)
{
	struct open_request *request = (struct open_request *)_send_data;
	int mode = flags;
	struct iob *file;
	int i;
	int handle;
	int *reply;
	char *client;
	struct iob *base;
	register int ready __asm__("$6") = _fs_init;

	if (!ready)
		sceFsInit();
	file = new_iob();
	if (!file)
		return -19;
	i = 0;
	if ((request->name[0] = path[0])) {
		char *name = request->name;
		while (++i < 1024 && (name[i] = path[i]))
			;
	}
	if (i == 1024) {
		request->name[1023] = 0;
		i = 1023;
	}
	{
		register int masked __asm__("$2") = 0x0fff0000;
		unsigned int high;

		__asm__ volatile("lui %0,%%hi(_rcv_data)" : "=r"(high) : "r"(i));
		__asm__("" : "+r"(masked) : "r"(high));
		masked |= 0xffff;
		__asm__("addiu %0,%1,%%lo(_rcv_data)" : "=r"(reply) : "r"(high), "r"(masked));
		masked = mode & masked;
		__asm__ volatile("lui %0,%%hi(_cd)" : "=r"(client) : "r"(masked));
		request->flags = masked;
		__asm__ volatile("addiu %0,%0,%%lo(_cd)" : "+r"(client) : : "memory");
	}
	i += 5;
	if (sceSifCallRpc(client, 0, 0, _send_data, i, reply, 4, 0, 0) < 0)
		return -1;
	{
		int *uncached = (int *)((unsigned int)reply | 0x20000000);
		handle = *uncached;
	}
	if (handle < 0) {
		file->flags = 0;
		return handle;
	}
	file->handle = handle;
	file->flags |= mode;
	base = _iob;
	return file - base;
}

/**
 * Closes a file descriptor.
 * @behavior Calls RPC function 1 with the IOP handle and frees the slot once
 *   the call succeeds. Blocks until the IOP replies.
 * @param fd descriptor from sceOpen
 * @return the IOP result, -1 if the library is not initialised or the RPC
 *   fails, or -9 for a bad descriptor
 */
int sceClose(int fd)
{
	int *args = _send_data;
	struct iob *file = get_iob(fd);

	if (!_fs_init)
		return -1;
	if (!file || !file->flags)
		return -9;
	args[0] = file->handle;
	if (sceSifCallRpc(_cd, 1, 0, args, 4, _rcv_data, 4, 0, 0) < 0)
		return -1;
	file->flags = 0;
	return _rcv_data[0];
}

/**
 * Moves the position of an open file.
 * @behavior Calls RPC function 4 on the IOP, asynchronously when the file was
 *   opened with bit 0x8000.
 * @param fd descriptor from sceOpen
 * @param offset signed byte offset from origin
 * @param origin seek base understood by the IOP driver
 * @return the new position, 0 when asynchronous, -1 if not initialised or the
 *   RPC fails, or -9 for a bad descriptor
 * @note Inline assembly remains: the program isolates the asynchronous bit
 *   with dsrl, where plain C gives srl.
 */
int sceLseek(int fd, int offset, int origin)
{
	unsigned int mode;
	register int length;
	int *args = _send_data;
	struct iob *file = get_iob(fd);

	if (!_fs_init)
		return -1;
	if (!file || !file->flags)
		return -9;
	args[0] = file->handle;
	args[1] = offset;
	args[2] = origin;
	/* The upper bit of the second flags byte selects asynchronous RPC. */
	mode = ((unsigned char *)&file->flags)[1];
	__asm__("" : "+r"(mode));
	__asm__("li %1,4\n\tdsrl %0,%0,7" : "+r"(mode), "=r"(length));
	if (sceSifCallRpc(_cd, 4, mode, args, 12, _rcv_data, length, 0, 0) < 0)
		return -1;
	if (file->flags & 0x8000)
		return 0;
	return _rcv_data[0];
}

/**
 * The unaligned head and tail of a read, sent back by the IOP.
 * @behavior fs_read_intr copies both pieces to their destinations when the
 *   read RPC ends.
 */
struct read_edges {
	/** Byte counts of the head and the tail. */
	int first_size, last_size;
	/** EE destinations of the head and the tail. */
	char *first_dest, *last_dest;
	/** Bytes of the head and the tail. */
	char first[64], last[64];
};

/* The second size is also loaded in the first branch's delay slot. */
__asm__(".macro nop\n.endm");

/**
 * Completes a read by storing its unaligned edge bytes.
 * @behavior SIF RPC end callback. Reads the block through its uncached address
 *   and copies first_size and last_size bytes to their destinations. Sizes of
 *   zero or less copy nothing.
 * @param arg the struct read_edges block that the IOP filled, _intr_data
 * @note The assembler nop macro and the pinned destination remain: plain C
 *   swaps two registers or places the source address differently.
 */
void fs_read_intr(void *arg)
{
	struct read_edges *edges = (struct read_edges *)((unsigned int)arg | 0x20000000);
	register char *dst __asm__("$7");
	int i;

	if (edges->first_size > 0) {
		dst = edges->first_dest;
		for (i = 0; i < edges->first_size; i++)
			dst[i] = edges->first[i];
	}
	if (edges->last_size > 0) {
		dst = edges->last_dest;
		for (i = 0; i < edges->last_size; i++)
			dst[i] = edges->last[i];
	}
}

__asm__(".purgem nop");

/**
 * Reads from an open file into EE memory.
 * @behavior Writes back the cache over data unless the file has bit
 *   0x20000000, then calls RPC function 2. The IOP transfers the data over SIF
 *   and fs_read_intr stores the edge bytes. With bit 0x8000 the call returns at
 *   once.
 * @hazard data is written by DMA; the caller MUST NOT touch it until the
 *   transfer ends, which sceIoctl command 1 reports.
 * @param fd descriptor from sceOpen
 * @param data destination of at least size bytes
 * @param size bytes to read
 * @return bytes read, 0 when asynchronous, -1 if not initialised or the RPC
 *   fails, or -9 for a bad descriptor
 */
int sceRead(int fd, void *data, int size)
{
	int *args = _send_data;
	struct iob *file = get_iob(fd);
	int mode;

	if (!_fs_init)
		return -1;
	if (!file || !file->flags)
		return -9;
	args[0] = file->handle;
	args[1] = (int)data;
	args[2] = size;
	args[3] = (int)_intr_data;
	mode = 0;
	if (file->flags & 0x8000)
		mode |= 1;
	if (!(file->flags & 0x20000000))
		sceSifWriteBackDCache(data, size);
	sceSifWriteBackDCache(_intr_data, 144);
	sceSifWriteBackDCache(args, 16);
	if (sceSifCallRpc(_cd, 2, mode, args, 16, _rcv_data, 4, fs_read_intr, _intr_data) < 0)
		return -1;
	if (file->flags & 0x8000)
		return 0;
	return _rcv_data[0];
}

/**
 * Writes EE memory to an open file.
 * @behavior Copies the bytes before the first 16 byte boundary, at most size
 *   of them, into the request and calls RPC function 3; the IOP fetches the rest
 *   from EE memory. Writes back the cache over data unless the file has bit
 *   0x20000000. With bit 0x8000 the call returns at once.
 * @hazard An asynchronous caller MUST keep data unchanged until the transfer
 *   ends.
 * @param fd descriptor from sceOpen
 * @param data source bytes
 * @param size bytes to write
 * @return bytes written, 0 when asynchronous, -1 if not initialised or the RPC
 *   fails, or -9 for a bad descriptor
 * @note Inline assembly remains: the register assignment, the conditional move
 *   and the delay slot contents were not reproduced in plain C.
 */
int sceWrite(int fd, void *data, int size)
{
	register unsigned int high __asm__("$16");
	register unsigned int saved __asm__("$23");
	register int *args __asm__("$21");
	register int mode __asm__("$22") = 0;
	register struct iob *file __asm__("$19");
	int prefix;
	int i;
	register char *bytes __asm__("$17");
	char *client;
	int ready;
	unsigned int response;
	register int *reply __asm__("$9");
	register int *send __asm__("$7");
	int handle;

	__asm__("lui %0,%%hi(_send_data)" : "=r"(high));
	saved = high;
	file = get_iob(fd);
	__asm__("" : "+r"(file), "+r"(saved));

	ready = _fs_init;
	__asm__("" : "+r"(ready), "+r"(file));
	__asm__("addiu %0,%1,%%lo(_send_data)" : "=r"(args) : "r"(high), "r"(ready));

	if (!ready)
		goto failed;
	if (!file || !file->flags)
		return -9;

	handle = file->handle;
	ready = (unsigned int)data & 15;
	args[2] = size;
	/* Use the zero register for the aligned prefix. */
	__asm__ volatile("sw %0,%%lo(_send_data)(%1)\n"
		".macro daddu dst,src,z\n.purgem daddu\ndaddu \\dst,$0,\\z\n.endm"
		:: "r"(handle), "r"(saved) : "memory");
	args[1] = (int)data;
	if (!ready)
		prefix = 0;
	else {
		unsigned int block = (unsigned int)data >> 4;
		unsigned int before = (unsigned int)data - 16;
		prefix = (block << 4) - before;
	}
	{
		int shorter = size < prefix;
		int async = file->flags & 0x8000;
		int nowait = mode | 1;

		__asm__("movn %0,%1,%2" : "+r"(prefix) : "r"(size), "r"(shorter));
		if (async)
			mode = nowait;
	}
	if (!(file->flags & 0x20000000))
		sceSifWriteBackDCache(data, size);
	bytes = (char *)((unsigned int)data | 0x20000000);
	args[3] = prefix;
	i = 0;
	/* Start the reply address in the prefix guard's delay slot. */
	__asm__ volatile(".macro blez length,target\n.purgem blez\nblez \\length,\\target\n"
		"lui %0,%%hi(_rcv_data)\n.endm" : "=r"(response) : "r"(i) : "memory");
	/* The byte store fills the loop branch's empty delay slot. */
	__asm__ volatile(".macro sb value,addr\n.purgem sb\n"
		".macro nop\n.purgem nop\nsb \\value,\\addr\n.endm\n.endm");
	if (prefix > 0) {
		register char *dest __asm__("$6") = (char *)(args + 4);
		do {
			dest[i] = bytes[i];
		} while (++i < prefix);
	}
	__asm__ volatile("lui %0,%%hi(_cd)" : "=r"(client) : "r"(i) : "memory");
	/* Finish the client address after the mode argument. */
	__asm__(".macro daddu d,s,z\n.purgem daddu\ndaddu \\d,\\s,\\z\n"
		"addiu %0,%0,%%lo(_cd)\n.endm" : "+r"(client));
	__asm__("addiu %0,%1,%%lo(_send_data)" : "=r"(send) : "r"(saved), "r"(client));
	/* Complete the reply address after the send length. */
	__asm__(".macro li fn,number\n.purgem li\nli \\fn,\\number\n"
		".macro li len,size\n.purgem li\nli \\len,\\size\n"
		"addiu %0,%1,%%lo(_rcv_data)\n.endm\n.endm"
		: "=r"(reply) : "r"(response), "r"(send));

	if (sceSifCallRpc(client, 3, mode, send, 32, reply, 4, 0, 0) < 0) {
failed:
		__asm__ volatile("" ::: "memory");
		return -1;
	}
	handle = file->flags & 0x8000;
	if (handle)
		return 0;
	{
		int value;

		__asm__("lw %0,%%lo(_rcv_data)(%1)" : "=r"(value) : "r"(response) : "memory");
		return value;
	}
}


/**
 * Queries the state of the file service.
 * @behavior Command 1 stores 1 in result while the file RPC is still busy and
 *   0 once it is idle, then returns 0. Other commands send nothing to the IOP
 *   and give the last reply word.
 * @param fd descriptor of an open file
 * @param command 1 to poll for completion
 * @param result receives the busy state for command 1, otherwise unused
 * @return 0 for command 1 or an asynchronous file, else the last reply, -1 if
 *   not initialised, or -9 for a bad descriptor
 */
int sceIoctl(int fd, int command, int *result)
{
	/* The original ioctl frame reserves four argument words. */
	int args[4];
	struct iob *file = get_iob(fd);

	if (!_fs_init)
		return -1;
	if (!file || !file->flags)
		return -9;
	switch (command) {
	case 1:
		if (!sceSifCheckStatRpc(_cd))
			*result = 0;
		else
			*result = command;
		return 0;
	}
	if (file->flags & 0x8000)
		return 0;
	return _rcv_data[0];
}
