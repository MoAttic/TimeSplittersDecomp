#include "../../../include/sifcmd.h"
#include "../../../include/ps2regs.h"
#include "include/syscall.h"

/**
 * Packet layout read by the two built-in system command handlers.
 * @behavior A 16-byte SIF command header followed by two payload words.
 */
struct command {
	unsigned int header[4]; /**< SIF command header words. */
	int index; /**< software register number, or the new peer buffer address. */
	int value; /**< value to store in the software register. */
};

/**
 * One slot of a SIF command dispatch table.
 * @behavior The interrupt handler calls func(packet, arg); a slot with a null
 * func is ignored.
 */
struct handler {
	void (*func)(void *, void *); /**< callback run in interrupt context, or null. */
	void *arg; /**< opaque pointer passed as the second argument. */
};

/**
 * Global state of the EE side of the SIF command protocol.
 * @behavior Filled by sceSifInitCmd and read by the send path and the DMA
 * channel 5 handler.
 */
struct command_data {
	void *receive; /**< uncached receive packet buffer. */
	void *send; /**< uncached send buffer. */
	int address; /**< IOP address of the peer command receive buffer. */
	struct handler *system; /**< handlers for ids with bit 31 set. */
	int system_count; /**< slot count of system. */
	struct handler *user; /**< handlers for ids with bit 31 clear. */
	int user_count; /**< slot count of user. */
	int *registers; /**< software register array. */
	int dma_id, dma_pending; /**< dma_id and dma_pending: not used by this file. */
};

static unsigned char _packet_buffer[128] __attribute__((section(".bss"))) = {0};
unsigned char _send_buffer[64] __attribute__((section(".bss"))) = {0};
unsigned char _csdata[20] __attribute__((section(".bss"))) = {0};
int sif0_handleid __attribute__((section(".bss"))) = 0;
static struct command_data _data_table __attribute__((section(".bss"))) = {0};
struct handler _sys_buffer[32] __attribute__((section(".bss"))) = {0};
int soft_reg[32] __attribute__((section(".bss"))) = {0};

#include "../../../include/intr.h"

/**
 * Stores a software register value sent by the peer.
 * @behavior Writes data->registers[packet->index] = packet->value.
 * @param packet received command; index MUST be in 0..31.
 * @param data command state registered with the handler.
 * @hazard The index is not range checked.
 */
void _set_sreg(struct command *packet, struct command_data *data)
{
	data->registers[packet->index] = packet->value;
}

/**
 * Records a new peer command receive buffer sent by the peer.
 * @behavior Sets data->address to packet->index. Later sends target that
 * address.
 * @param packet received command whose index word holds an IOP address.
 * @param data command state registered with the handler.
 */
void _change_addr(struct command *packet, struct command_data *data)
{
	data->address = packet->index;
}

/**
 * Reads a SIF software register kept in EE memory.
 * @behavior Returns soft_reg[index]. The peer updates these through the
 * set-register command.
 * @param index register number, MUST be in 0..31.
 * @return the current value.
 * @hazard The index is not range checked.
 */
int sceSifGetSreg(int index)
{
	return soft_reg[index];
}

/**
 * Writes a SIF software register kept in EE memory.
 * @behavior Changes only the EE copy; nothing is sent to the IOP.
 * @param index register number, MUST be in 0..31.
 * @param value value to store.
 * @return value.
 * @hazard The index is not range checked.
 */
int sceSifSetSreg(int index, int value)
{
	return soft_reg[index] = value;
}

/**
 * Exposes the global SIF command state.
 * @behavior Returns the address of the static table; no side effects.
 * @return pointer to the command state.
 */
struct command_data *sceSifGetDataTable(void)
{
	return &_data_table;
}

#include "../../../include/iopreset.h"
#include "../../../include/game_libc.h"
#include "../../../include/deci2.h"

__asm__(".macro sd reg,addr\n.purgem sd\nli $3,0x10000\nsd \\reg,\\addr\n"
	".macro li dst,mask\n.purgem li\n.endm\n.endm");

/**
 * Brings up the SIF command layer and handshakes with the IOP.
 * @behavior With interrupts disabled, resets the tables and software registers
 * and installs the address-change (0x80000000) and set-register (0x80000001)
 * system handlers, then enables interrupts. Flushes the cache, clears the
 * channel 5 status, arms the SIF0 chain if idle, and installs
 * _sceSifCmdIntrHdlr on DMA channel 5.
 * @behavior If SIF register 0x80000000 already holds a peer address, sends
 * command 0x80000000 with the EE receive buffer and returns. Otherwise
 * busy-waits for bit 0x20000 of SIF register 4, saves the peer address from
 * register 2 and sends command 0x80000002.
 * @hazard Blocks forever if the IOP never raises the ready bit. Interrupts are
 * enabled on return even if the caller had disabled them.
 */
void sceSifInitCmd(void)
{
	struct command_data *table;
	struct command_data *data;
	register struct command_data *initialized __asm__("$16");
	register unsigned int status __asm__("$2");
	register unsigned int packet __asm__("$4");
	unsigned int packetPage;
	unsigned int tablePage;
	unsigned int sysPage;
	register unsigned int outgoing __asm__("$6");
	unsigned int uncached;
	register unsigned int base __asm__("$7");
	struct handler *handlers;
	int *reg;
	int *soft;
	register int size __asm__("$8");
	struct handler *entry;
	struct handler *system;
	unsigned int change, set;
	struct command *request;
	int i;

	/* The interrupt loop leaves the receive buffer page in the argument register. */
	DISABLE_AND_SET(status, "lui $4,%%hi(%1)", "i"(&_packet_buffer));
	__asm__ volatile("lui %0,%%hi(_send_buffer)" : "=r"(outgoing), "=r"(packet));
	__asm__ volatile("daddu %0,%1,$0" : "=r"(packetPage) : "r"(packet));
	uncached = 0x20000000;
	__asm__ volatile("lui %0,%%hi(_sys_buffer)" : "=r"(handlers));
	__asm__ volatile("addiu %0,%0,%%lo(_send_buffer)" : "+r"(outgoing));
	__asm__ volatile("addiu %0,%0,%%lo(_packet_buffer)" : "+r"(packet));
	__asm__ volatile("lui %0,%%hi(_data_table)" : "=r"(base));
	outgoing |= uncached;
	packet |= uncached;
	__asm__ volatile("daddu %0,%1,$0" : "=r"(sysPage) : "r"(handlers));
	__asm__ volatile("lui %0,%%hi(soft_reg)" : "=r"(soft));
	__asm__ volatile("addiu %0,%1,%%lo(_data_table)" : "=r"(data) : "r"(base));
	__asm__ volatile("addiu %0,%0,%%lo(soft_reg)" : "+r"(soft));
	__asm__ volatile("addiu %0,%0,%%lo(_sys_buffer)" : "+r"(handlers));
	__asm__ volatile("sw %0,%%lo(_data_table)(%1)" : : "r"(packet), "r"(base) : "memory");
	size = 32;
	__asm__ volatile("" : "+r"(size) : : "memory");
	data->registers = soft;
	data->send = (void *)outgoing;
	__asm__ volatile("daddu %0,%1,$0" : "=r"(tablePage) : "r"(base) : "memory");
	data->system_count = size;
	__asm__ volatile("daddu %0,%1,$0" : "=r"(entry) : "r"(handlers) : "memory");
	data->address = 0;
	i = 31;
	__asm__ volatile("" : "+r"(i) : : "memory");
	data->system = handlers;
	data->user = 0;
	__asm__ volatile("" ::: "memory");
	data->user_count = 0;
	do {
		entry->func = 0;
		i--;
		entry->arg = 0;
		entry++;
	} while (i >= 0);
	i = 31;
	reg = soft_reg;
	reg += 31;
	do {
		*reg = 0;
		i--;
		reg--;
	} while (i >= 0);
	__asm__ volatile("lui %0,%%hi(_change_addr)" : "=r"(change));
	__asm__ volatile("lui %0,%%hi(_set_sreg)" : "=r"(set));
	__asm__ volatile("addiu %0,%0,%%lo(_change_addr)" : "+r"(change));
	__asm__ volatile("addiu %0,%1,%%lo(_sys_buffer)" : "=r"(system) : "r"(sysPage));
	__asm__ volatile("addiu %0,%0,%%lo(_set_sreg)" : "+r"(set));
	__asm__ volatile("addiu %0,%1,%%lo(_data_table)" : "=r"(table) : "r"(tablePage));
	__asm__ volatile("sw %0,%%lo(_sys_buffer)(%1)" : : "r"(change), "r"(sysPage) : "memory");
	i = 32;
	__asm__ volatile("" : "+r"(i) : : "memory");
	system[1].func = (void (*)(void *, void *))set;
	system[1].arg = table;
	__asm__ volatile("" ::: "memory");
	system[0].arg = table;
	restoreInterrupts(1);
	FlushCache(0);
	if (*(volatile unsigned int *)EE_D_STAT & 32)
		*(volatile unsigned int *)EE_D_STAT = i;
	if (!(*(volatile unsigned int *)EE_D5_CHCR & 256))
		sceSifSetDChain();
	sif0_handleid = AddDmacHandler(5, _sceSifCmdIntrHdlr, 0);
	EnableDmac(5);
	packet = 0x80000000U;
	__asm__ volatile("1:" : "+r"(packet));
	table->address = sceSifGetReg(packet);
	if (table->address) {
		struct command *req;
		int addr;
		__asm__ volatile("lui %0,%%hi(_csdata)" : "=r"(req));
		__asm__ volatile("lui %0,%%hi(_packet_buffer)" : "=r"(addr));
		__asm__ volatile("addiu %0,%0,%%lo(_csdata)" : "+r"(req));
		__asm__ volatile("addiu %0,%0,%%lo(_packet_buffer)" : "+r"(addr));
		req->index = addr;
		sceSifSendCmd(0x80000000, req, 20, 0, 0, 0);
		return;
	}
	/* The final register read forms the command table address in its delay slot. */
	__asm__ volatile(".macro beq value,zero,retry\n.purgem beq\nbeq \\value,\\zero,\\retry\n"
		".macro li reg,num\n.purgem li\nli \\reg,\\num\n"
		"jal sceSifGetReg\naddiu $16,%0,%%lo(_data_table)\n"
		".macro jal call\n.purgem jal\n.endm\n.endm\n.endm" : : "r"(tablePage));
	while (!(sceSifGetReg(4) & 0x20000))
		;
	__asm__("" : "=r"(initialized));
	status = sceSifGetReg(2);
	initialized->address = status;
	__asm__ volatile("" : "+r"(status) : : "memory");
	packet = 0x80000000U;
	__asm__("" : "+r"(packet));
	sceSifSetReg(packet, status);
	sceSifSetReg(0x80000001, (int)initialized);
	__asm__("addiu %0,%1,%%lo(_packet_buffer)" : "=r"(status) : "r"(packetPage));
	__asm__ volatile("lui %0,%%hi(_csdata)" : "=r"(request));
	__asm__ volatile("addiu %0,%0,%%lo(_csdata)" : "+r"(request));
	__asm__("" : "+r"(request));
	request->index = status;
	request->header[3] = 0;
	sceSifSendCmd(0x80000002, request, 20, 0, 0, 0);
}

/**
 * Shuts down SIF command reception.
 * @behavior Disables DMA channel 5 and removes the handler installed by
 * sceSifInitCmd. Tables are left as they are.
 */
void sceSifExitCmd(void)
{
	DisableDmac(5);
	RemoveDmacHandler(5, sif0_handleid);
}

/**
 * Installs the user command handler table.
 * @behavior Replaces the table used for ids with bit 31 clear. Entries are not
 * cleared and interrupts are not masked.
 * @param handlers caller-owned array that MUST stay valid while installed.
 * @param count number of slots in handlers.
 * @return the previous table, or null if none.
 */
struct handler *sceSifSetCmdBuffer(struct handler *handlers, int count)
{
	struct handler *old = _data_table.user;

	_data_table.user = handlers;
	_data_table.user_count = count;
	return old;
}

/**
 * Installs the system command handler table.
 * @behavior Replaces the table used for ids with bit 31 set, dropping the
 * built-in handlers unless the new table provides them. Interrupts are not
 * masked.
 * @param handlers caller-owned array that MUST stay valid while installed.
 * @param count number of slots in handlers.
 * @return the previous table.
 */
struct handler *sceSifSetSysCmdBuffer(struct handler *handlers, int count)
{
	struct handler *old = _data_table.system;

	_data_table.system = handlers;
	_data_table.system_count = count;
	return old;
}

/**
 * Locates the dispatch slot of a command id.
 * @behavior A negative id selects the system table, otherwise the user table.
 * The byte offset id * 8 wraps at 32 bits, which drops bit 31.
 * @param id command id; its low bits MUST be below the slot count of the
 * table.
 * @return pointer to the slot.
 * @hazard No range or null table check.
 */
static inline struct handler *commandHandler(int id)
{
	unsigned int offset = (unsigned int)id * sizeof(struct handler);
	register struct handler *table __asm__("$4") = id < 0 ? _data_table.system : _data_table.user;
	register struct handler *entry __asm__("$3");

	entry = (struct handler *)(offset + (unsigned int)table);
	__asm__("" : "+r"(entry));
	return entry;
}

/**
 * Registers a callback for a SIF command id.
 * @behavior Overwrites the slot of id in the system or user table.
 * @param id command id; bit 31 selects the system table. It MUST be in range
 * of an installed table.
 * @param func callback run in interrupt context as func(packet, arg); it MUST
 * NOT keep the packet pointer.
 * @param arg opaque pointer passed to func.
 * @hazard The id is not range checked.
 */
void sceSifAddCmdHandler(int id, void (*func)(void *, void *), void *arg)
{
	struct handler *entry = commandHandler(id);

	entry->func = func;
	entry->arg = arg;
}

/**
 * Unregisters the callback of a SIF command id.
 * @behavior Nulls func in the slot; arg is left in place.
 * @param id command id, MUST be in range of an installed table.
 * @hazard The id is not range checked.
 */
void sceSifRemoveCmdHandler(int id)
{
	commandHandler(id)->func = 0;
}

/**
 * One SIF DMA descriptor.
 * @behavior Describes an EE to IOP copy queued with sceSifSetDma.
 */
struct transfer {
	void *source; /**< EE source address. */
	void *dest; /**< IOP destination address. */
	int size; /**< length in bytes. */
	int attr; /**< transfer attribute bits. */
};

/**
 * First three words of an outgoing SIF command packet.
 * @behavior Written by _sceSifSendCmd over the start of the caller packet.
 */
struct header {
	unsigned int size:8; /**< packet length in bytes. */
	unsigned int length:24; /**< payload length in bytes, or 0. */
	void *dest; /**< IOP destination of the payload, or 0. */
	int id; /**< command id. */
};


/**
 * Queues a command packet, with an optional data block, to the IOP.
 * @behavior Returns 0 without effect unless size is 16..112. Writes the header
 * into packet; if len is positive, queues src to dst ahead of the packet.
 * Writes back the packet from the data cache and starts one or two SIF DMA
 * transfers, the packet last with attribute 0x44.
 * @param id command id; bit 31 selects the peer system table.
 * @param mode bit 0: use the interrupt-context DMA call; bit 2: write back src
 * from the data cache first.
 * @param packet caller buffer of size bytes; the first 12 bytes are
 * overwritten.
 * @param size packet length, 16..112 bytes.
 * @param src EE payload address, used when len is positive.
 * @param dst IOP payload address, used when len is positive.
 * @param len payload bytes; 0 or less sends no payload.
 * @return the SIF DMA id, or 0 on a bad size or a refused transfer.
 * @hazard packet and src MUST stay unchanged until the DMA completes.
 */
int _sceSifSendCmd(int id, int mode, void *packet, int size, void *src, void *dst, int len)
{
	volatile struct transfer list[2];
	register struct header *head __asm__("$19");
	int count;
	volatile int *field;
	volatile int *baseAttr;
	volatile int *attr;
	volatile int *sizep;
	void *remote;

	if ((unsigned int)(size - 16) > 96)
		return 0;
	head = packet;
	count = 0;
	if (len > 0) {
		((struct header *)packet)->length = len;
		((struct header *)packet)->dest = dst;
		__asm__("" : "+r"(dst));
		list[0].source = src;
		list[0].dest = dst;
		((struct transfer *)list)[0].size = len;
		((struct transfer *)list)[0].attr = 0;
		count = 1;
		if (mode & 4)
			sceSifWriteBackDCache(src, len);
	} else {
		((struct header *)packet)->length = 0;
		((struct header *)packet)->dest = 0;
	}
	/* Keep the DMA fields as separate stores in packet order. */
	remote = (void *)_data_table.address;
	list[count].source = packet;
	list[count].dest = remote;
	sizep = &list[0].size;
	__asm__("" : "+r"(sizep) : : "memory");
	field = (volatile int *)((char *)sizep + count * sizeof(*list));
	head->id = id;
	__asm__ volatile(".set push\n\t.set mips2\n\tla %0,%1\n\t.set pop" : "=r"(baseAttr) : "m"(list[0].attr));
	*field = size;
	attr = (volatile int *)((char *)baseAttr + count * sizeof(*list));
	head->size = size;
	*attr = 68;
	count++;
	sceSifWriteBackDCache(packet, size);
	if (mode & 1)
		return isceSifSetDma((struct transfer *)list, count);
	return sceSifSetDma((struct dma_transfer *)list, count);
}

/**
 * Sends a SIF command from thread context.
 * @behavior Calls _sceSifSendCmd with mode 0, so src is not written back from
 * the cache; callers MUST do that themselves.
 * @param id command id.
 * @param packet packet buffer; its header is overwritten.
 * @param size packet length, 16..112 bytes.
 * @param src EE payload address.
 * @param dst IOP payload address.
 * @param len payload bytes, or 0.
 * @return the SIF DMA id, or 0 on failure.
 */
int sceSifSendCmd(int id, void *packet, int size, void *src, void *dst, int len)
{
	return _sceSifSendCmd(id, 0, packet, size, src, dst, len);
}

/**
 * Sends a SIF command from interrupt context.
 * @behavior Calls _sceSifSendCmd with mode 1, which starts the DMA with
 * isceSifSetDma and does not write back src.
 * @param id command id.
 * @param packet packet buffer; its header is overwritten.
 * @param size packet length, 16..112 bytes.
 * @param src EE payload address.
 * @param dst IOP payload address.
 * @param len payload bytes, or 0.
 * @return the SIF DMA id, or 0 on failure.
 */
int isceSifSendCmd(int id, void *packet, int size, void *src, void *dst, int len)
{
	return _sceSifSendCmd(id, 1, packet, size, src, dst, len);
}


typedef unsigned int quadword __attribute__((mode(TI)));

/* The receive table uses the high half in v1 while v0 holds the size. */
__asm__(".macro lui dst,hi\n.purgem lui\nlui $3,\\hi\n"
	".macro addiu d,b,lo\n.purgem addiu\naddiu \\d,$3,\\lo\n"
	".macro lw target,src\n.purgem lw\nlw \\target,%lo(_data_table)($3)\n"
	".endm\n.endm\n.endm");

/**
 * DMA channel 5 handler that dispatches a command received from the IOP.
 * @behavior Enables interrupts, then returns at once if the size byte of the
 * receive buffer is 0. Otherwise copies the packet in quadwords to the stack,
 * clears the size byte, rearms the SIF0 chain and calls the slot for the id,
 * if the id is in range and func is set. Handlers get the stack copy.
 * @return always 0.
 * @hazard The copy holds 112 bytes; a larger size byte overflows the stack.
 */
int _sceSifCmdIntrHdlr(void)
{
	quadword copy[7];
	struct command_data *table = &_data_table;
	unsigned char *packet;
	register quadword *src __asm__("$6");
	quadword *out;
	int words;
	register int count __asm__("$4");
	register int command __asm__("$3");
	register void (*func)(void *, void *) __asm__("$6");
	struct handler *handler;
	int id;
	int byte;

	restoreInterrupts(1);
	packet = table->receive;
	byte = *(volatile unsigned char *)packet;
	__asm__("" : "+r"(byte));
	words = byte & 255;
	if (!words)
		return 0;
	words = (words + 15) / 16;
	src = (quadword *)packet;
	__asm__("" : "+r"(src), "+r"(words) : : "memory");
	*packet = 0;
	count = words;
	if (words > 0) {
		out = copy;
		do {
			quadword data = *src;
			__asm__("" : "+r"(data));
			count--;
			src++;
			__asm__("" : "+r"(count), "+r"(src));
			*out = data;
			out++;
		} while (count);
	}
	isceSifSetDChain();
	command = ((volatile int *)copy)[2];
	if (command < 0) {
		id = ((volatile int *)copy)[2] & 0x7fffffff;
		if (id < table->system_count) {
			handler = (struct handler *)(id * sizeof(struct handler) + (unsigned int)table->system);
			func = handler->func;
			if (func)
				func(copy, handler->arg);
		}
	} else {
		id = ((volatile int *)copy)[2];
		if (id < table->user_count) {
			handler = (struct handler *)(id * sizeof(struct handler) + (unsigned int)table->user);
			func = handler->func;
			if (func)
				func(copy, handler->arg);
		}
	}
	__asm__ volatile("sync" ::: "memory");
	restoreInterrupts(1);
	return 0;
}

/* SIF writes back partial groups before the eight-line loop. The EE
 * cache operation has to be bracketed by sync instructions. */
#define WRITE_BACK(offset) "sync\n\tcache 0x18," #offset "(%0)\n\t"

/**
 * Writes a memory range from the data cache back to main memory.
 * @behavior Issues DHWBIN (write back and invalidate) on every 64-byte line
 * touched by the range, each bracketed by sync. Does nothing if size is 0 or
 * less.
 * @param address start of the range; need not be aligned.
 * @param size length in bytes.
 */
void sceSifWriteBackDCache(void *address, int size)
{
	register unsigned int line __asm__("$8");
	register int rem __asm__("$9");
	register int groups __asm__("$10");
	register unsigned int count __asm__("$11");
	register unsigned int mask __asm__("$25");

	__asm__ volatile(".set push\n\t.set noreorder\n\t"
		"lui %4,0xffff\n\tori %4,%4,0xffc0\n\t"
		"blez %6,4f\n\taddu %2,%5,%6\n\t"
		"and %0,%5,%4\n\taddiu %2,%2,-1\n\tand %1,%2,%4\n\t"
		"subu %2,%1,%0\n\tsrl %3,%2,6\n\taddiu %3,%3,1\n\t"
		"andi %1,%3,7\n\tbeqz %1,2f\n\tsrl %2,%3,3\n\t"
		"1:\n\t" WRITE_BACK(0) "sync\n\taddiu %1,%1,-1\n\tnop\n\t"
		"bgtz %1,1b\n\taddiu %0,%0,64\n\t"
		"2:\n\tbeqz %2,4f\n\t3:\n\taddiu %2,%2,-1\n\t"
		WRITE_BACK(0) WRITE_BACK(64) WRITE_BACK(128) WRITE_BACK(192)
		WRITE_BACK(256) WRITE_BACK(320) WRITE_BACK(384) WRITE_BACK(448)
		"sync\n\tbgtz %2,3b\n\taddiu %0,%0,512\n\t"
		"4:\n\tjr $31\n\tnop"
		: "=&r"(line), "=&r"(rem), "=&r"(groups), "=&r"(count), "=&r"(mask)
		: "r"(address), "r"(size) : "memory");
}

/* The compiler return occupies the last word of this object. */
__asm__(".set pop");
