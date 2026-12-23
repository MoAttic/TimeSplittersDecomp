#ifndef SIFRPC_H
#define SIFRPC_H

struct bind_request;
struct call;
struct data_request;
struct end_packet;
struct packet;
struct packet_pool;
struct queue;
struct request;
struct rpc_client;

void sceSifInitRpc(int mode);
void sceSifExitRpc(void);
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
extern void sifrpcSceSifSetReg(int reg, int value) __asm__("sceSifSetReg");
extern int sifrpcCreateSema(struct rpc_sema *sema) __asm__("CreateSema");
extern int sifrpcSceSifSetDma(struct dma_transfer *transfer, int count) __asm__("sceSifSetDma");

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

#endif
