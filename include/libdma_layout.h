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

#endif
