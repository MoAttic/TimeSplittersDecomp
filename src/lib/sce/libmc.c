#include "../../../include/libmc.h"
#include "include/syscall.h"
#include "../../../include/sce_sif.h"
#include "../../../include/eeloadfile.h"
#include "../../../include/libc_stdio.h"
#include "../../../include/sifcmd.h"


/**
 * The SIF RPC client record of the memory card service.
 * @behavior Filled by sceSifBindRpc; server stays null until the IOP side is
 *   bound.
 */
struct client {
	/** RPC client header owned by the SIF library. */
	int header[9];
	/** IOP server data, null until bound. */
	void *server;
};

/**
 * Request block of the descriptor and card level memory card commands.
 * @behavior One static instance, sifParamOrd, is reused by every such command
 *   and holds whatever the last one left.
 */
struct file_command {
	/** Open descriptor. */
	int fd;
	/** Controller port. */
	int port;
	/** Slot on the port. */
	int slot;
	/**
	 * Bytes left to transfer; for the information command, nonzero to ask for the
	 * format state.
	 */
	int size;
	/**
	 * Seek offset; for the information command, nonzero to ask for the free space.
	 */
	int offset;
	/**
	 * Seek base; inline byte count of a write; for the information command,
	 * nonzero to ask for the type.
	 */
	int origin;
	/** EE address the IOP transfers to or from. */
	void *buffer;
	/** EE block that receives the trailing reply. */
	void *next;
	/** Bytes of a write sent inside the request. */
	char data[16];
};

/**
 * Request block of the path based memory card commands.
 * @behavior One static instance, sifParamFname, is reused by every such
 *   command.
 */
struct path_command {
	/** Controller port. */
	int port;
	/** Slot on the port. */
	int slot;
	/** Open flags, listing mode or entry field mask. */
	int flags;
	/** Most directory entries to return. */
	int count;
	/** EE buffer of the entries or of the directory string. */
	void *buffer;
	/** NUL terminated card path. */
	char path[1024];
};

/**
 * A 64 byte card directory entry as exchanged with the IOP.
 * @behavior Read by sceMcSetFileInfo and used by sceMcRename to carry the new
 *   name.
 */
struct file_info {
	/** Entry data other than the name. */
	char attributes[32];
	/** Entry name. */
	char name[32];
};

#include "../../../include/game_libc.h"

#include "../../../include/sifrpc.h"

/* The library stamp has no terminator. */
static char __ps2_libinfo__[16] __attribute__((section(".data"))) = "PsIIlibmc   1650";
int mcRunCmdNo __attribute__((section(".data"))) = 0;

struct client mcClientID __attribute__((section(".bss"))) = {{0}};
int *typeAddr __attribute__((section(".bss"))) = 0;
int *freeAddr __attribute__((section(".bss"))) = 0;
int *formAddr __attribute__((section(".bss"))) = 0;
struct file_info buffFileInfo __attribute__((section(".bss"), aligned(64))) = {{0}};
struct file_command sifParamOrd __attribute__((section(".bss"))) = {0};
struct path_command sifParamFname __attribute__((section(".bss"))) = {0};
char sifParamNext[192] __attribute__((section(".bss"), aligned(64))) = {0};
char currentDir[4096] __attribute__((section(".bss"))) = {0};
int retval[16] __attribute__((section(".bss"))) = {0};

/**
 * Connects to the IOP memory card server and checks its version.
 * @behavior Initialises SIF RPC, binds service 0x80000400 until the server
 *   exists, then calls function 254 and waits. Requires reply word 1 to be at
 *   least 517 and word 2 at least 518, and unbinds on any failure.
 * @note Loops forever if the bind request fails, after printing an error, or
 *   if the server never registers.
 * @return reply word 0 of the server on success, the RPC error minus 100, -120
 *   if reply word 1 is too old, or -121 if reply word 2 is too old
 */
int sceMcInit(void)
{
	int result;

	sceSifInitRpc(0);
	for (;;) {
		int delay;

		if (sceSifBindRpc(&mcClientID, 0x80000400, 0) < 0) {
			printf(mcBindError);
			for (;;)
				;
		}
		if (mcClientID.server)
			break;
		delay = 0x100000;
		while (--delay)
			;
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

/**
 * Exposes the library state to code that extends the memory card client.
 * @behavior Stores the addresses of the reply buffer and of the pending
 *   command number. No checks, no IOP traffic.
 * @param result receives the address of the reply buffer
 * @param command receives the address of the pending command number
 * @return the RPC client record
 */
void *_lmcGetClientPtr(int **result, int **command)
{
	*result = retval;
	*command = &mcRunCmdNo;
	return &mcClientID;
}

/**
 * Starts an asynchronous memory card RPC.
 * @behavior Calls function id without waiting, with a 4 byte reply into
 *   retval, and records id as pending when the call is accepted.
 * @param id RPC function number
 * @param command request block to send
 * @param size request size in bytes
 * @return 0 if sent, else the negative RPC error
 */
static inline int sendCommand(int id, void *command, int size)
{
	int result = sceSifCallRpc(&mcClientID, id, 1, command, size, retval, 4, 0, 0);

	if (!result)
		mcRunCmdNo = id;
	return result;
}

/**
 * Opens a file on a memory card.
 * @behavior Sends memory card RPC function 2 without waiting; the result MUST
 *   be collected with sceMcSync. The path is cut to 1023 characters. The
 *   collected result is the descriptor or a negative card error.
 * @param port controller port, 0 or 1
 * @param slot slot on the port
 * @param path NUL terminated path on the card
 * @param flags open and create flags of the card server
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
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

/**
 * Creates a directory on a memory card.
 * @behavior Sends the open command with flag 64 and records command 11 as
 *   pending. The result MUST be collected with sceMcSync.
 * @param port controller port, 0 or 1
 * @param slot slot on the port
 * @param path NUL terminated directory path
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
int sceMcMkdir(int port, int slot, const char *path)
{
	int result = sceMcOpen(port, slot, path, 64);

	if (result == 0)
		mcRunCmdNo = 11;
	return result;
}

/**
 * Closes a memory card file.
 * @behavior Sends memory card RPC function 3 without waiting; the result MUST
 *   be collected with sceMcSync.
 * @param fd descriptor from a finished sceMcOpen
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
int sceMcClose(int fd)
{
	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	sifParamOrd.fd = fd;
	return sendCommand(3, &sifParamOrd, sizeof(sifParamOrd));
}

/**
 * Moves the position of a memory card file.
 * @behavior Sends memory card RPC function 4 without waiting; the result MUST
 *   be collected with sceMcSync. The collected result is the new position or a
 *   negative card error.
 * @param fd open descriptor
 * @param offset signed byte offset from origin
 * @param origin seek base of the card server
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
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

/**
 * The unaligned head and tail of a card read, sent back by the IOP.
 * @behavior mceIntrReadFixAlign copies both pieces to their destinations.
 */
struct read_edges {
	/** Byte counts of the head and the tail. */
	int first_size, last_size;
	/** EE destinations of the head and the tail. */
	char *first_dest, *last_dest;
	/** Bytes of the head and the tail. */
	char first[64], last[64];
};

/* As in fs_read_intr, the first branch also loads the second size. */
__asm__(".macro nop\n.endm");

/**
 * Completes a card read by storing its unaligned edge bytes.
 * @behavior SIF RPC end callback. Reads the block through its uncached address
 *   and copies each piece whose size is nonzero.
 * @param arg the struct read_edges block in sifParamNext
 * @hazard The sizes are not checked against the 64 byte pieces of the block.
 */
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

/**
 * Reads from a memory card file.
 * @behavior Sends memory card RPC function 5 without waiting; the result MUST
 *   be collected with sceMcSync. Writes back the cache over buffer and the edge
 *   block first. The IOP fills buffer over SIF and mceIntrReadFixAlign stores
 *   the edges. buffer MUST NOT be touched until the command ends.
 * @param fd open descriptor
 * @param buffer destination of at least size bytes
 * @param size bytes to read
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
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

/**
 * Writes to a memory card file.
 * @behavior Sends memory card RPC function 6 without waiting; the result MUST
 *   be collected with sceMcSync. Up to 16 bytes travel inside the request. A
 *   longer write copies the bytes before the first 16 byte boundary into the
 *   request and the IOP fetches the rest, after a full cache flush. buffer MUST
 *   stay unchanged until the command ends.
 * @hazard A negative size overruns the inline buffer of the request.
 * @param fd open descriptor
 * @param buffer source bytes
 * @param size bytes to write; MUST NOT be negative
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
int sceMcWrite(int fd, const char *buffer, int size)
{
	register int small __asm__("$3");
	struct file_command *req;
	struct file_command *command;
	unsigned int i;
	register const char *src __asm__("$8") = buffer;

	if (mcRunCmdNo)
		return mcRunCmdNo;
	if (!mcClientID.server)
		return -100;
	__asm__ volatile("" : "+r"(size) : : "memory");
	req = &sifParamOrd;
	small = size <= 16;
	sifParamOrd.fd = fd;
	if (small) {
		req->origin = size;
		req->buffer = 0;
		__asm__ volatile("" ::: "memory");
		req->size = 0;
	} else {
		register int prefix __asm__("$2");
		int remaining;
		unsigned int prev;
		unsigned int mask = 0xffff0000;

		prefix = (unsigned int)src - 1;
		mask |= 0xfff0;
		__asm__("" : "+r"(mask), "+r"(src));
		prev = (unsigned int)src - 16;

		__asm__("" : "+r"(prev));
		prefix = (prefix & mask) - prev;
		remaining = size - prefix;
		req->buffer = (void *)(src + prefix);
		req->size = remaining;
		__asm__ volatile("" ::: "memory");
		req->origin = prefix;
	}
	{
		struct file_command *payload = &sifParamOrd;
		char *dest;
		unsigned int length;

		length = payload->origin;
		i = 0;
		if (length) {
			__asm__("" : "+r"(payload) : "r"(i));
			command = payload;
			dest = command->data;
			do {
				*(char *)(i + (unsigned int)dest) = src[i];
				i++;
				length = command->origin;
				length = i < length;
			} while (length);
		}
	}
	FlushCache(0);
	{
		int *response;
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

/**
 * Waits for or polls the pending memory card command.
 * @behavior With wait 0 it blocks until the RPC ends; any other value polls
 *   once. When the command has finished it is cleared and its result is stored.
 * @note The name wait is the reverse of its meaning: 0 waits.
 * @param wait 0 to block, nonzero to poll
 * @param cmd if not null, receives the pending command number
 * @param out if not null, receives the result, only when finished
 * @return 1 if finished, 0 if still busy, -1 if no command is pending
 */
int sceMcSync(int wait, int *cmd, int *out)
{
	register int mode __asm__("$16") = wait;
	int *command = cmd;
	int *result = out;
	register int current __asm__("$3");
	int busy;

	current = mcRunCmdNo;
	if (!current)
		return -1;
	__asm__("" : "+r"(mode), "+r"(command), "+r"(result));
	busy = sceSifCheckStatRpc(&mcClientID);
	if (!mode && busy) {
		while (sceSifCheckStatRpc(&mcClientID)) {
			int delay = 100000;

			while (--delay)
				;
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

/**
 * Stores the card information when the information RPC ends.
 * @behavior SIF RPC end callback. Reads the reply block through its uncached
 *   address and copies word 0 to the type, word 1 to the free space and word 36
 *   to the format pointer, skipping null ones.
 * @param arg the reply block, sifParamNext
 */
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

/**
 * Asks for the type, free space and format state of a card.
 * @behavior Sends memory card RPC function 1 without waiting; the result MUST
 *   be collected with sceMcSync. The outputs are written by mceGetInfoApdx when
 *   the RPC ends, so they MUST stay valid until then. A null pointer skips that
 *   item.
 * @param port controller port, 0 or 1
 * @param slot slot on the port
 * @param type receives the card type, or null
 * @param free receives the free space, or null
 * @param format receives the format state, or null
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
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

/**
 * Lists directory entries of a memory card.
 * @behavior Sends memory card RPC function 13 without waiting; the result MUST
 *   be collected with sceMcSync. Writes back the cache over count entries of 64
 *   bytes; the IOP fills them. The collected result is the number of entries or
 *   a negative card error.
 * @param port controller port, 0 or 1
 * @param slot slot on the port
 * @param path NUL terminated search path, cut to 1023 characters
 * @param flags listing mode of the card server
 * @param count most entries to return
 * @param entries destination of count entries; MUST stay valid until the
 *   command ends
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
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

#include "../../../include/mm_files.h"

/**
 * Returns the working directory to the caller of sceMcChdir.
 * @behavior SIF RPC end callback. Copies currentDir through its uncached
 *   address, at most 1023 characters, and terminates it. A null arg is ignored.
 * @param arg destination string of at least 1024 bytes, or null
 */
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

/**
 * Changes the working directory of a memory card.
 * @behavior Sends memory card RPC function 12 without waiting; the result MUST
 *   be collected with sceMcSync. mceStorePwd stores the resulting directory when
 *   the RPC ends.
 * @param port controller port, 0 or 1
 * @param slot slot on the port
 * @param path NUL terminated directory, cut to 1023 characters
 * @param directory 1024 byte buffer that MUST stay valid until the command
 *   ends, or null
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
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

/**
 * Formats a memory card, erasing its contents.
 * @behavior Sends memory card RPC function 16 without waiting; the result MUST
 *   be collected with sceMcSync.
 * @param port controller port, 0 or 1
 * @param slot slot on the port
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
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

/**
 * Deletes a file or empty directory on a memory card.
 * @behavior Sends memory card RPC function 15 without waiting; the result MUST
 *   be collected with sceMcSync.
 * @param port controller port, 0 or 1
 * @param slot slot on the port
 * @param path NUL terminated path, cut to 1023 characters
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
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

/**
 * Flushes the buffered data of a memory card file to the card.
 * @behavior Sends memory card RPC function 10 without waiting; the result MUST
 *   be collected with sceMcSync.
 * @param fd open descriptor
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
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

/**
 * Changes the directory entry of a card file.
 * @behavior Sends memory card RPC function 14 without waiting; the result MUST
 *   be collected with sceMcSync. Copies the 64 byte entry into the shared
 *   buffer, sends the low 3 bits of mask as the flags and flushes the whole
 *   cache.
 * @param port controller port, 0 or 1
 * @param slot slot on the port
 * @param path NUL terminated path, cut to 1023 characters
 * @param input new entry values
 * @param mask selects the fields to apply
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
int sceMcSetFileInfo(int port, int slot, const char *path, const struct file_info *input, int mask)
{
	const struct file_info *info = input;
	register int flags __asm__("$8") = mask;
	const char *name;
	char *dest;
	register struct file_info *buffer __asm__("$3");
	register struct file_info *target __asm__("$10");
	/* The EE copies unaligned entries in groups of three doublewords. */
	/**
	 * The 64 byte entry split into the pieces in which it is copied.
	 * @behavior Lets an unaligned entry move by structure assignment.
	 */
	struct file_parts {
		/** The first two groups of 24 bytes. */
		struct { char bytes[24]; } first, second;
		/** The final 16 bytes. */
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
		int length;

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

/**
 * Renames a file on a memory card.
 * @behavior Sends memory card RPC function 14 without waiting; the result MUST
 *   be collected with sceMcSync. Uses the set entry function with flags 16 and
 *   flushes the whole cache. The pending command is recorded as 19.
 * @param port controller port, 0 or 1
 * @param slot slot on the port
 * @param path NUL terminated path, cut to 1023 characters
 * @param name new name, cut to 31 characters
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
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

/**
 * Removes the format of a memory card, erasing its contents.
 * @behavior Sends memory card RPC function 17 without waiting; the result MUST
 *   be collected with sceMcSync.
 * @param port controller port, 0 or 1
 * @param slot slot on the port
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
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

/**
 * Asks how many more entries a card directory can take.
 * @behavior Sends memory card RPC function 18 without waiting; the result MUST
 *   be collected with sceMcSync. The collected result is the count or a negative
 *   card error.
 * @param port controller port, 0 or 1
 * @param slot slot on the port
 * @param path NUL terminated directory, cut to 1023 characters
 * @return 0 if the command was sent, a negative RPC error, the number of the
 *   pending command if one has not been collected, -100 if the library is not
 *   initialised
 */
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

#ifndef VERSION_US_1_1
__asm__(".include \"asm/data/lib/sce/libmc.c.0/rodata.s\"");
#endif
