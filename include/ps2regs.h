#ifndef PS2REGS_H
#define PS2REGS_H

/* Physical addresses of the Emotion Engine hardware registers and of its scratchpad. */

/**
 * Physical addresses of the Emotion Engine hardware registers and scratchpad that the code accesses directly.
 * @behavior The constants are cast to volatile pointers at each use; the scratchpad is used as fast temporary memory by
 * clipping and object drawing code. Nothing is allocated or owned.
 * @hazard Register accesses MUST be volatile and of the width the register expects. Scratchpad contents are shared by
 * all users and do not survive another user's writes.
 */
enum Ps2Address {
    /** Base of the on chip scratchpad RAM, used for temporary vertex and matrix work. */
    EE_SCRATCHPAD = 0x70000000,

    /** Timer 0 counter; the boss code zeroes it. */
    EE_TIMER0_COUNT = 0x10000000,
    /** Timer 0 mode register; the boss code writes 131. */
    EE_TIMER0_MODE = 0x10000010,
    /** Timer 1 counter, read for timing by timer.c and the boss code. */
    EE_TIMER1_COUNT = 0x10000800,
    /** Timer 1 mode register. */
    EE_TIMER1_MODE = 0x10000810,

    /** GIF control register; writing 1 resets the GIF. */
    EE_GIF_CTRL = 0x10003000,
    /** VIF0 reset register; writing 1 resets VIF0. */
    EE_VIF0_FBRST = 0x10003810,
    /** VIF0 error mask register. */
    EE_VIF0_ERR = 0x10003820,
    /** VIF0 mark register, cleared during VIF0 reset. */
    EE_VIF0_MARK = 0x10003830,
    /** VIF1 status register, accessed by the frame buffer readback in zbtest.c. */
    EE_VIF1_STAT = 0x10003c00,
    /** VIF1 reset register; writing 1 resets VIF1. */
    EE_VIF1_FBRST = 0x10003c10,
    /** VIF1 error mask register. */
    EE_VIF1_ERR = 0x10003c20,
    /** VIF0 input FIFO, written directly during VU0 setup. */
    EE_VIF0_FIFO = 0x10004000,
    /** VIF1 FIFO, used for direct quadword writes. */
    EE_VIF1_FIFO = 0x10005000,

    /** DMA channel 1 (VIF1) control register. */
    EE_D1_CHCR = 0x10009000,
    /** DMA channel 2 (GIF) control register; bit 0x100 reads busy. */
    EE_D2_CHCR = 0x1000a000,
    /** DMA channel 2 memory address; bit 31 selects the scratchpad. */
    EE_D2_MADR = 0x1000a010,
    /** DMA channel 2 quadword count. */
    EE_D2_QWC = 0x1000a020,
    /** DMA channel 5 (SIF0) control register; bit 0x100 reads busy. */
    EE_D5_CHCR = 0x1000c000,

    /** DMA controller control register. */
    EE_D_CTRL = 0x1000e000,
    /** DMA interrupt status register. */
    EE_D_STAT = 0x1000e010,
    /** DMA priority control register. */
    EE_D_PCR = 0x1000e020,
    /** DMA skip quadword register. */
    EE_D_SQWC = 0x1000e030,
    /** DMA ring buffer size register. */
    EE_D_RBSR = 0x1000e040,
    /** DMA ring buffer base register. */
    EE_D_RBOR = 0x1000e050,

    /** Interrupt controller status register. */
    EE_INTC_STAT = 0x1000f000,
    /** Serial port status register; bit 0x8000 is polled before transmitting. */
    EE_SIO_ISR = 0x1000f130,
    /** Serial port transmit FIFO, written one byte at a time by kernel printf. */
    EE_SIO_TXFIFO = 0x1000f180,
    /** DMA enable write register, used to suspend and resume DMA. */
    EE_D_ENABLEW = 0x1000f590,

    /** GS system status and control register; bit 13 reports the displayed field. */
    EE_GS_CSR = 0x12001000,
    /** GS bus direction register, switched to read back image data. */
    EE_GS_BUSDIR = 0x12001040
};

#endif
