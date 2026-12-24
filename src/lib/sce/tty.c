#include "../../../include/tty.h"
#include "../../../include/kprintf.h"
/**
 * Ring buffer of bytes received from the host terminal.
 * @behavior Holds up to size bytes in data. read and write wrap to the start
 *   of data after size bytes. Neither side checks for full or empty.
 */
struct queue {
	/** Ring capacity in bytes. */
	int size;
	/** Bytes stored and not yet read. */
	int count;
	/** Next byte to take. */
	unsigned char *read;
	/** Next free position to store into. */
	unsigned char *write;
	/** Backing storage. */
	unsigned char data[256];
};

static struct queue q __attribute__((section(".bss"))) = {0};
unsigned char tinfo[48] __attribute__((section(".bss"))) = {0};
unsigned char wbuf[320] __attribute__((section(".bss"))) = {0};
unsigned char rbuf[320] __attribute__((section(".bss"))) = {0};

/**
 * Resets the single terminal receive queue.
 * @behavior Empties the one static queue and points both cursors at its start.
 *   Every call returns the same object.
 * @param size ring capacity in bytes; MUST be from 1 to 256
 * @return the static queue
 */
struct queue *QueueInit(int size)
{
	q.size = size;
	q.count = 0;
	q.read = q.write = q.data;
	return &q;
}

/**
 * Commits the byte just stored at the write cursor.
 * @behavior Increments the count and advances write, wrapping at size. Does
 *   not check for a full ring, so unread bytes can be overwritten.
 * @param queue ring to update; the caller MUST have stored the byte first
 */
void QueuePeekWriteDone(struct queue *queue)
{
	queue->count++;
	if (++queue->write == queue->data + queue->size)
		queue->write = queue->data;
}

/**
 * Releases the byte just taken at the read cursor.
 * @behavior Decrements the count and advances read, wrapping at size. Does not
 *   check for an empty ring.
 * @param queue ring to update; it SHOULD hold at least one byte
 */
void QueuePeekReadDone(struct queue *queue)
{
	queue->count--;
	if (++queue->read == queue->data + queue->size)
		queue->read = queue->data;
}

/**
 * State of the DECI2 terminal channel, overlaid on the tinfo storage.
 * @behavior Written by sceTtyInit, the channel users and the DECI2 event
 *   handler.
 */
struct tty_info {
	/** DECI2 socket from sceDeci2Open, negative on failure. */
	int handle;
	/**
	 * [0] bytes left to send, [1] bytes received of the current packet, [2]
	 * nonzero while a send is busy.
	 */
	volatile int state[3];
	/** Uncached cursor into the outgoing packet. */
	void *write_buffer;
	/** Uncached buffer that receives incoming packets. */
	void *read_buffer;
	/** Ring of received text. */
	struct queue *queue;
};

/**
 * The 12 byte header of a DECI2 terminal packet; the text follows it.
 * @behavior size counts the header and the text.
 */
struct tty_packet {
	/** Total packet length in bytes, a zero word, and the DECI2 protocol 0x210. */
	unsigned short size, reserved, protocol;
	/** DECI2 node ids, 'E' for the EE and 'H' for the host. */
	char from, to;
	/** Set to 0 at init. */
	int flags;
};

#include "include/syscall.h"


/* Save the packet register in the dispatch branch delay slot. */
__asm__(".macro tty_save\n.macro sd reg,slot\n.purgem sd\n"
	".ifc \\reg,$18\n"
	".macro beq event,id,target\n.purgem beq\nbeq \\event,\\id,\\target\n"
	"sd \\reg,\\slot\n.endm\n"
	".else\nsd \\reg,\\slot\ntty_save\n.endif\n.endm\n.endm\ntty_save");

/**
 * Services DECI2 events of the terminal channel.
 * @behavior Events 1 and 2 receive param bytes over SIF into the read buffer;
 *   with param 0 the packet is complete and its payload past the header moves to
 *   the queue. Event 3 sends the next part of the write buffer and clears the
 *   busy flag on error. Event 4 clears the busy flag and reports unsent bytes.
 *   Other events are ignored. Errors print through kprintf.
 * @hazard An oversized packet only prints a warning and is still received,
 *   past the end of the 320 byte read buffer. A negative receive result is still
 *   added to the received count.
 * @param event DECI2 event code
 * @param param byte count of the incoming data for events 1 and 2
 * @param arg the struct tty_info registered at open
 * @note Inline assembly remains: it places a register save in a branch delay
 *   slot and reuses the size register, which plain C did not reproduce.
 */
void sceTtyHandler(int event, int param, void *arg)
{
	struct tty_info *info = arg;
	int amount = param;
	struct tty_packet *packet;
	register int i __asm__("$16");
	int sent;

	__asm__("" : "+r"(info));

	switch (event) {
	case 1:
	case 2:
		if (amount) {
			if ((unsigned int)(info->state[1] + amount) > sizeof(rbuf))
				kprintf("TTY: packet size larger than expect\n");
			{
				int offset = info->state[1];
				char *buffer = info->read_buffer;

				amount = sceDeci2ExRecv(info->handle, buffer + offset, amount);
			}
			if (amount < 0)
				kprintf("TTY: receive error");
			info->state[1] += amount;
		} else {
			packet = info->read_buffer;
			for (i = 12; i < packet->size; i++) {
				struct queue *queue = info->queue;
				register unsigned char *source __asm__("$3");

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
			kprintf("TTY: send err %d\n", sent);
			info->state[2] = 0;
		} else {
			info->write_buffer = (char *)info->write_buffer + sent;
			info->state[0] -= sent;
		}
		break;
	case 4:
		if (info->state[0])
			kprintf("TTY: err ti->wlen=%08x\n", info->state[0]);
		info->state[2] = 0;
		break;
	}
}

__asm__(".purgem tty_save");

/* The US 2.0 program keeps the mantissa format of printfloat behind these strings. */
#ifdef VERSION_US_2_0
const char ttyPad[8] __attribute__((section(".rodata"), aligned(8))) = "";
const char mantissa[8] __attribute__((section(".rodata"), aligned(8))) = "0.%d";
#endif

/**
 * Sends text to the host terminal and waits until it has gone out.
 * @behavior Copies data into the uncached write packet, adding a carriage
 *   return before each newline, and stops once the text reaches 256 bytes.
 *   Requests a DECI2 send to the host with interrupts disabled, then polls until
 *   the handler clears the busy flag. Interrupts are enabled on the way out,
 *   even if the caller had them disabled.
 * @note sceTtyInit MUST have succeeded first.
 * @param data bytes to send; need not be terminated
 * @param len number of bytes in data; MUST NOT be negative
 * @return bytes of data consumed, which may be fewer than len, or -1 if a send
 *   is already busy or the request fails
 * @note The interrupt disable sequence needs di, sync.p and mfc0. The other
 *   assembly fixes the address halves and the registers, which plain C did not
 *   reproduce.
 */
int sceTtyWrite(const char *data, int len)
{
	struct tty_info *info;
	const char *buf = data;
	unsigned int high;
	register struct tty_info *first __asm__("$2");
	struct tty_info *shared;
	int busy;
	register unsigned int mask __asm__("$2");
	register struct tty_packet *write __asm__("$3");
	struct tty_packet *packet;
	char *out;
	int consumed = 0;
	int length;
	int nl;
	int cr;
	register int end __asm__("$11");
	int total;
	int size = len;
	int dest;
	int handle;

	__asm__("lui %0,%%hi(tinfo)" : "=r"(first));
	high = (unsigned int)first;
	__asm__("addiu %0,%1,%%lo(tinfo)" : "=r"(first) : "r"(first));
	length = 0;
	busy = first->state[2];
	if (busy)
		return -1;
	DISABLE_AND_SET(mask, "lui %0,%1", "i"(0x2000));
	write = (struct tty_packet *)wbuf;
	__asm__("addiu %0,%1,%%lo(tinfo)" : "=r"(shared) : "r"(high), "r"(write));
	__asm__("or %0,%0,%1" : "+r"(write) : "r"(mask), "r"(shared));
	__asm__("li %0,-1" : "=r"(end) : "r"(write));
	mask = 1;
	__asm__("" : "+r"(end), "+r"(mask), "+r"(write));
	packet = write;
	__asm__("" : "+r"(packet));
	shared->state[2] = mask;
	__asm__ volatile("addiu %0,%1,12" : "=r"(out) : "r"(packet) : "memory");
	shared->write_buffer = write;
	__asm__ volatile("" ::: "memory");
	nl = 10;
	cr = 13;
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
	__asm__("" : "+r"(length));
	total = length + 12;
	info->state[0] = total;
	busy = info->state[0];
	dest = packet->to;
	__asm__("lw %0,%%lo(tinfo)(%1)" : "=r"(handle) : "r"(high), "r"(dest) : "memory");
	packet->size = busy;
	if (ttySceDeci2ReqSend(handle, dest) < 0) {
		info->state[2] = 0;
		restoreInterrupts(1);
		return -1;
	}
	while (info->state[2]) {
		__asm__("lw %0,%%lo(tinfo)(%1)" : "=r"(handle) : "r"(high) : "memory");
		__asm__ volatile("" : "+r"(handle));
		__asm__ volatile("nop");
		ttySceDeci2Poll(handle);
	}
	restoreInterrupts(1);
	return consumed;
}

/**
 * Reads one line of input from the host terminal.
 * @behavior Busy waits for each byte to arrive in the queue and stops after a
 *   newline or carriage return, which is kept, or after size bytes. Adds no
 *   terminator. There is no timeout.
 * @note sceTtyInit MUST have succeeded and DECI2 events MUST keep being
 *   delivered.
 * @param buf destination of at least size bytes
 * @param size most bytes to read; zero or less reads nothing
 * @return number of bytes stored
 * @note A pinned queue register and a compiler barrier remain so that the
 *   queue is loaded again after the wait, in the order of the program.
 */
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


/**
 * Opens the DECI2 terminal channel.
 * @behavior Flushes the data cache, opens protocol 0x210 with sceTtyHandler,
 *   clears the channel state, points the buffers at uncached memory, prepares
 *   the header of the outgoing packet from the EE to the host and resets the 256
 *   byte queue.
 * @return 1 on success, 0 if the channel cannot be opened
 */
int sceTtyInit(void)
{
	struct tty_info *info = (struct tty_info *)tinfo;
	struct tty_packet *packet;

	FlushCache(0);
	info->handle = sceDeci2Open(0x210, info, sceTtyHandler);
	if (*(volatile int *)&info->handle < 0)
		return 0;
	info->state[2] = 0;
	info->state[0] = 0;
	info->state[1] = 0;
	/* The IOP reads both buffers through their uncached addresses. */
	info->read_buffer = (void *)((unsigned int)rbuf | 0x20000000);
	packet = (struct tty_packet *)((unsigned int)wbuf | 0x20000000);
	info->write_buffer = packet;
	packet->protocol = 0x210;
	packet->from = 'E';
	packet->to = 'H';
	packet->reserved = 0;
	packet->flags = 0;
	info->queue = QueueInit(256);
	return 1;
}
