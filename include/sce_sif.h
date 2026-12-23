#ifndef SCE_SIF_H
#define SCE_SIF_H

/* The EE side of the SIF remote procedure calls to the IOP. */

int sceSifCallRpc(void *client, int function, int mode, void *send, int send_size,
		  void *recv, int recv_size, void (*end)(void *), void *arg);
void sceSifRegisterRpc(void *server, unsigned int id, void *func, void *data,
		       void *callback, void *buffer, void *queue);

#endif
