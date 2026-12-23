#include "../../../include/tty.h"
struct queue {
	int size;
	int count;
	unsigned char *read;
	unsigned char *write;
	unsigned char data[256];
};

static struct queue q __attribute__((section(".bss"))) = {0};
unsigned char tinfo[48] __attribute__((section(".bss"))) = {0};
unsigned char wbuf[320] __attribute__((section(".bss"))) = {0};
unsigned char rbuf[320] __attribute__((section(".bss"))) = {0};

struct queue *QueueInit(int size)
{
	q.size = size;
	q.count = 0;
	q.read = q.write = q.data;
	return &q;
}

void QueuePeekWriteDone(struct queue *queue)
{
	queue->count++;
	if (++queue->write == queue->data + queue->size)
		queue->write = queue->data;
}

void QueuePeekReadDone(struct queue *queue)
{
	queue->count--;
	if (++queue->read == queue->data + queue->size)
		queue->read = queue->data;
}

struct tty_info {
	int handle;
	volatile int state[3];
	void *write_buffer;
	void *read_buffer;
	struct queue *queue;
};

struct tty_packet {
	unsigned short size, reserved, protocol;
	char from, to;
	int flags;
};

#include "include/syscall.h"

extern int sceDeci2ReqSend(int handle, int dest);
extern void sceDeci2Poll(int handle);
extern int sceDeci2ExSend(int handle, void *buf, unsigned short size);
extern int sceDeci2ExRecv(int handle, void *buf, unsigned short size);
extern int kprintf(const char *format, ...);
__asm__(".pushsection .rodata\nttyMessages:\n.popsection");
extern const char ttyMessages[];

/* Save the packet register in the dispatch branch delay slot. */
__asm__(".macro tty_save\n.macro sd reg,slot\n.purgem sd\n"
	".ifc \\reg,$18\n"
	".macro beq event,id,target\n.purgem beq\nbeq \\event,\\id,\\target\n"
	"sd \\reg,\\slot\n.endm\n"
	".else\nsd \\reg,\\slot\ntty_save\n.endif\n.endm\n.endm\ntty_save");

void sceTtyHandler(int event, int param, void *arg)
{
	register struct tty_info *info __asm__("$17") = arg;
	register int amount __asm__("$16") = param;
	struct tty_packet *packet;
	register int i __asm__("$16");
	int sent;

	__asm__("" : "+r"(info));

	switch (event) {
	case 1:
	case 2:
		if (amount) {
			if ((unsigned int)(info->state[1] + amount) > sizeof(rbuf))
				kprintf(ttyMessages);
			__asm__ volatile("" ::: "memory");
			{
				register int offset __asm__("$2") = info->state[1];
				register char *buffer __asm__("$5") = info->read_buffer;

				__asm__("" : "+r"(offset), "+r"(buffer));
				amount = sceDeci2ExRecv(info->handle, buffer + offset, amount);
			}
			if (amount < 0)
				kprintf(ttyMessages + 40);
			info->state[1] += amount;
		} else {
			packet = info->read_buffer;
			for (i = 12; i < packet->size; i++) {
				register struct queue *queue __asm__("$2") = info->queue;
				register unsigned char *source __asm__("$3");

				__asm__("" : "+r"(queue) : : "memory");
				source = info->read_buffer;
				/* Reuse the size register before loading the next queue pointer. */
				__asm__(".macro slt dst,index,size\n.purgem slt\nslt \\size,\\index,\\size\n"
					".macro bnel test,z,target\n.purgem bnel\nbnel \\size,\\z,\\target\n.endm\n.endm" : "+r"(source));
				*queue->write = source[i];
				QueuePeekWriteDone(info->queue);
			}
			info->state[1] = 0;
		}
		break;
	case 3:
		sent = sceDeci2ExSend(info->handle, info->write_buffer, info->state[0]);
		if (sent < 0) {
			kprintf(ttyMessages + 64, sent);
			info->state[2] = 0;
		} else {
			info->write_buffer = (char *)info->write_buffer + sent;
			info->state[0] -= sent;
		}
		break;
	case 4:
		if (info->state[0])
			kprintf(ttyMessages + 88, info->state[0]);
		info->state[2] = 0;
		break;
	}
}

__asm__(".purgem tty_save");

int sceTtyWrite(const char *data, int len)
{
	register struct tty_info *info __asm__("$16");
	register const char *buf __asm__("$7") = data;
	register unsigned int high __asm__("$17");
	register struct tty_info *first __asm__("$2");
	register struct tty_info *shared __asm__("$4");
	register int busy __asm__("$3");
	register unsigned int mask __asm__("$2");
	register struct tty_packet *write __asm__("$3");
	register struct tty_packet *packet __asm__("$9");
	register char *out __asm__("$6");
	register int consumed __asm__("$18") = 0;
	register int length __asm__("$8");
	register int nl __asm__("$10");
	register int cr __asm__("$4");
	register int end __asm__("$11");
	register int total __asm__("$2");
	register int size __asm__("$5") = len;
	register int dest __asm__("$5");
	register int handle __asm__("$4");

	__asm__("lui %0,%%hi(tinfo)" : "=r"(first));
	high = (unsigned int)first;
	__asm__("addiu %0,%1,%%lo(tinfo)" : "=r"(first) : "r"(first));
	length = 0;
	busy = first->state[2];
	__asm__("" : "+r"(busy), "+r"(size), "+r"(buf), "+r"(length), "+r"(consumed));
	__asm__ volatile("" : "+r"(busy) : : "$2");
	if (busy)
		return -1;
	DISABLE_AND_SET(mask, "lui %0,%1", "i"(0x2000));
	__asm__ volatile("" : "+r"(size), "+r"(length), "+r"(consumed));
	write = (struct tty_packet *)wbuf;
	__asm__("addiu %0,%1,%%lo(tinfo)" : "=r"(shared) : "r"(high), "r"(write));
	__asm__("or %0,%0,%1" : "+r"(write) : "r"(mask), "r"(shared));
	__asm__("" : "+r"(write), "+r"(shared));
	__asm__("li %0,-1" : "=r"(end) : "r"(write));
	__asm__("li %0,1" : "=r"(mask) : "r"(end));
	__asm__("" : "+r"(end), "+r"(mask), "+r"(write));
	packet = write;
	__asm__("" : "+r"(packet));
	shared->state[2] = mask;
	__asm__ volatile("addiu %0,%1,12" : "=r"(out) : "r"(packet) : "memory");
	shared->write_buffer = write;
	__asm__ volatile("" ::: "memory");
	nl = 10;
	cr = 13;
	__asm__("" : "+r"(nl), "+r"(cr), "+r"(size));
	for (;;) {
		size--;
		__asm__("addiu %0,%1,%%lo(tinfo)" : "=r"(info) : "r"(high), "r"(size));
		if (size == end)
			break;
		if (*buf == nl) {
			*out++ = cr;
			if (++length >= 256)
				break;
		}
		{
			register unsigned char ch __asm__("$3") = *buf;
			__asm__("" : "+r"(ch));
			length++;
			buf++;
			consumed++;
			__asm__("" : "+r"(length), "+r"(buf), "+r"(consumed));
			*out++ = ch;
		}
		if (length >= 256) {
			__asm__("addiu %0,%1,%%lo(tinfo)" : "=r"(info) : "r"(high));
			break;
		}
	}
	__asm__("" : "+r"(info));
	__asm__("" : "+r"(length));
	total = length + 12;
	__asm__("" : "+r"(total));
	info->state[0] = total;
	busy = info->state[0];
	__asm__("" : "+r"(busy));
	dest = packet->to;
	__asm__("lw %0,%%lo(tinfo)(%1)" : "=r"(handle) : "r"(high), "r"(dest) : "memory");
	packet->size = busy;
	if (sceDeci2ReqSend(handle, dest) < 0) {
		info->state[2] = 0;
		restoreInterrupts(1);
		return -1;
	}
	while (info->state[2]) {
		__asm__("lw %0,%%lo(tinfo)(%1)" : "=r"(handle) : "r"(high) : "memory");
		__asm__ volatile("" : "+r"(handle));
		__asm__ volatile("nop");
		sceDeci2Poll(handle);
	}
	restoreInterrupts(1);
	return consumed;
}

int sceTtyRead(void *buf, int size)
{
	char *buffer = buf;
	struct tty_info *info;
	int i = 0;

	if (size <= 0)
		goto end;
	info = (struct tty_info *)tinfo;
	do {
		register struct queue *input __asm__("$4") = info->queue;

		while (!*(volatile int *)&input->count)
			;
		__asm__ volatile("" ::: "memory");
		buffer[i] = *info->queue->read;
		QueuePeekReadDone(info->queue);
		if (buffer[i] == '\n' || buffer[i] == '\r')
			return i + 1;
		i++;
	} while (i < size);
end:
	return i;
}

extern void FlushCache(int mode);
extern void sceTtyHandler(int event, int param, void *arg);
extern int sceDeci2Open(int protocol, void *info, void (*handler)(int, int, void *));

int sceTtyInit(void)
{
	struct tty_info *info = (struct tty_info *)tinfo;
	register struct tty_packet *packet __asm__("$2");
	register void *read_buffer __asm__("$4");
	register unsigned int uncached __asm__("$3");

	FlushCache(0);
	info->handle = sceDeci2Open(0x210, info, sceTtyHandler);
	if (*(volatile int *)&info->handle < 0)
		return 0;
	uncached = 0x20000000;
	info->state[2] = 0;
	info->state[0] = 0;
	info->state[1] = 0;
	read_buffer = (void *)((unsigned int)rbuf | uncached);
	packet = (struct tty_packet *)((unsigned int)wbuf | uncached);
	info->write_buffer = packet;
	info->read_buffer = read_buffer;
	packet->protocol = 0x210;
	packet->from = 'E';
	packet->to = 'H';
	packet->reserved = 0;
	packet->flags = 0;
	info->queue = QueueInit(256);
	return 1;
}
__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/sce/tty.c.0/rodata.s\"");
