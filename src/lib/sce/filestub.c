#include "include/syscall.h"

/* Start forming the shared table address in the interrupt loop delay slot. */
#define LOCK_TABLE(high, table) \
	__asm__ volatile(".set push\n.set arch=r5900\n.set noreorder\n" \
		"li $3,0x10000\n.align 3\n1:\n\tdi\n\tsync.p\n\tmfc0 $2,$12\n\t" \
		"and $2,$2,$3\n\tnop\n\tbnez $2,1b\n\tlui %0,%%hi(%1)\n.set pop" \
		: "=r"(high) : "i"(&(table)) : "$3", "memory")
#define TABLE_BASE(base, high, table) \
	__asm__("addiu %0,%1,%%lo(%2)" : "=r"(base) : "r"(high), "i"(&(table)))

extern int _send_data[], _rcv_data[];
extern char _cd[];
extern int sceSifCallRpc(void *client, int function, int mode, void *send, int send_size,
			 void *recv, int recv_size, void (*end)(void *), void *arg);

struct iob {
	int handle;
	int flags;
	int reserved[2];
};

extern struct iob _iob[16];
extern int _fs_init __attribute__((section(".data")));

struct iob *new_iob(void)
{
	struct iob *file;
	register int high __asm__("$2");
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

struct iob *get_iob(int fd)
{
	if ((unsigned int)fd >= 16)
		return 0;
	return &_iob[fd];
}

extern void sceSifInitRpc(int mode);
extern int sceSifBindRpc(void *client, int id, int mode);
extern void sceSifWriteBackDCache(void *data, int size);
extern char _intr_data[];

int sceFsInit(void)
{
	register int delay __asm__("$2");
	struct iob *file;
	register struct iob *end __asm__("$4");

	sceSifInitRpc(0);
	for (;;) {
		if (sceSifBindRpc(_cd, 0x80000001, 0) < 0)
			return -1;
		if (*(int *)(_cd + 36))
			break;
		delay = 0x100000;
		RPC_BIND_DELAY(delay);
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
	__asm__ volatile("" ::: "memory");
	return 0;
}

int sceFsReset(void)
{
	_fs_init = 0;
	return 0;
}

struct open_request {
	int flags;
	char name[1024];
};

/* Save the high half of the request address across filesystem calls. */
__asm__(".macro lui init,addr\n.purgem lui\nlui \\init,\\addr\nlui $3,%hi(_send_data)\n"
	".macro lui saved,hi\n.purgem lui\ndaddu \\saved,$3,$0\n"
	".macro addiu dst,base,lo\n.purgem addiu\naddiu \\dst,$3,\\lo\n.endm\n.endm\n.endm");

int sceOpen(const char *path, int flags)
{
	register struct open_request *request __asm__("$18") = (struct open_request *)_send_data;
	register int mode __asm__("$19") = flags;
	register struct iob *file __asm__("$17");
	register int i __asm__("$8");
	register int handle __asm__("$9");
	register int *reply __asm__("$16");
	register char *client __asm__("$4");
	register struct iob *base __asm__("$2");
	register int ready __asm__("$6") = _fs_init;

	__asm__("" : "+r"(request), "+r"(mode), "+r"(ready));
	if (!ready)
		sceFsInit();
	file = new_iob();
	if (!file)
		return -19;
	i = 0;
	if ((request->name[0] = path[0])) {
		register char *name __asm__("$5") = request->name;
		__asm__("" : "+r"(name));
		while (++i < 1024 && (name[i] = path[i]))
			;
	}
	if (i == 1024) {
		request->name[1023] = 0;
		i = 1023;
	}
	__asm__("" : "+r"(i) : : "memory");
	{
		register int masked __asm__("$2") = 0x0fff0000;
		register unsigned int high __asm__("$3");

		__asm__ volatile("lui %0,%%hi(_rcv_data)" : "=r"(high) : "r"(i));
		__asm__("" : "+r"(masked) : "r"(high));
		masked |= 0xffff;
		__asm__("addiu %0,%1,%%lo(_rcv_data)" : "=r"(reply) : "r"(high), "r"(masked));
		__asm__("" : "+r"(masked) : "r"(reply));
		masked = mode & masked;
		__asm__ volatile("lui %0,%%hi(_cd)" : "=r"(client) : "r"(masked));
		request->flags = masked;
		__asm__ volatile("addiu %0,%0,%%lo(_cd)" : "+r"(client) : : "memory");
	}
	__asm__("" : "+r"(i) : "r"(client));
	i += 5;
	if (sceSifCallRpc(client, 0, 0, _send_data, i, reply, 4, 0, 0) < 0)
		return -1;
	{
		register int *uncached __asm__("$2") = (int *)((unsigned int)reply | 0x20000000);
		__asm__("" : "+r"(uncached));
		handle = *uncached;
	}
	__asm__("" : "+r"(handle));
	if (handle < 0) {
		file->flags = 0;
		return handle;
	}
	file->handle = handle;
	file->flags |= mode;
	base = _iob;
	__asm__("" : "+r"(base));
	return file - base;
}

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

int sceLseek(int fd, int offset, int origin)
{
	unsigned int mode;
	register int length __asm__("$10");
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

struct read_edges {
	int first_size, last_size;
	char *first_dest, *last_dest;
	char first[64], last[64];
};

/* The second size is also loaded in the first branch's delay slot. */
__asm__(".macro nop\n.endm");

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

int sceWrite(int fd, void *data, int size)
{
	register unsigned int high __asm__("$16");
	register unsigned int saved __asm__("$23");
	register int *args __asm__("$21");
	register int mode __asm__("$22") = 0;
	register struct iob *file __asm__("$19");
	register int prefix __asm__("$16");
	register int i __asm__("$5");
	register char *bytes __asm__("$17");
	register char *client __asm__("$4");
	register int ready __asm__("$3");
	register unsigned int response __asm__("$18");
	register int *reply __asm__("$9");
	register int *send __asm__("$7");
	register int handle __asm__("$2");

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
	__asm__("" : "+r"(handle));
	ready = (unsigned int)data & 15;
	__asm__("" : "+r"(ready));
	args[2] = size;
	/* Use the zero register for the aligned prefix. */
	__asm__ volatile("sw %0,%%lo(_send_data)(%1)\n"
		".macro daddu dst,src,z\n.purgem daddu\ndaddu \\dst,$0,\\z\n.endm"
		:: "r"(handle), "r"(saved) : "memory");
	args[1] = (int)data;
	if (!ready)
		prefix = 0;
	else {
		register unsigned int block __asm__("$2") = (unsigned int)data >> 4;
		register unsigned int before __asm__("$3") = (unsigned int)data - 16;
		__asm__("" : "+r"(block), "+r"(before));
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
	__asm__ volatile("" : "+r"(data) : : "memory");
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
		__asm__("" : "+r"(dest));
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
	__asm__("" : "+r"(handle));
	if (handle)
		return 0;
	{
		register int value __asm__("$2");

		__asm__("lw %0,%%lo(_rcv_data)(%1)" : "=r"(value) : "r"(response) : "memory");
		return value;
	}
}

extern int sceSifCheckStatRpc(void *client);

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

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/sce/filestub.c.0/data.s\"");
__asm__(".include \"asm/data/lib/sce/filestub.c.0/bss.s\"");
