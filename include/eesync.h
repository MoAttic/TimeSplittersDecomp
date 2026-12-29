#ifndef EESYNC_H
#define EESYNC_H

/* Emotion Engine instructions that the compiler cannot emit from C. */

/**
 * Waits until the earlier memory and device accesses have completed.
 *
 * @behavior Emits one sync instruction and nothing else.
 * @note tools/report.py counts a function that uses this macro as C. It accepts only the listed instruction in
 *   this header, so every other inline assembly stays fuzzy.
 */
#define EE_SYNC() __asm__ volatile("sync")

/**
 * Waits until the earlier instructions have left the pipeline.
 *
 * @behavior Emits one sync.p instruction and nothing else.
 */
#define EE_SYNC_P() __asm__ volatile("sync.p")

/**
 * Turns interrupts off.
 *
 * @behavior Emits one di instruction and nothing else.
 * @note The instruction can fail while an interrupt is taken, so the caller MUST read the status and try again.
 */
#define EE_DI() __asm__ volatile("di")

/**
 * Turns interrupts on.
 *
 * @behavior Emits one ei instruction and nothing else.
 */
#define EE_EI() __asm__ volatile("ei")

/**
 * Reads the processor status register.
 *
 * @behavior Emits one mfc0 instruction and nothing else.
 * @param status variable that takes the value
 */
#define EE_READ_STATUS(status) __asm__ volatile("mfc0 %0,$12" : "=r"(status))

/**
 * Reads the tag that the last cache instruction loaded.
 *
 * @behavior Emits one mfc0 instruction and nothing else.
 * @param tag variable that takes the value
 */
#define EE_READ_CACHE_TAG(tag) __asm__ volatile("mfc0 %0,$28" : "=r"(tag))

/**
 * Reads the status of both vector units (VPU-STAT).
 *
 * @behavior Emits one cfc2 instruction and nothing else.
 * @param status variable that takes the value; bit 8 (0x100) is set while VU1 runs
 */
#define EE_READ_VU_STATUS(status) __asm__ volatile("cfc2 %0,$vi29" : "=r"(status))

/**
 * Runs one cache operation.
 *
 * @behavior Emits one cache instruction and nothing else.
 * @param operation constant number of the operation
 * @param offset constant added to the address, which also picks the way of an indexed operation
 * @param address address or index of the line
 */
#define EE_CACHE(operation, offset, address) __asm__ volatile("cache %0,%1(%2)" : : "i"(operation), "i"(offset), "r"(address))

#endif
