#ifndef LIBMTAP_H
#define LIBMTAP_H

void DPRINT(const char *fmt, ...);
int sceMtapInit(void);
int sceMtapPortOpen(int port);
int sceMtapPortClose(int port);
int sceMtapGetConnection(int port);
int sceMtapGetSlotNumber(int port);
int sceMtapChangeSlot(int port, int slot);
extern char port_open[], port_close[], get_connection[], get_slot_number[], change_slot[];
extern int sif_buffer[32];

#endif
