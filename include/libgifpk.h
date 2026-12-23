#ifndef LIBGIFPK_H
#define LIBGIFPK_H

struct packet;

void sceGifPkInit(struct packet *packet, unsigned int *base);
void sceGifPkReset(struct packet *packet);
unsigned int *sceGifPkTerminate(struct packet *packet);
unsigned int sceGifPkSize(struct packet *packet);
void sceGifPkAddGsData(struct packet *packet, long long data);

#endif
