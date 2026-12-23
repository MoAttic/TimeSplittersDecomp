#include "../../../include/sifcmd.h"
#include "../../../include/ps2regs.h"
#include "include/syscall.h"

struct command {
	unsigned int header[4];
	int index;
	int value;
};

struct handler {
	void (*func)(void *, void *);
	void *arg;
};

struct command_data {
	void *receive;
	void *send;
	int address;
	struct handler *system;
	int system_count;
	struct handler *user;
	int user_count;
	int *registers;
	int reserved[2];
};

unsigned char _packet_buffer[128] __attribute__((section(".bss"))) = {0};
unsigned char _send_buffer[64] __attribute__((section(".bss"))) = {0};
unsigned char _csdata[20] __attribute__((section(".bss"))) = {0};
int sif0_handleid __attribute__((section(".bss"))) = 0;
static struct command_data _data_table __attribute__((section(".bss"))) = {0};
struct handler _sys_buffer[32] __attribute__((section(".bss"))) = {0};
int soft_reg[32] __attribute__((section(".bss"))) = {0};

extern int DisableDmac(int channel);
extern int RemoveDmacHandler(int channel, int id);
extern int _sceSifSendCmd(int id, int mode, void *packet, int size, void *src, void *dst, int len);

void _set_sreg(struct command *packet, struct command_data *data)
{
	data->registers[packet->index] = packet->value;
}

void _change_addr(struct command *packet, struct command_data *data)
{
	data->address = packet->index;
}

int sceSifGetSreg(int index)
{
	return soft_reg[index];
}

int sceSifSetSreg(int index, int value)
{
	return soft_reg[index] = value;
}

struct command_data *sceSifGetDataTable(void)
{
	return &_data_table;
}

extern int _sceSifCmdIntrHdlr(void);
extern int sceSifSendCmd(int id, void *packet, int size, void *src, void *dst, int len);
extern int sceSifGetReg(int reg);
extern int sceSifSetReg(int reg, int value);
extern void FlushCache(int mode);
extern void sceSifSetDChain(void);
extern int AddDmacHandler(int channel, int (*handler)(void), int next);
extern int EnableDmac(int channel);

__asm__(".macro sd reg,addr\n.purgem sd\nli $3,0x10000\nsd \\reg,\\addr\n"
	".macro li dst,mask\n.purgem li\n.endm\n.endm");

void sceSifInitCmd(void)
{
	register struct command_data *table __asm__("$17");
	register struct command_data *data __asm__("$2");
	register struct command_data *initialized __asm__("$16");
	register unsigned int status __asm__("$2");
	register unsigned int packet __asm__("$4");
	register unsigned int packetPage __asm__("$19");
	register unsigned int tablePage __asm__("$18");
	register unsigned int sysPage __asm__("$9");
	register unsigned int outgoing __asm__("$6");
	register unsigned int uncached __asm__("$2");
	register unsigned int base __asm__("$7");
	register struct handler *handlers __asm__("$5");
	register int *reg __asm__("$2");
	register int *soft __asm__("$3");
	register int size __asm__("$8");
	register struct handler *entry __asm__("$3");
	register struct handler *system __asm__("$4");
	register unsigned int change __asm__("$2"), set __asm__("$3");
	register struct command *request __asm__("$3");
	register int i __asm__("$16");

	/* The interrupt loop leaves the receive buffer page in the argument register. */
	DISABLE_AND_SET(status, "lui $4,%%hi(%1)", "i"(&_packet_buffer));
	__asm__ volatile("lui %0,%%hi(_send_buffer)" : "=r"(outgoing), "=r"(packet));
	__asm__ volatile("daddu %0,%1,$0" : "=r"(packetPage) : "r"(packet));
	uncached = 0x20000000;
	__asm__ volatile("" : "+r"(uncached));
	__asm__ volatile("lui %0,%%hi(_sys_buffer)" : "=r"(handlers));
	__asm__ volatile("addiu %0,%0,%%lo(_send_buffer)" : "+r"(outgoing));
	__asm__ volatile("addiu %0,%0,%%lo(_packet_buffer)" : "+r"(packet));
	__asm__ volatile("lui %0,%%hi(_data_table)" : "=r"(base));
	outgoing |= uncached;
	__asm__ volatile("" : "+r"(outgoing));
	packet |= uncached;
	__asm__ volatile("" : "+r"(outgoing), "+r"(packet));
	__asm__ volatile("daddu %0,%1,$0" : "=r"(sysPage) : "r"(handlers));
	__asm__ volatile("lui %0,%%hi(soft_reg)" : "=r"(soft));
	__asm__ volatile("addiu %0,%1,%%lo(_data_table)" : "=r"(data) : "r"(base));
	__asm__ volatile("addiu %0,%0,%%lo(soft_reg)" : "+r"(soft));
	__asm__ volatile("addiu %0,%0,%%lo(_sys_buffer)" : "+r"(handlers));
	__asm__ volatile("sw %0,%%lo(_data_table)(%1)" : : "r"(packet), "r"(base) : "memory");
	size = 32;
	__asm__ volatile("" : "+r"(size) : : "memory");
	data->registers = soft;
	__asm__ volatile("" ::: "memory");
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
		__asm__ volatile("" : "+r"(i) : : "memory");
		__asm__ volatile("nop\n\tnop");
		__asm__ volatile("");
		entry++;
	} while (i >= 0);
	i = 31;
	reg = soft_reg;
	__asm__("" : "+r"(reg));
	reg += 31;
	do {
		*reg = 0;
		i--;
		PAD_SHORT_LOOP(i);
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
	__asm__ volatile("" ::: "memory");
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
		register struct command *req __asm__("$5");
		register int addr __asm__("$2");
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
	__asm__("" : "+r"(status));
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

void sceSifExitCmd(void)
{
	DisableDmac(5);
	RemoveDmacHandler(5, sif0_handleid);
}

struct handler *sceSifSetCmdBuffer(struct handler *handlers, int count)
{
	struct handler *old = _data_table.user;

	_data_table.user = handlers;
	_data_table.user_count = count;
	return old;
}

struct handler *sceSifSetSysCmdBuffer(struct handler *handlers, int count)
{
	struct handler *old = _data_table.system;

	_data_table.system = handlers;
	_data_table.system_count = count;
	return old;
}

static inline struct handler *commandHandler(int id)
{
	unsigned int offset = (unsigned int)id * sizeof(struct handler);
	register struct handler *table __asm__("$4") = id < 0 ? _data_table.system : _data_table.user;
	register struct handler *entry __asm__("$3");

	__asm__("" : "+r"(table));
	entry = (struct handler *)(offset + (unsigned int)table);
	__asm__("" : "+r"(entry));
	return entry;
}

void sceSifAddCmdHandler(int id, void (*func)(void *, void *), void *arg)
{
	struct handler *entry = commandHandler(id);

	entry->func = func;
	entry->arg = arg;
}

void sceSifRemoveCmdHandler(int id)
{
	commandHandler(id)->func = 0;
}

struct transfer {
	void *source;
	void *dest;
	int size;
	int attr;
};

struct header {
	unsigned int size:8;
	unsigned int length:24;
	void *dest;
	int id;
};

extern int sceSifSetDma(struct transfer *list, int count);
extern int isceSifSetDma(struct transfer *list, int count);
extern void sceSifWriteBackDCache(void *address, int size);

int _sceSifSendCmd(int id, int mode, void *packet, int size, void *src, void *dst, int len)
{
	volatile struct transfer list[2];
	register struct header *head __asm__("$19");
	register int count __asm__("$18");
	register volatile int *field __asm__("$3");
	volatile int *baseAttr;
	register volatile int *attr __asm__("$4");
	volatile int *sizep;
	register void *remote __asm__("$4");

	if ((unsigned int)(size - 16) > 96)
		return 0;
	head = packet;
	__asm__("" : "+r"(head));
	__asm__("" : "+r"(len));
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
	__asm__("" : "+r"(field));
	head->id = id;
	__asm__ volatile(".set push\n\t.set mips2\n\tla %0,%1\n\t.set pop" : "=r"(baseAttr) : "m"(list[0].attr));
	*field = size;
	attr = (volatile int *)((char *)baseAttr + count * sizeof(*list));
	__asm__("" : "+r"(attr));
	head->size = size;
	__asm__("" : "+r"(attr) : : "memory");
	__asm__("" : "+r"(count));
	*attr = 68;
	count++;
	sceSifWriteBackDCache(packet, size);
	if (mode & 1)
		return isceSifSetDma((struct transfer *)list, count);
	return sceSifSetDma((struct transfer *)list, count);
}

int sceSifSendCmd(int id, void *packet, int size, void *src, void *dst, int len)
{
	return _sceSifSendCmd(id, 0, packet, size, src, dst, len);
}

int isceSifSendCmd(int id, void *packet, int size, void *src, void *dst, int len)
{
	return _sceSifSendCmd(id, 1, packet, size, src, dst, len);
}

extern void isceSifSetDChain(void);

typedef unsigned int quadword __attribute__((mode(TI)));

/* The receive table uses the high half in v1 while v0 holds the size. */
__asm__(".macro lui dst,hi\n.purgem lui\nlui $3,\\hi\n"
	".macro addiu d,b,lo\n.purgem addiu\naddiu \\d,$3,\\lo\n"
	".macro lw target,src\n.purgem lw\nlw \\target,%lo(_data_table)($3)\n"
	".endm\n.endm\n.endm");

int _sceSifCmdIntrHdlr(void)
{
	quadword copy[7];
	struct command_data *table = &_data_table;
	register unsigned char *packet __asm__("$7");
	register quadword *src __asm__("$6");
	register quadword *out __asm__("$3");
	register int words __asm__("$5");
	register int count __asm__("$4");
	register int command __asm__("$3");
	register void (*func)(void *, void *) __asm__("$6");
	struct handler *handler;
	int id;
	register int byte __asm__("$2");
	register int rounded __asm__("$4");

	restoreInterrupts(1);
	packet = table->receive;
	__asm__("" : "+r"(packet));
	byte = *(volatile unsigned char *)packet;
	__asm__("" : "+r"(byte));
	words = byte & 255;
	__asm__("" : "+r"(words));
	if (!words)
		return 0;
	__asm__ volatile("" ::: "$2");
	/* Round the signed dividend towards zero before shifting. */
	{
		register int size __asm__("$2") = words + 15;
		register int limit __asm__("$3") = -1;

		__asm__("" : "+r"(size));
		__asm__("" : "+r"(limit) : "r"(size));
		rounded = words + 30;
		__asm__("" : "+r"(size), "+r"(limit), "+r"(rounded));
		limit = limit < size;
		__asm__("" : "+r"(limit));
		__asm__("movn %0,%1,%2" : "+r"(rounded) : "r"(size), "r"(limit));
	}
	__asm__("" : "+r"(packet) : "r"(rounded));
	src = (quadword *)packet;
	__asm__("" : "+r"(src), "+r"(rounded));
	words = rounded >> 4;
	__asm__("" : "+r"(src), "+r"(words) : : "memory");
	*packet = 0;
	count = words;
	if (words > 0) {
		out = copy;
		do {
			register quadword data __asm__("$2") = *src;
			__asm__("" : "+r"(data));
			count--;
			src++;
			__asm__("" : "+r"(count), "+r"(src));
			*out = data;
			out++;
		} while (count);
	}
	isceSifSetDChain();
	/* Both handler tables add the shifted index before the base. */
	__asm__ volatile(".macro addu dst,base,index\n.purgem addu\naddu \\dst,\\index,\\base\n"
		".macro addu d,b,i\n.purgem addu\naddu \\d,\\i,\\b\n.endm\n.endm");
	command = ((volatile int *)copy)[2];
	__asm__("" : "+r"(command));
	if (command < 0) {
		id = ((volatile int *)copy)[2] & 0x7fffffff;
		if (id < table->system_count) {
			handler = table->system + id;
			func = handler->func;
			__asm__("" : "+r"(func));
			if (func)
				func(copy, handler->arg);
		}
	} else {
		id = ((volatile int *)copy)[2];
		if (id < table->user_count) {
			handler = table->user + id;
			func = handler->func;
			__asm__("" : "+r"(func));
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
