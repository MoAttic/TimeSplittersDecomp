#ifndef LIBDMA_LAYOUT_H
#define LIBDMA_LAYOUT_H

struct channel {
	volatile int control;
	int pad0[3];
	void *volatile address;
	int pad1[3];
	volatile int count;
	int pad2[3];
	void *tag;
};

struct environment {
	unsigned char stall_source, stall_dest, fifo, release;
	unsigned short priority, enabled, skip, transfer;
	unsigned int ring_base, ring_size;
};

#endif
