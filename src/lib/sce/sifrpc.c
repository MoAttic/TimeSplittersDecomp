#include "../../../include/sifrpc.h"
#include "include/syscall.h"

struct packet {
	int header[4];
	unsigned int flags;
	int client;
	int id;
};

struct queue;
struct packet_pool {
	int serial;
	char *packets;
	int count;
	int reserved[2];
	char *free;
	int free_count;
	char *extra;
	int extra_count;
	int next;
	struct queue *queues;
};

struct request {
	int id;
	void *func;
	void *buffer;
	int size;
	void *callback;
	void *cb_buffer;
	int reserved;
	int client;
	int packet;
	int number;
	int recv;
	int recv_size;
	int mode;
	int flags;
	struct request *link;
	struct request *next;
	struct queue *queue;
};

struct queue {
	int thread;
	int active;
	struct request *servers;
	struct request *head;
	struct request *tail;
	struct queue *next;
};

extern int _sceSifInitCheck __attribute__((section(".data")));
extern void sceSifExitCmd(void);
extern struct request *sceSifGetNextRequest(struct queue *queue);
extern void sceSifExecRequest(struct request *request);
extern int SleepThread(void);

extern int sceSifSendCmd(int id, void *packet, int size, void *src, void *dst, int len);
#if defined(VERSION_EU)
#define rpcTable _data_table__01fecb80
#define rpcPackets _packet_buffer__01feb380
#elif defined(VERSION_US_1_1)
#define rpcTable _data_table__01fe8900
#define rpcPackets _packet_buffer__01fe7100
#else
#define rpcTable _data_table__01ff0100
#define rpcPackets _packet_buffer__01fee900
#endif
extern struct packet_pool rpcTable;

extern char rpcPackets[], _free_buffer[], _free_buffer2[];
extern void sceSifInitCmd(void);
extern int sceSifGetReg(int reg);
extern void sceSifSetReg(int reg, int value);
extern int sceSifGetSreg(int index);
extern void sceSifAddCmdHandler(int id, void (*func)(void *, void *), void *arg);
struct end_packet;
struct bind_request;
struct call;
struct data_request;
extern void _request_end(struct end_packet *, struct packet_pool *);
extern void _request_bind(struct bind_request *, struct packet_pool *);
extern void _request_call(struct call *, struct packet_pool *);
extern void _request_rdata(struct data_request *, struct packet_pool *);

#define DISABLE_AND_LOAD_HIGH(high, table) \
	DISABLE_AND_SET(high, "lui %0,%%hi(%1)", "i"(&(table)))
#define TABLE_BASE(base, high, table) \
	__asm__("addiu %0,%1,%%lo(%2)" : "=r"(base) : "r"(high), "i"(&(table)))

void sceSifInitRpc(int mode)
{
	register volatile struct packet_pool *pool __asm__("$16");
	register char *packets __asm__("$18");
	register int active __asm__("$17");
	struct packet *init;
	register unsigned int mask __asm__("$2");
	register unsigned int high __asm__("$2");
	register unsigned int table __asm__("$8");
	register char *free __asm__("$3");
	register char *extra __asm__("$6");
	register int count __asm__("$7");
	register unsigned int cmd __asm__("$4");

	if (_sceSifInitCheck)
		return;
	_sceSifInitCheck = 1;
	sceSifInitCmd();
	__asm__("lui %0,%%hi(%1)" : "=r"(table) : "i"(&rpcTable));
	DISABLE_AND_LOAD_HIGH(high, rpcPackets);
	__asm__("lui %0,%%hi(_free_buffer)" : "=r"(free) : "r"(high));
	__asm__("addiu %0,%1,%%lo(%2)" : "=r"(packets) : "r"(high), "i"(&rpcPackets), "r"(free));
	__asm__("lui %0,%%hi(_free_buffer2)" : "=r"(extra) : "r"(packets));
	__asm__("addiu %0,%1,%%lo(%2)" : "=r"(pool) : "r"(table), "i"(&rpcTable), "r"(extra));
	__asm__("li %0,32" : "=r"(count) : "r"(pool));
	__asm__("lui %0,0x2000" : "=r"(mask) : "r"(count));
	__asm__("" : "+r"(mask), "+r"(pool), "+r"(count));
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
	__asm__("" : "+r"(mask), "+r"(active));
	__asm__ volatile("sw %0,%%lo(%1)(%2)" :: "r"(active), "i"(&rpcTable), "r"(table) : "memory");
	cmd = 0x80000000;
	__asm__ volatile("" : "+r"(cmd) : : "memory");
	pool->extra = extra;
	pool->packets = (char *)mask;
	pool->free = free;
	pool->count = count;
	pool->reserved[0] = 0;
	pool->reserved[1] = 0;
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
	return sceSifSetReg(0x80000002, 1);
}

void sceSifExitRpc(void)
{
	sceSifExitCmd();
	_sceSifInitCheck = 0;
}

struct packet *_sceRpcGetPacket(struct packet_pool *pool)
{
	int i;
	register int count __asm__("$2");
	char *cursor;

	disableInterrupts();
	count = pool->count;
	__asm__("" : "+r"(count));
	cursor = pool->packets;
	i = 0;
	if (count > 0) {
		register int limit __asm__("$6") = count;

		__asm__("" : "+r"(limit));
		do {
			struct packet *packet = (struct packet *)cursor;

			if (!(packet->flags & 1)) {
				int id;
				register int serial __asm__("$2");

				packet->flags = (i << 16) | 5;
				serial = pool->serial;
				__asm__("" : "+r"(serial));
				id = serial + 1;
				pool->serial = id;
				/* The first packet keeps ID 1 while the pool skips ID 2. */
				if (id == 1) {
					pool->serial = serial + 2;
					__asm__("li %0,1" : "=r"(id));
				}
				packet->id = id;
				packet->client = (int)packet;
				restoreInterrupts(1);
				return packet;
			}
			cursor += 64;
		} while (++i < limit);
	}
	restoreInterrupts(1);
	return 0;
}

void _sceRpcFreePacket(struct packet *packet)
{
	packet->id = 0;
	packet->flags &= ~1U;
}

void *_sceRpcGetFPacket(struct packet_pool *pool)
{
	int index = pool->next % pool->free_count;

	char *packet = pool->free + index * 64;

	pool->next = index + 1;
	return packet;
}

void *_sceRpcGetFPacket2(struct packet_pool *pool, int index)
{
	if (index < 0 || index >= pool->extra_count)
		return _sceRpcGetFPacket(pool);
	return pool->extra + index * 64;
}

struct rpc_client {
	struct packet *packet;
	int id;
	int sema;
	int mode;
	unsigned int command;
	void *buffer;
	void *cb_buffer;
	void (*end)(void *);
	void *arg;
	struct request *server;
};

struct end_packet {
	struct packet packet;
	struct rpc_client *client;
	unsigned int command;
	struct request *server;
	void *buffer;
	void *cb_buffer;
};

extern int iSignalSema(int id);

void _request_end(struct end_packet *reply, struct packet_pool *pool)
{
	struct rpc_client *client;
	register struct rpc_client *target __asm__("$4");
	struct request *server;
	void *buffer;

	switch (reply->command) {
	case 0x8000000a:
		target = reply->client;
		__asm__("" : "+r"(target));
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

struct data_reply {
	struct packet packet;
	int client, id;
};

struct data_request {
	struct packet packet;
	int client;
	void *src, *dst;
	int size;
};

extern int isceSifSendCmd(int id, void *packet, int size, void *src, void *dst, int len);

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

struct rpc_sema {
	int count, max, initial, threads, attr, option;
};

extern int CreateSema(struct rpc_sema *sema);
extern int WaitSema(int id);
extern int DeleteSema(int id);

int sceSifGetOtherData(struct rpc_client *client, void *src, void *dst, int size, int mode)
{
	struct data_request *request;
	struct rpc_sema sema;
	register int async __asm__("$3");

	request = (struct data_request *)_sceRpcGetPacket(&rpcTable);
	if (!request)
		return -1;
	client->packet = &request->packet;
	async = mode & 1;
	__asm__("" : "+r"(async));
	client->id = request->packet.id;
	__asm__ volatile("" ::: "memory");
	request->src = src;
	request->dst = dst;
	request->size = size;
	request->packet.client = (int)request;
	request->client = (int)client;
	if (!async) {
		__asm__("" ::: "$3");
		sema.max = 1;
		sema.initial = 0;
		client->sema = CreateSema(&sema);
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

struct bind_request {
	struct packet packet;
	int client;
	int id;
	struct request *server;
	void *buffer;
	void *cb_buffer;
};

void _request_bind(struct bind_request *request, struct packet_pool *pool)
{
	struct bind_request *reply = _sceRpcGetFPacket(pool);
	register struct request *found __asm__("$3");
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

int sceSifBindRpc(struct rpc_client *client, int id, int mode)
{
	struct bind_request *request;
	struct rpc_sema sema;

	client->command = 0;
	client->server = 0;
	request = (struct bind_request *)_sceRpcGetPacket(&rpcTable);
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
		client->sema = CreateSema(&sema);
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

struct call {
	struct packet packet;
	int client;
	int number;
	int size;
	int recv;
	int recv_size;
	int mode;
	struct request *server;
};

extern int iWakeupThread(int thread);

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

extern void sceSifWriteBackDCache(void *address, int size);

int sceSifCallRpc(struct rpc_client *client, int number, int mode, void *send, int size,
		  void *recv, int recv_size, void (*end)(void *), void *arg)
{
	struct call *call = (struct call *)_sceRpcGetPacket(&rpcTable);
	struct rpc_sema sema;
	register int skip __asm__("$4");
	register int id __asm__("$3");
	register void *argument __asm__("$2");

	if (!call)
		return -1;
	__asm__ volatile("" ::: "memory");
	argument = arg;
	skip = mode & 2;
	id = call->packet.id;
	__asm__("" : "+r"(id), "+r"(argument), "+r"(skip));
	client->arg = argument;
	__asm__ volatile("" ::: "memory");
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
		client->sema = CreateSema(&sema);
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

void sceSifSetRpcQueue(struct queue *queue, int thread)
{
	register struct queue *last __asm__("$3");
	register int high __asm__("$2");
	register struct packet_pool *pool __asm__("$2");

	DISABLE_AND_LOAD_HIGH(high, rpcTable);
	queue->thread = thread;
	__asm__ volatile("" ::: "memory");
	TABLE_BASE(pool, high, rpcTable);
	queue->active = 0;
	__asm__ volatile("" ::: "memory");
	last = pool->queues;
	queue->servers = 0;
	queue->head = 0;
	queue->tail = 0;
	queue->next = 0;
	__asm__("" : "+r"(last));
	if (!last)
		pool->queues = queue;
	else {
		FIND_TAIL(last, 20);
		last->next = queue;
	}
	restoreInterrupts(1);
}

void sceSifRegisterRpc(struct request *server, int id, void *func, void *buffer,
		       void *callback, void *cb_buffer, struct queue *queue)
{
	register struct request *last __asm__("$3");
	register struct request *head __asm__("$2");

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
	__asm__("" : "+r"(head));
	if (!head)
		queue->servers = server;
	else {
		last = head;
		__asm__("" : "+r"(last));
		if (last->link) {
			last = *(struct request *volatile *)&last->link;
			FIND_TAIL(last, 56);
		}
		last->link = server;
	}
	restoreInterrupts(1);
}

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

struct queue *sceSifRemoveRpcQueue(struct queue *queue)
{
	struct queue *entry;
	register int high __asm__("$2");
	register struct packet_pool *pool __asm__("$3");

	DISABLE_AND_LOAD_HIGH(high, rpcTable);
	TABLE_BASE(pool, high, rpcTable);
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

struct dma_transfer {
	void *source;
	int destination;
	int size;
	int flags;
};

extern int sceSifSetDma(struct dma_transfer *transfer, int count);

void sceSifExecRequest(struct request *request)
{
	register struct end_packet *reply __asm__("$16");
	struct request *server = request;
	register int count __asm__("$18");
	register void *result __asm__("$19");
	register int length __asm__("$20") = 0;
	volatile struct dma_transfer dma[2];
	register unsigned int flags __asm__("$5");
	register int id __asm__("$2");
	register unsigned int table __asm__("$4");
	register struct packet_pool *pool __asm__("$4");
	register int indexed __asm__("$2");

	__asm__("" : "+r"(length));
	result = ((void *(*)(int, void *, int))server->func)(server->number, server->buffer, server->size);
	if (result)
		length = server->recv_size;
	if (server->size > 0)
		sceSifWriteBackDCache(server->buffer, server->size);
	if (length > 0)
		sceSifWriteBackDCache(result, length);
	flags = server->flags;
	__asm__ volatile("lui %0,%%hi(%1)" : "=r"(table) : "i"(&rpcTable), "r"(flags));
	DISABLE_AND_SET(indexed, "andi %0,%1,4", "r"(flags));
	if (indexed) {
		TABLE_BASE(pool, table, rpcTable);
		reply = _sceRpcGetFPacket2(pool, flags >> 16);
	} else {
		TABLE_BASE(pool, table, rpcTable);
		reply = _sceRpcGetFPacket(pool);
	}
	restoreInterrupts(1);
	{
		register int client __asm__("$3");
		register unsigned int command __asm__("$2") = 0x80000000;

		__asm__("" : "+r"(command));
		client = server->client;

		__asm__("" : "+r"(client));
		reply->command = command | 10;
		__asm__ volatile("" ::: "memory");
		reply->client = (struct rpc_client *)client;
		__asm__ volatile("" ::: "memory");
	}
	if (server->mode) {
		while (!sceSifSendCmd(0x80000008, reply, 64, result, (void *)server->recv, length))
			;
		return;
	}
	reply->packet.id = 0;
	__asm__ volatile("" ::: "memory");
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
			register int delay __asm__("$3");
			register int stop __asm__("$4");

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
				__asm__ volatile("" : "+r"(delay));
				if (delay == stop)
					break;
				delay--;
			} while (1);
		}
	} while (!id);
}

void sceSifRpcLoop(struct queue *queue)
{
	struct request *request;

	for (;;) {
		while ((request = sceSifGetNextRequest(queue)) != 0)
			sceSifExecRequest(request);
		SleepThread();
	}
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/sce/sifrpc.c.0/data.s\"");
__asm__(".include \"asm/data/lib/sce/sifrpc.c.0/bss.s\"");
