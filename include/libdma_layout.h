#ifndef LIBDMA_LAYOUT_H
#define LIBDMA_LAYOUT_H

/**
 * Register block of one Emotion Engine DMA channel, with each register on a 16-byte boundary.
 * The hardware maps CHCR, MADR, QWC and TADR at offsets 0x00, 0x10, 0x20 and 0x30; the alignment of the members
 * places them there.
 * @behavior sceDmaGetChan returns one of ten hardware register addresses; the caller does not own or free it. Transfer
 * functions wait for bit 0x100 of control before writing the other registers.
 * @bug sceDmaRestart clears the start bit 0x100 exactly as sceDmaPause does, so it does not restart a paused channel.
 */
struct channel {
	/**
	 * CHCR register: bit 0 transfer direction from memory, bits 2 and 3 transfer mode (4 chain, 8 interleave), bit 0x100
	 * start and busy.
	 */
	volatile int control __attribute__((aligned(16)));
	/** MADR register, the memory address. A value of all ones is left unchanged by the send and receive calls. */
	void *volatile address __attribute__((aligned(16)));
	/** QWC register, the transfer size in quadwords. */
	volatile int count __attribute__((aligned(16)));
	/** TADR register, the address of the source chain tag used by sceDmaSend. */
	void *tag __attribute__((aligned(16)));
};

/**
 * Global DMA controller settings applied with sceDmaPutEnv.
 * @behavior The caller fills one and passes it in; the library keeps a copy returned by sceDmaGetEnv. sceDmaReset
 * applies an all-zero one.
 */
struct environment {
	/**
	 * stall_source and stall_dest select the channels for stall control, fifo the memory FIFO drain channel (each must be
	 * under 10) and release the cycle-stealing setting (under 7, 0 disables).
	 */
	unsigned char stall_source, stall_dest, fifo, release;
	/** priority and enabled form the high and low halves of D_PCR; skip and transfer the low and high halves of D_SQWC. */
	unsigned short priority, enabled, skip, transfer;
	/** Ring buffer base address, written to D_RBOR. */
	void *ring_base;
	/** Ring buffer size, written to D_RBSR. */
	unsigned int ring_size;
};

/**
 * The control word of a DMA channel, D_CHCR.
 * @behavior start is set to begin a transfer and reads 0 when the channel is idle.
 */
struct channel_control {
	/** Direction, chain mode, address stack and tag settings. */
	unsigned int setting : 8;
	/** 1 while the channel transfers. */
	unsigned int start : 1;
	/** Unused bits and the upper half of the last tag. */
	unsigned int tag : 23;
};

#endif
