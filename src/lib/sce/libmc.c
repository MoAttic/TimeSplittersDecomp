#include "include/syscall.h"

extern int mcRunCmdNo __attribute__((section(".data")));
extern int retval[];

struct client {
	int header[9];
	void *server;
};

struct file_command {
	int fd;
	int port;
	int slot;
	int size;
	int offset;
	int origin;
	void *buffer;
	void *next;
	int reserved[4];
};

struct path_command {
	int port;
	int slot;
	int flags;
	int count;
	void *buffer;
	char path[1024];
};

struct file_info {
	char attributes[32];
	char name[32];
};

extern struct file_info buffFileInfo;
extern char currentDir[];
extern void FlushCache(int mode);
extern void sceSifWriteBackDCache(void *addr, int size);
extern struct client mcClientID;
extern struct file_command sifParamOrd;
extern struct path_command sifParamFname;
extern int *typeAddr __attribute__((section(".bss")));
extern int *freeAddr __attribute__((section(".bss")));
extern int *formAddr __attribute__((section(".bss")));
extern char *strncpy(char *dest, const char *src, unsigned int count);
extern int sceSifCallRpc(void *client, int function, int mode, void *send, int send_size,
			 void *recv, int recv_size, void (*end)(void *), void *arg);

extern void sceSifInitRpc(int mode);
extern int sceSifBindRpc(struct client *client, int id, int mode);
extern int printf(const char *format, ...);
extern const char mcBindError[], mcVersionError[], mcServerError[];

int sceMcInit(void)
{
	int result;

	sceSifInitRpc(0);
	for (;;) {
		register int delay __asm__("$2");

		if (sceSifBindRpc(&mcClientID, 0x80000400, 0) < 0) {
			printf(mcBindError);
			for (;;)
				;
		}
		if (mcClientID.server)
			break;
		delay = 0x100000;
		__asm__("" : "+r"(delay));
		delay--;
		do {
			register int current __asm__("$2") = delay;
			PAD_SHORT_LOOP(current);
			__asm__("" : "+r"(delay));
			if (!current)
				break;
			delay--;
		} while (1);
		delay--;
		__asm__ volatile("" : : "r"(delay));
	}
	result = sceSifCallRpc(&mcClientID, 254, 0, &sifParamOrd, sizeof(sifParamOrd),
				retval, 12, 0, 0);
	if (result < 0) {
		mcClientID.server = 0;
		return result - 100;
	}
	if (retval[1] < 517) {
		printf(mcVersionError);
		mcClientID.server = 0;
		return -120;
	}
	if (retval[2] < 518) {
		printf(mcServerError);
		mcClientID.server = 0;
		return -121;
	}
	return retval[0];
}

void *_lmcGetClientPtr(int **result, int **command)
{
	*result = retval;
	*command = &mcRunCmdNo;
	return &mcClientID;
}

static inline int sendCommand(int id, void *command, int size)
{
	int result = sceSifCallRpc(&mcClientID, id, 1, command, size, retval, 4, 0, 0);

	if (!result)
		mcRunCmdNo = id;
	return result;
}

int sceMcOpen(int port, int slot, const char *path, int flags)
{
	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	strncpy(sifParamFname.path, path, 1023);
	sifParamFname.port = port;
	sifParamFname.flags = flags;
	sifParamFname.slot = slot;
	sifParamFname.path[1023] = 0;
	return sendCommand(2, &sifParamFname, sizeof(sifParamFname));
}

int sceMcMkdir(int port, int slot, const char *path)
{
	int result = sceMcOpen(port, slot, path, 64);

	if (result == 0)
		mcRunCmdNo = 11;
	return result;
}

int sceMcClose(int fd)
{
	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	sifParamOrd.fd = fd;
	return sendCommand(3, &sifParamOrd, sizeof(sifParamOrd));
}

int sceMcSeek(int fd, int offset, int origin)
{
	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	sifParamOrd.fd = fd;
	sifParamOrd.offset = offset;
	sifParamOrd.origin = origin;
	return sendCommand(4, &sifParamOrd, sizeof(sifParamOrd));
}

struct read_edges {
	int first_size, last_size;
	char *first_dest, *last_dest;
	char first[64], last[64];
};

/* As in fs_read_intr, the first branch also loads the second size. */
__asm__(".macro nop\n.endm");

void mceIntrReadFixAlign(void *arg)
{
	struct read_edges *edges = (struct read_edges *)((unsigned int)arg | 0x20000000);
	char *dst;
	int i;

	if (edges->first_size) {
		dst = edges->first_dest;
		for (i = 0; i < edges->first_size; i++)
			*dst++ = edges->first[i];
	}
	if (edges->last_size) {
		dst = edges->last_dest;
		for (i = 0; i < edges->last_size; i++)
			*dst++ = edges->last[i];
	}
}

__asm__(".purgem nop");

extern char sifParamNext[192];

int sceMcRead(int fd, void *buffer, int size)
{
	int result;

	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	sifParamOrd.fd = fd;
	sifParamOrd.buffer = buffer;
	sifParamOrd.size = size;
	sifParamOrd.next = sifParamNext;
	sceSifWriteBackDCache(buffer, size);
	sceSifWriteBackDCache(sifParamNext, 192);
	result = sceSifCallRpc(&mcClientID, 5, 1, &sifParamOrd, sizeof(sifParamOrd),
				retval, 4, mceIntrReadFixAlign, sifParamNext);
	if (!result)
		mcRunCmdNo = 5;
	return result;
}

/* Keep the upper halves of the three shared addresses across the RPC. */
__asm__(".macro daddu src,arg,z\n.purgem daddu\nlui $2,%hi(mcRunCmdNo)\n"
	".macro lui cmd,addr\n.purgem lui\ndaddu \\src,\\arg,\\z\ndaddu \\cmd,$2,$0\n"
	".macro lw value,source\n.purgem lw\nlw \\value,%lo(mcRunCmdNo)($2)\n.endm\n"
	".macro lui client,hi\n.purgem lui\nlui $2,\\hi\ndaddu \\client,$2,$0\n"
	".macro addiu ptr,base,lo\n.purgem addiu\naddiu \\ptr,$2,\\lo\n.endm\n"
	".macro lui request,page\n.purgem lui\nlui $2,\\page\n"
	".macro addiu ref,upper,offset\n.purgem addiu\ndaddu \\request,$2,$0\naddiu \\ref,$2,\\offset\n"
	".macro sw fd,field\n.purgem sw\nsw \\fd,%lo(sifParamOrd)($2)\n.endm\n"
	".endm\n.endm\n.endm\n.endm\n.endm");

int sceMcWrite(int fd, const char *buffer, int size)
{
	register int small __asm__("$3");
	register struct file_command *req __asm__("$7");
	register struct file_command *command __asm__("$6");
	register unsigned int i __asm__("$5");
	register const char *src __asm__("$8") = buffer;

	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	__asm__ volatile("" : "+r"(size) : : "memory");
	req = &sifParamOrd;
	__asm__("" : "+r"(req), "+r"(src));
	small = size <= 16;
	__asm__("" : "+r"(small));
	sifParamOrd.fd = fd;
	if (small) {
		req->origin = size;
		req->buffer = 0;
		__asm__ volatile("" ::: "memory");
		req->size = 0;
	} else {
		register int prefix __asm__("$2");
		register int remaining __asm__("$5");
		register unsigned int prev __asm__("$4");
		register unsigned int mask __asm__("$3") = 0xffff0000;

		__asm__ volatile("" : "+r"(src));
		prefix = (unsigned int)src - 1;
		__asm__("" : "+r"(prefix), "+r"(mask));
		mask |= 0xfff0;
		__asm__("" : "+r"(mask), "+r"(src));
		prev = (unsigned int)src - 16;

		__asm__("" : "+r"(prev));
		prefix = (prefix & mask) - prev;
		__asm__("" : "+r"(prefix));
		remaining = size - prefix;
		__asm__("" : "+r"(remaining));
		req->buffer = (void *)(src + prefix);
		req->size = remaining;
		__asm__ volatile("" ::: "memory");
		req->origin = prefix;
	}
	{
		register struct file_command *payload __asm__("$3") = &sifParamOrd;
		register char *dest __asm__("$7");
		register unsigned int length __asm__("$2");

		__asm__("" : "+r"(payload));
		length = payload->origin;
		__asm__("" : "+r"(length) : : "$5");
		i = 0;
		if (length) {
			__asm__("" : "+r"(payload) : "r"(i));
			command = payload;
			__asm__("" : "+r"(command));
			dest = (char *)command->reserved;
			__asm__("" : "+r"(dest));
			do {
				*(char *)(i + (unsigned int)dest) = src[i];
				i++;
				length = command->origin;
				__asm__("" : "+r"(length));
				length = i < length;
				__asm__("" : "+r"(length));
			} while (length);
		}
	}
	FlushCache(0);
	__asm__ volatile("" ::: "$9", "memory");
	{
		register int *response __asm__("$9");
		int result;

		__asm__ volatile("lui %0,%%hi(retval)" : "=r"(response));
		__asm__("addiu %0,%0,%%lo(retval)" : "+r"(response));
		result = sceSifCallRpc(&mcClientID, 6, 1, &sifParamOrd, sizeof(sifParamOrd),
				response, 4, 0, 0);
		if (!result)
			mcRunCmdNo = 6;
		return result;
	}
}

extern int sceSifCheckStatRpc(struct client *client);

/* Form the command address while saving its callee-saved register. */
__asm__(".macro sd saved,slot\n.purgem sd\n"
	".macro lui dest,addr\n.purgem lui\nlui $2,\\addr\nsd \\saved,\\slot\n"
	".macro sd reg,pos\n.purgem sd\nsd \\reg,\\pos\ndaddu \\dest,$2,$0\n"
	".macro lw val,source\n.purgem lw\nlw \\val,%lo(mcRunCmdNo)($2)\n"
	".macro lui client,hi\n.purgem lui\nsce_client_high \\client,\\hi\n.endm\n"
	".endm\n.endm\n.endm\n.endm");

/* Keep the high half of the RPC client address for subsequent checks. */
__asm__(".macro sce_client_high reg,addr\n"
	"lui $4,\\addr\ndaddu \\reg,$4,$0\n"
	".macro addiu dst,base,lo\n.purgem addiu\naddiu \\dst,$4,\\lo\n.endm\n.endm");

int sceMcSync(int wait, int *cmd, int *out)
{
	register int mode __asm__("$16") = wait;
	register int *command __asm__("$17") = cmd;
	register int *result __asm__("$18") = out;
	register int current __asm__("$3");
	int busy;

	current = mcRunCmdNo;
	__asm__("" : "+r"(current));
	if (!current)
		return -1;
	__asm__("" : "+r"(mode), "+r"(command), "+r"(result));
	busy = sceSifCheckStatRpc(&mcClientID);
	if (!mode && busy) {
		while (sceSifCheckStatRpc(&mcClientID)) {
			register int delay __asm__("$2");

			delay = 100000;
			__asm__("" : "+r"(delay));
			delay--;
			do {
				register int current __asm__("$2") = delay;
				PAD_SHORT_LOOP(current);
				__asm__("" : "+r"(delay));
				if (!current)
					break;
				delay--;
			} while (1);
			delay--;
			__asm__ volatile("" : : "r"(delay));
		}
		busy = 0;
	}
	busy = !busy;
	if (command)
		*command = mcRunCmdNo;
	if (busy) {
		mcRunCmdNo = 0;
		if (result)
			*result = retval[0];
	}
	return busy;
}

__asm__(".purgem sce_client_high");

void mceGetInfoApdx(void *arg)
{
	int *info = (int *)((unsigned int)arg | 0x20000000);

	if (typeAddr)
		*typeAddr = info[0];
	if (freeAddr)
		*freeAddr = info[1];
	if (formAddr)
		*formAddr = info[36];
}

/* The EE forms high halves in caller registers while it saves the
   registers that hold them across cache and RPC calls. */
__asm__(".macro daddu dst,arg,z\n.purgem daddu\n"
	"lui $2,%hi(mcRunCmdNo)\n"
	".macro lui reg,addr\n.purgem lui\n"
	"daddu \\dst,\\arg,\\z\ndaddu \\reg,$2,$0\n"
	".macro lw value,src\n.purgem lw\nlw \\value,%lo(mcRunCmdNo)($2)\n.endm\n"
	".macro lui client,hi\n.purgem lui\nlui $2,\\hi\ndaddu \\client,$2,$0\n"
	".macro addiu ptr,base,lo\n.purgem addiu\naddiu \\ptr,$2,\\lo\n.endm\n"
	".macro lui cmd,cmdhi\n.purgem lui\nlui $3,\\cmdhi\n"
	".macro lui next,nexthi\n.purgem lui\nlui $2,\\nexthi\n"
	"daddu \\cmd,$3,$0\ndaddu \\next,$2,$0\n"
	".macro addiu p,r,l\n.purgem addiu\naddiu \\p,$3,\\l\n"
	".macro addiu q,b,m\n.purgem addiu\naddiu \\q,$2,\\m\n.endm\n"
	".endm\n.endm\n.endm\n.endm\n.endm\n.endm");

int sceMcGetInfo(int port, int slot, int *type, int *free, int *format)
{
	int result;

	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	sifParamOrd.port = port;
	sifParamOrd.slot = slot;
	sifParamOrd.next = sifParamNext;
	if (type)
		sifParamOrd.origin = 1;
	else
		sifParamOrd.origin = 0;
	if (free)
		sifParamOrd.offset = 1;
	else
		sifParamOrd.offset = 0;
	if (format)
		sifParamOrd.size = 1;
	else
		sifParamOrd.size = 0;
	typeAddr = type;
	freeAddr = free;
	formAddr = format;
	sceSifWriteBackDCache(sifParamNext, 192);
	result = sceSifCallRpc(&mcClientID, 1, 1, &sifParamOrd, sizeof(sifParamOrd),
				retval, 4, mceGetInfoApdx, sifParamNext);
	if (!result)
		mcRunCmdNo = 1;
	return result;
}

int sceMcGetDir(int port, int slot, const char *path, int flags, int count, void *entries)
{
	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	sifParamFname.port = port;
	sifParamFname.slot = slot;
	sifParamFname.flags = flags;
	sifParamFname.count = count;
	sifParamFname.buffer = entries;
	strncpy(sifParamFname.path, path, 1023);
	sifParamFname.path[1023] = 0;
	sceSifWriteBackDCache(entries, count * 64);
	return sendCommand(13, &sifParamFname, sizeof(sifParamFname));
}

extern unsigned int strlen(const char *text);
extern void *memcpy(void *dst, const void *src, unsigned int size);

void mceStorePwd(void *arg)
{
	char *dst = arg;
	int length;

	if (dst) {
		register unsigned int high __asm__("$2");
		unsigned int base;
		char *src;

		__asm__("lui %0,%%hi(currentDir)" : "=r"(high));
		/* Reuse the high half when forming the uncached address after strlen. */
		base = high;
		__asm__("addiu %0,%0,%%lo(currentDir)" : "+r"(high));
		src = (char *)(high | 0x20000000);

		length = strlen(src) < 1024 ? strlen(src) : 1023;
		__asm__("addiu %0,%1,%%lo(currentDir)" : "=r"(high) : "r"(base));
		memcpy(dst, (char *)(high | 0x20000000), length);
		dst[length] = 0;
	}
}

int sceMcChdir(int port, int slot, const char *path, char *directory)
{
	int result;

	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	sifParamFname.port = port;
	sifParamFname.slot = slot;
	sifParamFname.buffer = currentDir;
	strncpy(sifParamFname.path, path, 1023);
	sifParamFname.path[1023] = 0;
	sceSifWriteBackDCache(currentDir, 1024);
	result = sceSifCallRpc(&mcClientID, 12, 1, &sifParamFname, sizeof(sifParamFname),
				retval, 4, mceStorePwd, directory);
	if (!result)
		mcRunCmdNo = 12;
	return result;
}

int sceMcFormat(int port, int slot)
{
	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	sifParamOrd.port = port;
	sifParamOrd.slot = slot;
	return sendCommand(16, &sifParamOrd, sizeof(sifParamOrd));
}

int sceMcDelete(int port, int slot, const char *path)
{
	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	strncpy(sifParamFname.path, path, 1023);
	sifParamFname.port = port;
	sifParamFname.slot = slot;
	sifParamFname.path[1023] = 0;
	sifParamFname.flags = 0;
	return sendCommand(15, &sifParamFname, sizeof(sifParamFname));
}

int sceMcFlush(int fd)
{
	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	sifParamOrd.fd = fd;
	return sendCommand(10, &sifParamOrd, sizeof(sifParamOrd));
}

/* Finish the request address before the port store. The flags store
 * also precedes the move of the path into the strncpy argument. */
__asm__(".macro andi d,s,mask\n.purgem andi\nandi \\d,\\s,\\mask\n"
	".macro sw port,field\n.purgem sw\n"
	".macro addiu dst,base,offset\n.purgem addiu\n"
	"addiu \\dst,\\base,\\offset\nsw \\port,\\field\n"
	".endm\n.endm\n"
	".macro daddu arg,path,zero\n.purgem daddu\n"
	".macro sw flags,slot\n.purgem sw\n"
	"sw \\flags,\\slot\ndaddu \\arg,\\path,\\zero\n"
	".endm\n.endm\n.endm");

int sceMcSetFileInfo(int port, int slot, const char *path, const struct file_info *input, int mask)
{
	register const struct file_info *info __asm__("$7") = input;
	register int flags __asm__("$8") = mask;
	register const char *name __asm__("$5");
	register char *dest __asm__("$4");
	register struct file_info *buffer __asm__("$3");
	register struct file_info *target __asm__("$10");
	/* The EE copies unaligned entries in groups of three doublewords. */
	struct file_parts {
		struct { char bytes[24]; } first, second;
		struct { char bytes[16]; } last;
	};
	register unsigned int high __asm__("$2");

	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	sifParamFname.port = port;
	sifParamFname.slot = slot;
	flags &= 7;
	__asm__("" : "+r"(flags), "+r"(info) : : "memory");
	__asm__("lui %0,%%hi(buffFileInfo)" : "=r"(high));
	sifParamFname.flags = flags;
	name = path;
	__asm__ volatile("" : "+r"(name) : : "memory");
	__asm__("addiu %0,%1,%%lo(buffFileInfo)" : "=r"(buffer) : "r"(high), "r"(name));
	dest = sifParamFname.path;
	__asm__("addiu %0,%1,%%lo(buffFileInfo)" : "=r"(target) : "r"(high), "r"(dest), "r"(buffer));
	{
		struct file_parts *to = (struct file_parts *)target;
		const struct file_parts *from = (const struct file_parts *)info;

		to->first = from->first;
		to->second = from->second;
		to->last = from->last;
	}
	{
		register int length __asm__("$6");

		__asm__ volatile("" : "+r"(high) : : "$6", "memory");
		length = 1023;
		__asm__ volatile("" : "+r"(length) : : "memory");
		sifParamFname.buffer = buffer;
		strncpy(dest, name, length);
	}
	sifParamFname.path[1023] = 0;
	FlushCache(0);
	return sendCommand(14, &sifParamFname, sizeof(sifParamFname));
}

int sceMcRename(int port, int slot, const char *path, const char *name)
{
	int result;

	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	sifParamFname.port = port;
	sifParamFname.slot = slot;
	sifParamFname.flags = 16;
	strncpy(sifParamFname.path, path, 1023);
	sifParamFname.path[1023] = 0;
	strncpy(buffFileInfo.name, name, 32);
	buffFileInfo.name[31] = 0;
	sifParamFname.buffer = &buffFileInfo;
	FlushCache(0);
	result = sceSifCallRpc(&mcClientID, 14, 1, &sifParamFname, sizeof(sifParamFname),
				retval, 4, 0, 0);
	if (!result)
		mcRunCmdNo = 19;
	return result;
}

int sceMcUnformat(int port, int slot)
{
	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	sifParamOrd.port = port;
	sifParamOrd.slot = slot;
	return sendCommand(17, &sifParamOrd, sizeof(sifParamOrd));
}

int sceMcGetEntSpace(int port, int slot, const char *path)
{
	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	sifParamFname.port = port;
	sifParamFname.slot = slot;
	strncpy(sifParamFname.path, path, 1023);
	sifParamFname.path[1023] = 0;
	return sendCommand(18, &sifParamFname, sizeof(sifParamFname));
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/sce/libmc.c.0/data.s\"");
#ifndef VERSION_US_1_1
__asm__(".include \"asm/data/lib/sce/libmc.c.0/rodata.s\"");
#endif
__asm__(".include \"asm/data/lib/sce/libmc.c.0/bss.s\"");
