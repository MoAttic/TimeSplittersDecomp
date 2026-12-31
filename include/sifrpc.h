#ifndef SIFRPC_H
#define SIFRPC_H
#include "iopreset.h"

struct bind_request;
struct call;
struct data_request;
struct end_packet;
struct packet;
struct packet_pool;
struct queue;
struct request;
struct rpc_client;

/**
 * Space of one request packet buffer.
 * @behavior A packet of any kind fills at most these 64 bytes.
 */
union packet_slot {
	char bytes[64];
};

void sceSifInitRpc(int mode);
int sceSifExitRpc(void);
struct packet *_sceRpcGetPacket(struct packet_pool *pool);
void _sceRpcFreePacket(struct packet *packet);
void *_sceRpcGetFPacket(struct packet_pool *pool);
void *_sceRpcGetFPacket2(struct packet_pool *pool, int index);
void _request_end(struct end_packet *reply, struct packet_pool *pool);
void _request_rdata(struct data_request *request, struct packet_pool *pool);
int sceSifGetOtherData(struct rpc_client *client, void *src, void *dst, int size, int mode);
struct request *_search_svdata(int id, struct packet_pool *pool);
void _request_bind(struct bind_request *request, struct packet_pool *pool);
int sceSifBindRpc(struct rpc_client *client, int id, int mode);
void _request_call(struct call *call, struct packet_pool *pool);
int sceSifCheckStatRpc(struct rpc_client *client);
void sceSifSetRpcQueue(struct queue *queue, int thread);
struct request *sceSifRemoveRpc(struct request *server, struct queue *queue);
struct queue *sceSifRemoveRpcQueue(struct queue *queue);
struct request *sceSifGetNextRequest(struct queue *queue);
void sceSifExecRequest(struct request *request);
void sceSifRpcLoop(struct queue *queue);
int SleepThread(void);

struct rpc_sema;
struct dma_transfer;
extern int _sceSifInitCheck __attribute__((section(".data")));

extern struct packet_pool _data_table;

extern char _packet_buffer[], _free_buffer[], _free_buffer2[];

#endif
