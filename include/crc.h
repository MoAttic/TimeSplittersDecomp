#ifndef CRC_H
#define CRC_H

extern unsigned int crc_32_tab[256];

unsigned int crcCalc(unsigned char *data, int len);

#endif
