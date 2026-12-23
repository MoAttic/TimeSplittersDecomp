#ifndef LIBMTAP_H
#define LIBMTAP_H

void DPRINT(const char *fmt, ...);
int sceMtapInit(void);
int sceMtapPortOpen(int port);
int sceMtapPortClose(int port);
int sceMtapGetConnection(int port);
int sceMtapGetSlotNumber(int port);
int sceMtapChangeSlot(int port, int slot);

#endif
