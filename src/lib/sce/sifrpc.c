#include "../../../include/sifrpc.h"
#include "include/syscall.h"
#include "../../../include/eecdvd.h"
#include "../../../include/iopreset.h"
#include "../../../include/sifcmd.h"
#include "../../../include/thread.h"

/**
 * Common 28-byte start of every SIF RPC packet.
 * @behavior A SIF command header plus the bookkeeping that pairs a request
 * with its reply.
 */
struct packet {
	int header[4]; /**< SIF command header words. */
	unsigned int flags; /**< bit 0 in use, bit 2 reply wanted in the slot of the same index, bits 16..31 slot index. */
	int client; /**< address of this packet on the sending side. */
	int id; /**< request serial number. */
};

struct queue;
/**
 * Global state of the EE RPC layer: packet buffers and server queues.
 * @behavior Initialised by sceSifInitRpc and passed to the RPC command
 * handlers.
 */
struct packet_pool {
	int serial; /**< last request serial number. */
	char *packets; /**< uncached array of count 64-byte request packets. */
	int count; /**< number of request packets. */
	int pending_head, pending_tail; /**< pending_head and pending_tail: only zeroed by this file. */
	char *free; /**< uncached ring of 64-byte reply packets. */
	int free_count; /**< number of ring packets. */
	char *extra; /**< uncached reply packets addressed by slot index. */
	int extra_count; /**< number of indexed packets. */
	int next; /**< next ring position. */
	struct queue *queues; /**< first registered server queue. */
};

/**
 * Server registration that also holds the call being served.
 * @behavior One per registered function id; _request_call fills the per-call
 * fields.
 */
struct request {
	int id; /**< RPC server id. */
	void *func; /**< handler called as func(number, buffer, size). */
	void *buffer; /**< argument receive buffer. */
	int size; /**< argument bytes of the current call. */
	void *callback; /**< cancel callback, stored only. */
	void *cb_buffer; /**< cancel buffer, returned on bind. */
	int reserved; /**< not used by this file. */
	int client; /**< caller client structure, peer address. */
	int packet; /**< caller packet, peer address. */
	int number; /**< function number. */
	int recv; /**< caller result buffer, peer address. */
	int recv_size; /**< result bytes wanted. */
	int mode; /**< nonzero: answer with a SIF command; 0: answer by plain DMA. */
	int flags; /**< flags of the call packet. */
	struct request *link; /**< next server in the same queue. */
	struct request *next; /**< next pending request. */
	struct queue *queue; /**< owning queue. */
};

/**
 * Pending RPC calls served by one thread.
 * @behavior Holds the registered servers and a FIFO of servers with a call
 * waiting.
 */
struct queue {
	int thread; /**< thread id woken on a new call, negative for none. */
	int active; /**< nonzero while a request is being served. */
	struct request *servers; /**< first registered server. */
	struct request *head; /**< oldest pending request. */
	struct request *tail; /**< newest pending request. */
	struct queue *next; /**< next registered queue. */
};


struct end_packet;
struct bind_request;
struct call;
struct data_request;

#define DISABLE_AND_LOAD_HIGH(high, table) \
	DISABLE_AND_SET(high, "lui %0,%%hi(%1)", "i"(&(table)))
#define TABLE_BASE(base, high, table) \
	__asm__("addiu %0,%1,%%lo(%2)" : "=r"(base) : "r"(high), "i"(&(table)))
int _sceSifInitCheck __attribute__((section(".data"))) = 0;
char _packet_buffer[2048] __attribute__((section(".bss"))) = {0};
char _free_buffer[2048] __attribute__((section(".bss"))) = {0};
char _free_buffer2[2048] __attribute__((section(".bss"))) = {0};
struct packet_pool _data_table __attribute__((section(".bss"))) = {0};

/**
 * Starts the RPC layer on top of SIF commands.
 * @behavior Does nothing after the first call. Calls sceSifInitCmd, sets up 32
 * packets of each kind with the serial at 1, and registers handlers 0x80000008
 * (end), 0x80000009 (bind), 0x8000000a (call) and 0x8000000c (get data). If
 * SIF register 0x80000002 is 0, sends command 0x80000002, busy-waits for
 * software register 0 and sets that SIF register to 1.
 * @param mode ignored.
 * @hazard Blocks forever if the IOP does not answer the handshake. Interrupts
 * are enabled on return.
 */
void sceSifInitRpc(int mode)
{
	volatile struct packet_pool *pool;
	char *packets;
	register int active __asm__("$17");
	struct packet *init;
	register unsigned int mask __asm__("$2");
	unsigned int high;
	register unsigned int table __asm__("$8");
	register char *free __asm__("$3");
	register char *extra __asm__("$6");
	int count;
	register unsigned int cmd __asm__("$4");

	if (_sceSifInitCheck)
		return;
	_sceSifInitCheck = 1;
	sceSifInitCmd();
	__asm__("lui %0,%%hi(%1)" : "=r"(table) : "i"(&_data_table));
	DISABLE_AND_LOAD_HIGH(high, _packet_buffer);
	__asm__("lui %0,%%hi(_free_buffer)" : "=r"(free) : "r"(high));
	__asm__("addiu %0,%1,%%lo(%2)" : "=r"(packets) : "r"(high), "i"(&_packet_buffer), "r"(free));
	__asm__("lui %0,%%hi(_free_buffer2)" : "=r"(extra) : "r"(packets));
	__asm__("addiu %0,%1,%%lo(%2)" : "=r"(pool) : "r"(table), "i"(&_data_table), "r"(extra));
	__asm__("li %0,32" : "=r"(count) : "r"(pool));
	__asm__("lui %0,0x2000" : "=r"(mask) : "r"(count));
	__asm__("addiu %0,%0,%%lo(_free_buffer)" : "+r"(free) : "r"(mask));
	__asm__("addiu %0,%0,%%lo(_free_buffer2)" : "+r"(extra) : "r"(mask), "r"(free));
	free = (char *)((unsigned int)free | mask);
	extra = (char *)((unsigned int)extra | mask);
	__asm__ volatile("" : "+r"(free), "+r"(extra) : : "memory");
	pool->extra_count = count;
	__asm__ volatile("" : "+r"(mask) : : "memory");
	active = 1;
	__asm__("" : "+r"(active), "+r"(mask));
	mask = (unsigned int)packets | mask;
	__asm__ volatile("sw %0,%%lo(%1)(%2)" :: "r"(active), "i"(&_data_table), "r"(table) : "memory");
	cmd = 0x80000000;
	__asm__ volatile("" : "+r"(cmd) : : "memory");
	pool->extra = extra;
	pool->packets = (char *)mask;
	pool->free = free;
	pool->count = count;
	pool->pending_head = 0;
	pool->pending_tail = 0;
	pool->free_count = count;
	pool->next = 0;
	sceSifAddCmdHandler(cmd | 8, (void (*)(void *, void *))_request_end, (void *)pool);
	cmd = 0x80000000;
	__asm__("" : "+r"(cmd));
	sceSifAddCmdHandler(cmd | 0x9, (void (*)(void *, void *))_request_bind, (void *)pool);
	cmd = 0x80000000;
	__asm__("" : "+r"(cmd));
	sceSifAddCmdHandler(cmd | 0xa, (void (*)(void *, void *))_request_call, (void *)pool);
	cmd = 0x80000000;
	__asm__("" : "+r"(cmd));
	sceSifAddCmdHandler(cmd | 0xc, (void (*)(void *, void *))_request_rdata, (void *)pool);
	restoreInterrupts(1);
	if (sceSifGetReg(0x80000002))
		return;
	init = (struct packet *)(packets + 64);
	init->header[3] = active;
	sceSifSendCmd(0x80000002, init, 16, 0, 0, 0);
	while (!sceSifGetSreg(0))
		;
	sceSifSetReg(0x80000002, 1);
}

/**
 * Stops the RPC layer.
 * @behavior Calls sceSifExitCmd and clears the initialised flag so
 * sceSifInitRpc runs again.
 */
void sceSifExitRpc(void)
{
	sceSifExitCmd();
	_sceSifInitCheck = 0;
}

/**
 * Reserves a free request packet and stamps it with a new serial.
 * @behavior With interrupts disabled, takes the first packet whose in-use bit
 * is clear, sets its flags, id and own address, and increments the pool serial
 * (a result of 1 is skipped to 2 and yields id 1). Enables interrupts before
 * returning.
 * @param pool RPC state.
 * @return the packet, or null if all are in use.
 * @hazard Always enables interrupts, so callers MUST NOT rely on them staying
 * disabled.
 */
struct packet *_sceRpcGetPacket(struct packet_pool *pool)
{
	int i;
	char *cursor;

	disableInterrupts();
	cursor = pool->packets;
	for (i = 0; i < pool->count; i++, cursor += 64) {
		struct packet *packet = (struct packet *)cursor;

		if (!(packet->flags & 1)) {
			int id;

			packet->flags = (i << 16) | 5;
			if (++pool->serial == 1) {
				pool->serial++;
				id = 1;
			} else {
				id = pool->serial;
			}
			packet->id = id;
			packet->client = (int)packet;
			restoreInterrupts(1);
			return packet;
		}
	}
	restoreInterrupts(1);
	return 0;
}

/**
 * Returns a request packet to the pool.
 * @behavior Zeroes id and clears the in-use bit.
 * @param packet packet from _sceRpcGetPacket, not null.
 */
void _sceRpcFreePacket(struct packet *packet)
{
	packet->id = 0;
	packet->flags &= ~1U;
}

/**
 * Takes the next reply packet from the ring.
 * @behavior Advances the ring position. Nothing is reserved, so a packet is
 * reused after free_count further calls.
 * @param pool RPC state.
 * @return a 64-byte uncached packet.
 * @hazard Not interrupt safe; call with interrupts disabled or from a handler.
 */
void *_sceRpcGetFPacket(struct packet_pool *pool)
{
	int index = pool->next % pool->free_count;

	char *packet = pool->free + index * 64;

	pool->next = index + 1;
	return packet;
}

/**
 * Selects the reply packet matching a caller slot.
 * @behavior An index outside 0..extra_count-1 falls back to _sceRpcGetFPacket.
 * @param pool RPC state.
 * @param index slot index taken from the call packet flags.
 * @return a 64-byte uncached packet.
 */
void *_sceRpcGetFPacket2(struct packet_pool *pool, int index)
{
	if (index < 0 || index >= pool->extra_count)
		return _sceRpcGetFPacket(pool);
	return pool->extra + index * 64;
}

/**
 * Caller side handle of a bound RPC server.
 * @behavior Set up by sceSifBindRpc; server is nonzero once the bind has found
 * the service.
 */
struct rpc_client {
	struct packet *packet; /**< packet in flight, or null. */
	int id; /**< serial of that packet. */
	int sema; /**< semaphore of a blocking call, -1 when not blocking. */
	int mode; /**< not used by this file. */
	unsigned int command; /**< zeroed by sceSifBindRpc. */
	void *buffer; /**< argument buffer on the server side. */
	void *cb_buffer; /**< cancel buffer on the server side. */
	void (*end)(void *); /**< completion callback, may be null. */
	void *arg; /**< argument of end. */
	struct request *server; /**< server data address on the peer, 0 if not found. */
};

/**
 * Reply that completes a bind, call or data request.
 * @behavior Received by _request_end as command 0x80000008.
 */
struct end_packet {
	struct packet packet; /**< common packet start. */
	struct rpc_client *client; /**< client being completed. */
	unsigned int command; /**< request being answered: 0x80000009, 0x8000000a or 0x8000000c. */
	struct request *server; /**< bind only: server data address. */
	void *buffer; /**< bind only: server argument buffer. */
	void *cb_buffer; /**< bind only: server cancel buffer. */
};

/**
 * Command handler that completes an outstanding client request.
 * @behavior For a call, runs client->end(client->arg) if set. For a bind,
 * copies server, buffer and cb_buffer into the client. Then signals the client
 * semaphore if it is not negative, frees the request packet and clears
 * client->packet.
 * @param reply received reply packet.
 * @param pool RPC state, unused.
 * @hazard end runs in interrupt context and MUST NOT block.
 */
void _request_end(struct end_packet *reply, struct packet_pool *pool)
{
	struct rpc_client *client;
	register struct rpc_client *target __asm__("$4");
	struct request *server;
	void *buffer;

	switch (reply->command) {
	case 0x8000000a:
		target = reply->client;
		if (target->end)
			target->end(target->arg);
		break;
	case 0x80000009:
		server = reply->server;
		target = reply->client;
		target->server = server;
		__asm__ volatile("" ::: "memory");
		buffer = reply->buffer;
		__asm__("" : : "r"(buffer));
		target->buffer = buffer;
		target->cb_buffer = reply->cb_buffer;
		break;
	case 0x8000000c:
		break;
	}
	client = reply->client;
	if (client->sema >= 0)
		iSignalSema(client->sema);
	_sceRpcFreePacket(client->packet);
	client->packet = 0;
}

/**
 * Answer to a get-data request.
 * @behavior Sent back with the data block as command 0x80000008.
 */
struct data_reply {
	struct packet packet; /**< common packet start. */
	int client, id; /**< client: requester client structure; id: command being answered. */
};

/**
 * Request to copy a block from the peer.
 * @behavior Sent as command 0x8000000c.
 */
struct data_request {
	struct packet packet; /**< common packet start. */
	int client; /**< requester client structure. */
	void *src, *dst; /**< src: address on the serving side; dst: address on the requesting side. */
	int size; /**< bytes to copy. */
};

/**
 * Command handler that serves a get-data request from the peer.
 * @behavior Builds a ring reply and sends it with a DMA of size bytes from src
 * to dst. The send result is ignored.
 * @param request received request.
 * @param pool RPC state.
 * @hazard src is not written back from the data cache here.
 */
void _request_rdata(struct data_request *request, struct packet_pool *pool)
{
	struct data_reply *reply = _sceRpcGetFPacket(pool);
	int packet = request->packet.client;
	volatile struct data_request *transfer = request;
	int size;
	void *src, *dst;

	reply->client = request->client;
	reply->packet.client = packet;
	reply->id = 0x8000000c;
	size = transfer->size;
	src = transfer->src;
	dst = transfer->dst;
	isceSifSendCmd(0x80000008, reply, 64, src, dst, size);
}

/**
 * Parameter block for CreateSema.
 * @behavior Only max and initial are set by this file; the rest is left
 * uninitialised.
 */
struct rpc_sema {
	int count, max, initial, threads, attr, option; /**< count: current count; max: maximum count; initial: starting count; threads: waiting threads; attr and option: attributes. */
};


/**
 * Fetches a block of IOP memory into EE memory.
 * @behavior Sends command 0x8000000c. Unless mode bit 0 is set, waits on a
 * temporary semaphore until the reply arrives. No cache maintenance is done;
 * callers MUST make dst coherent.
 * @param client work structure that MUST stay valid until completion.
 * @param src IOP source address.
 * @param dst EE destination address.
 * @param size bytes to copy.
 * @param mode bit 0: return without waiting.
 * @return 0 on success, -1 no free packet, -2 send failed, -3 no semaphore.
 * @bug The -2 and -3 paths leave the packet reserved, and -2 also leaks the
 * semaphore of a blocking request.
 */
int sceSifGetOtherData(struct rpc_client *client, void *src, void *dst, int size, int mode)
{
	struct data_request *request;
	struct rpc_sema sema;
	register int async;

	request = (struct data_request *)_sceRpcGetPacket(&_data_table);
	if (!request)
		return -1;
	client->packet = &request->packet;
	async = mode & 1;
	client->id = request->packet.id;
	__asm__ volatile("" ::: "memory");
	request->src = src;
	request->dst = dst;
	request->size = size;
	request->packet.client = (int)request;
	request->client = (int)client;
	if (!async) {
		sema.max = 1;
		sema.initial = 0;
		client->sema = CreateSema((struct sema_params *)&sema);
		if (client->sema < 0)
			return -3;
		if (!sceSifSendCmd(0x8000000c, request, 64, 0, 0, 0))
			return -2;
		WaitSema(client->sema);
		DeleteSema(client->sema);
	} else {
		client->sema = -1;
		if (!sceSifSendCmd(0x8000000c, request, 64, 0, 0, 0))
			return -2;
	}
	return 0;
}

/**
 * Finds a registered server by id.
 * @behavior Searches every queue in registration order; no locking.
 * @param id RPC server id.
 * @param pool RPC state.
 * @return the first match, or null.
 */
struct request *_search_svdata(int id, struct packet_pool *pool)
{
	struct queue *queue;
	struct request *server;

	for (queue = pool->queues; queue; queue = queue->next)
		for (server = queue->servers; server; server = server->link)
			if (server->id == id)
				return server;
	return 0;
}

/**
 * Packet that asks for a server by id, also reused to build the reply.
 * @behavior Sent as command 0x80000009. In a reply the words line up with
 * end_packet, where id is the command answered.
 */
struct bind_request {
	struct packet packet; /**< common packet start. */
	int client; /**< requester client structure. */
	int id; /**< server id in a request, 0x80000009 in a reply. */
	struct request *server; /**< reply: server data address, 0 if unknown. */
	void *buffer; /**< reply: server argument buffer. */
	void *cb_buffer; /**< reply: server cancel buffer. */
};

/**
 * Command handler that answers a bind from the peer.
 * @behavior Looks up the id and sends a ring reply with the server and its
 * buffers, or zeros if unknown.
 * @param request received bind packet.
 * @param pool RPC state.
 */
void _request_bind(struct bind_request *request, struct packet_pool *pool)
{
	struct bind_request *reply = _sceRpcGetFPacket(pool);
	register struct request *found;
	struct request *server;
	int packet = request->packet.client;
	int client = request->client;

	reply->client = client;
	reply->packet.client = packet;
	reply->id = 0x80000009;
	found = _search_svdata(request->id, pool);
	__asm__("" : "=r"(server) : "0"(found));
	if (!server) {
		reply->server = 0;
		reply->buffer = 0;
		reply->cb_buffer = 0;
	} else {
		reply->server = server;
		__asm__ volatile("" ::: "memory");
		reply->buffer = server->buffer;
		reply->cb_buffer = server->cb_buffer;
	}
	isceSifSendCmd(0x80000008, reply, 64, 0, 0, 0);
}

/**
 * Connects a client handle to an IOP server.
 * @behavior Clears client->server and sends command 0x80000009. Unless mode
 * bit 0 is set, waits for the reply. An unknown id still returns 0, so callers
 * MUST test client->server and retry.
 * @param client handle to fill; MUST stay valid until completion.
 * @param id RPC server id.
 * @param mode bit 0: return without waiting.
 * @return 0 when sent, -1 no free packet, -2 send failed, -3 no semaphore.
 * @bug The -2 and -3 paths leave the packet reserved, and -2 also leaks the
 * semaphore of a blocking bind.
 */
int sceSifBindRpc(struct rpc_client *client, int id, int mode)
{
	struct bind_request *request;
	struct rpc_sema sema;

	client->command = 0;
	client->server = 0;
	request = (struct bind_request *)_sceRpcGetPacket(&_data_table);
	if (!request)
		return -1;
	client->packet = &request->packet;
	client->id = request->packet.id;
	request->id = id;
	request->packet.client = (int)request;
	request->client = (int)client;
	if (!(mode & 1)) {
		sema.max = 1;
		sema.initial = 0;
		client->sema = CreateSema((struct sema_params *)&sema);
		if (client->sema < 0)
			return -3;
		if (!sceSifSendCmd(0x80000009, request, 64, 0, 0, 0))
			return -2;
		WaitSema(client->sema);
		DeleteSema(client->sema);
	} else {
		client->sema = -1;
		if (!sceSifSendCmd(0x80000009, request, 64, 0, 0, 0))
			return -2;
	}
	return 0;
}

/**
 * Packet that invokes a function on a bound server.
 * @behavior Sent as command 0x8000000a, with the arguments copied by the same
 * send.
 */
struct call {
	struct packet packet; /**< common packet start. */
	int client; /**< caller client structure. */
	int number; /**< function number. */
	int size; /**< argument bytes. */
	int recv; /**< caller result buffer. */
	int recv_size; /**< result bytes wanted. */
	int mode; /**< nonzero: caller wants a completion command. */
	struct request *server; /**< server data address on the serving side. */
};

/**
 * Command handler that queues a call from the peer.
 * @behavior Appends the server to its queue, copies the call fields into it
 * and wakes the queue thread if it is idle.
 * @param call received call packet.
 * @param pool RPC state, unused.
 * @hazard call->server is trusted without a check, and server->next is not
 * cleared on append.
 */
void _request_call(struct call *call, struct packet_pool *pool)
{
	struct request *server = call->server;
	struct queue *queue = server->queue;

	if (!queue->head)
		queue->head = server;
	else
		queue->tail->next = server;
	queue->tail = server;
	__asm__ volatile("" ::: "memory");
	{
		int packet = call->packet.client;
		int client = call->client;

		server->packet = packet;
		server->client = client;
	}
	server->number = call->number;
	server->size = call->size;
	server->recv = call->recv;
	server->recv_size = call->recv_size;
	server->mode = call->mode;
	server->flags = call->packet.flags;
	if (queue->thread >= 0 && !queue->active)
		iWakeupThread(queue->thread);
}

/**
 * Calls a function of a bound IOP server.
 * @behavior Sends the arguments and command 0x8000000a. With mode bit 0 clear,
 * waits on a temporary semaphore. With it set, returns at once; if end is also
 * null the server answers by DMA over the request packet, which frees it
 * without a completion command.
 * @param client bound handle; client->server MUST be nonzero.
 * @param number function number.
 * @param mode bit 0: do not wait; bit 1: skip the cache write back of send and
 * recv.
 * @param send argument buffer.
 * @param size argument bytes.
 * @param recv result buffer.
 * @param recv_size result bytes wanted.
 * @param end completion callback run in interrupt context, or null.
 * @param arg argument of end.
 * @return 0 when sent or done, -1 no free packet, -2 send failed, -3 no
 * semaphore.
 * @bug The -2 and -3 paths leave the packet reserved, and -2 also leaks the
 * semaphore of a blocking call.
 */
int sceSifCallRpc(struct rpc_client *client, int number, int mode, void *send, int size,
		  void *recv, int recv_size, void (*end)(void *), void *arg)
{
	struct call *call = (struct call *)_sceRpcGetPacket(&_data_table);
	struct rpc_sema sema;
	register int skip;
	register int id __asm__("$3");
	register void *argument;

	if (!call)
		return -1;
	argument = arg;
	skip = mode & 2;
	id = call->packet.id;
	client->arg = argument;
	client->packet = &call->packet;
	__asm__ volatile("" ::: "memory");
	client->id = id;
	client->end = end;
	__asm__ volatile("" : "+r"(skip) : : "memory");
	call->number = number;
	call->size = size;
	call->recv = (int)recv;
	call->recv_size = recv_size;
	call->packet.client = (int)call;
	__asm__ volatile("" ::: "memory");
	call->client = (int)client;
	call->server = client->server;
	if (!skip) {
		if (size > 0)
			sceSifWriteBackDCache(send, size);
		if (recv_size > 0 && send != recv)
			sceSifWriteBackDCache(recv, recv_size);
	}
	if (mode & 1) {
		if (!end)
			call->mode = 0;
		else
			call->mode = 1;
		client->sema = -1;
		if (!sceSifSendCmd(0x8000000a, call, 64, send, client->buffer, size))
			return -2;
	} else {
		sema.max = 1;
		sema.initial = 0;
		client->sema = CreateSema((struct sema_params *)&sema);
		if (client->sema < 0)
			return -3;
		call->mode = 1;
		/* Load the destination after setting the packet and payload arguments. */
		__asm__ volatile(".macro lw dst,addr\n.purgem lw\n"
			".macro daddu a,b,c\n.purgem daddu\ndaddu \\a,\\b,\\c\n"
			".macro daddu d,e,f\n.purgem daddu\ndaddu \\d,\\e,\\f\n"
			"lw \\dst,\\addr\n.endm\n.endm\n.endm" ::: "memory");
		if (!sceSifSendCmd(0x8000000a, call, 64, send, client->buffer, size))
			return -2;
		WaitSema(client->sema);
		DeleteSema(client->sema);
	}
	return 0;
}

/**
 * Tests whether the last request of a client is still pending.
 * @behavior Busy means the packet is set, still carries the same serial and is
 * in use.
 * @param client handle to test.
 * @return 1 while pending, otherwise 0.
 */
int sceSifCheckStatRpc(struct rpc_client *client)
{
	struct packet *packet = client->packet;

	if (!packet || client->id != packet->id || !(packet->flags & 1))
		return 0;
	return 1;
}

/* Reload the link only on the taken branch and pad the short R5900 loop. */
#define FIND_TAIL(node, offset) \
	__asm__ volatile(".set noreorder\n\t.align 3\n\t1:\n\tlw $2," #offset "(%0)\n\t" \
		"nop\n\tnop\n\tnop\n\tnop\n\tbnezl $2,1b\n\tlw %0," #offset "(%0)\n\t.set reorder" \
		: "+r"(node) : : "$2", "memory")

/**
 * Initialises a server queue and registers it.
 * @behavior With interrupts disabled, empties the queue and appends it to the
 * global list, then enables interrupts.
 * @param queue caller-owned storage that MUST stay valid while registered and
 * MUST NOT already be listed.
 * @param thread thread woken on new calls, negative for none.
 */
void sceSifSetRpcQueue(struct queue *queue, int thread)
{
	register struct queue *last;
	register int high;
	register struct packet_pool *pool;

	DISABLE_AND_LOAD_HIGH(high, _data_table);
	queue->thread = thread;
	__asm__ volatile("" ::: "memory");
	TABLE_BASE(pool, high, _data_table);
	queue->active = 0;
	last = pool->queues;
	queue->servers = 0;
	queue->head = 0;
	queue->tail = 0;
	queue->next = 0;
	if (!last)
		pool->queues = queue;
	else {
		FIND_TAIL(last, 20);
		last->next = queue;
	}
	restoreInterrupts(1);
}

/**
 * Publishes a function server on a queue.
 * @behavior With interrupts disabled, fills the registration and appends it to
 * the server list, then enables interrupts.
 * @param server caller-owned storage that MUST stay valid while registered.
 * @param id RPC server id.
 * @param func handler called as func(number, buffer, size); its return is the
 * result buffer.
 * @param buffer argument receive buffer, large enough for any call.
 * @param callback cancel callback, may be null.
 * @param cb_buffer cancel buffer, may be null.
 * @param queue queue set up by sceSifSetRpcQueue.
 */
void sceSifRegisterRpc(struct request *server, int id, void *func, void *buffer,
		       void *callback, void *cb_buffer, struct queue *queue)
{
	register struct request *last;
	register struct request *head;

	disableInterrupts();
	server->next = 0;
	server->link = 0;
	server->id = id;
	head = queue->servers;
	server->func = func;
	server->buffer = buffer;
	server->callback = callback;
	server->cb_buffer = cb_buffer;
	server->queue = queue;
	if (!head)
		queue->servers = server;
	else {
		last = head;
		if (last->link) {
			last = *(struct request *volatile *)&last->link;
			FIND_TAIL(last, 56);
		}
		last->link = server;
	}
	restoreInterrupts(1);
}

/**
 * Unlinks a server from a queue.
 * @behavior Runs with interrupts disabled. Pending calls are not removed.
 * @param server server to remove.
 * @param queue queue that lists it.
 * @return server if it was first, its predecessor if later, or null if not
 * found.
 * @bug The return value is not always the removed server.
 */
struct request *sceSifRemoveRpc(struct request *server, struct queue *queue)
{
	struct request *entry;

	disableInterrupts();
	entry = queue->servers;
	if (entry == server)
		queue->servers = entry->link;
	else {
		while (entry) {
			if (entry->link == server) {
				entry->link = server->link;
				break;
			}
			entry = entry->link;
		}
	}
	restoreInterrupts(1);
	return entry;
}

/**
 * Unlinks a queue from the global list.
 * @behavior Runs with interrupts disabled.
 * @param queue queue to remove.
 * @return queue if it was first, its predecessor if later, or null if not
 * found.
 * @bug The return value is not always the removed queue.
 */
struct queue *sceSifRemoveRpcQueue(struct queue *queue)
{
	struct queue *entry;
	register int high;
	register struct packet_pool *pool;

	DISABLE_AND_LOAD_HIGH(high, _data_table);
	TABLE_BASE(pool, high, _data_table);
	entry = pool->queues;
	if (entry == queue)
		pool->queues = entry->next;
	else {
		while (entry) {
			if (entry->next == queue) {
				entry->next = queue->next;
				break;
			}
			entry = entry->next;
		}
	}
	restoreInterrupts(1);
	return entry;
}

/**
 * Takes the oldest pending call off a queue.
 * @behavior With interrupts disabled, sets queue->active to whether a call was
 * taken, then enables interrupts.
 * @param queue queue to poll.
 * @return the server holding the call, or null.
 */
struct request *sceSifGetNextRequest(struct queue *queue)
{
	struct request *request;

	disableInterrupts();
	request = queue->head;
	if (!request)
		queue->active = 0;
	else {
		queue->head = request->next;
		queue->active = 1;
	}
	restoreInterrupts(1);
	return request;
}

/**
 * SIF DMA descriptor used to return results.
 * @behavior Passed to sceSifSetDma.
 */
struct dma_transfer {
	void *source; /**< EE source address. */
	int destination; /**< IOP destination address. */
	int size; /**< length in bytes. */
	int flags; /**< transfer attribute bits. */
};


/**
 * Runs one queued call and returns its result to the caller.
 * @behavior Calls func; a null return sends no result bytes. Writes back the
 * argument and result ranges. If the call mode is nonzero, sends command
 * 0x80000008 until accepted; otherwise DMAs the result and a zeroed packet to
 * the caller, retrying with a busy delay.
 * @param request server returned by sceSifGetNextRequest.
 * @hazard Spins forever if the transfer is never accepted. Interrupts are
 * enabled on return.
 */
void sceSifExecRequest(struct request *request)
{
	struct end_packet *reply;
	struct request *server = request;
	int count;
	register void *result __asm__("$19");
	register int length __asm__("$20") = 0;
	volatile struct dma_transfer dma[2];
	unsigned int flags;
	int id;
	unsigned int table;
	struct packet_pool *pool;
	int indexed;

	result = ((void *(*)(int, void *, int))server->func)(server->number, server->buffer, server->size);
	if (result)
		length = server->recv_size;
	if (server->size > 0)
		sceSifWriteBackDCache(server->buffer, server->size);
	if (length > 0)
		sceSifWriteBackDCache(result, length);
	flags = server->flags;
	__asm__ volatile("lui %0,%%hi(%1)" : "=r"(table) : "i"(&_data_table), "r"(flags));
	DISABLE_AND_SET(indexed, "andi %0,%1,4", "r"(flags));
	if (indexed) {
		TABLE_BASE(pool, table, _data_table);
		reply = _sceRpcGetFPacket2(pool, flags >> 16);
	} else {
		TABLE_BASE(pool, table, _data_table);
		reply = _sceRpcGetFPacket(pool);
	}
	restoreInterrupts(1);
	{
		int client;
		unsigned int command = 0x80000000;

		client = server->client;

		reply->command = command | 10;
		reply->client = (struct rpc_client *)client;
	}
	if (server->mode) {
		while (!sceSifSendCmd(0x80000008, reply, 64, result, (void *)server->recv, length))
			;
		return;
	}
	reply->packet.id = 0;
	count = 0;
	reply->packet.flags = 0;
	if (length > 0) {
		dma[0].source = result;
		dma[0].destination = server->recv;
		dma[0].size = length;
		dma[0].flags = 0;
		count = 1;
	}
	dma[count].source = reply;
	dma[count].destination = server->packet;
	dma[count].size = 64;
	dma[count].flags = 0;
	count++;
	do {
		id = sceSifSetDma((struct dma_transfer *)dma, count);
		if (!id) {
			int delay;
			int stop;

			/* Only taken retries update the counter and the DMA argument. */
			__asm__ volatile("lui %0,0x10\n"
				".macro bne n,limit,loop\n.purgem bne\nbnel \\n,\\limit,\\loop\n.endm\n"
				".macro beq result,z,retry\n.purgem beq\nbeql \\result,\\z,\\retry\n.endm"
				: "=r"(delay) : "r"(id));
			stop = -1;
			__asm__("" : "+r"(delay), "+r"(stop));
			delay--;
			__asm__("" : "+r"(delay));
			do {
				if (delay == stop)
					break;
				delay--;
			} while (1);
		}
	} while (!id);
}

/**
 * Server thread main loop.
 * @behavior Serves every pending call, then calls SleepThread until
 * _request_call wakes it. Never returns.
 * @param queue queue registered with the calling thread id.
 */
void sceSifRpcLoop(struct queue *queue)
{
	struct request *request;

	for (;;) {
		while ((request = sceSifGetNextRequest(queue)) != 0)
			sceSifExecRequest(request);
		SleepThread();
	}
}
