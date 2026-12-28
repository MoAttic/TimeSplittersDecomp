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

#endif
