#ifndef DECI2_H
#define DECI2_H

int sceDeci2Open(unsigned short protocol, void *opt, void (*handler)(int, int, void *));
int sceDeci2Close(int socket);
int sceDeci2ReqSend(int socket, signed char dest);
int sceDeci2Poll(int socket);
int sceDeci2ExRecv(int socket, void *buf, unsigned short len);
int sceDeci2ExSend(int socket, const void *buf, unsigned short len);
int sceDeci2ExReqSend(int socket, signed char dest);
int sceDeci2ExLock(int socket);
int sceDeci2ExUnLock(int socket);
int kputs(const char *str);
int Deci2Call(int operation, int *args);

#endif
