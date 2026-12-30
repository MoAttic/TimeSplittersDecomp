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

/** The channel state in its storage. */
#define TTY_INFO ((struct tty_info *)tinfo)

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
 */
void sceTtyHandler(int event, int param, void *arg)
{
	struct tty_info *info = arg;
	struct tty_packet *packet;
	int sent;
	int used;

	switch (event) {
	case 1:
	case 2:
		if (param) {
			if ((unsigned int)(info->state[1] + param) > sizeof(rbuf))
				kprintf("TTY: packet size larger than expect\n");
			used = info->state[1];
			param = sceDeci2ExRecv(info->handle, (char *)info->read_buffer + used, param);
			if (param < 0)
				kprintf("TTY: receive error");
			info->state[1] += param;
		} else {
			packet = info->read_buffer;
			for (param = 12; param < packet->size; param++) {
				*info->queue->write = ((unsigned char *)info->read_buffer)[param];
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

/**
 * Tells whether a send to the host terminal is still under way.
 * @behavior Reads the busy flag, which the DECI2 handler clears once the text has gone out.
 * @return 1 while the send is busy, else 0
 */
static inline int sendPending(void)
{
	if (!TTY_INFO->state[2])
		return 0;
	return 1;
}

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
 */
int sceTtyWrite(const char *data, int len)
{
	struct tty_packet *packet;
	char *out;
	int consumed = 0;
	int length = 0;

	if (TTY_INFO->state[2])
		return -1;
	disableInterrupts();
	TTY_INFO->state[2] = 1;
	TTY_INFO->write_buffer = (void *)((unsigned int)wbuf | 0x20000000);
	packet = TTY_INFO->write_buffer;
	out = (char *)packet + sizeof(struct tty_packet);
	while (len--) {
		if (*data == '\n') {
			*out++ = '\r';
			if (++length >= 256)
				break;
		}
		*out++ = *data++;
		consumed++;
		if (++length >= 256)
			break;
	}
	TTY_INFO->state[0] = length + sizeof(struct tty_packet);
	packet->size = TTY_INFO->state[0];
	if (sceDeci2ReqSend(*(volatile int *)&TTY_INFO->handle, packet->to) < 0) {
		TTY_INFO->state[2] = 0;
		restoreInterrupts(1);
		return -1;
	}
	while (sendPending())
		sceDeci2Poll(*(volatile int *)&TTY_INFO->handle);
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
 */
int sceTtyRead(void *buf, int size)
{
	char *buffer = buf;
	int i;

	for (i = 0; i < size; i++) {
		while (!*(volatile int *)&TTY_INFO->queue->count)
			;
		buffer[i] = *TTY_INFO->queue->read;
		QueuePeekReadDone(TTY_INFO->queue);
		if (buffer[i] == '\n' || buffer[i] == '\r')
			return i + 1;
	}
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
