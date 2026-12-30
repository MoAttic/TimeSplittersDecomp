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

/* VU0 in macro mode. A vector operand is the constant number of a VU0 register, 0 through 31. The compiler neither
 * allocates these registers nor knows that they change, so the code that uses them names each one. */

/**
 * Loads a VU0 register from memory.
 *
 * @behavior Emits one lqc2 instruction and nothing else.
 * @param vector constant number of the VU0 register
 * @param offset constant added to the address
 * @param address address of the quadword; MUST be 16-byte aligned
 * @hazard The compiler does not know that the instruction reads memory.
 */
#define EE_VU_LOAD(vector, offset, address) __asm__ volatile("lqc2 $vf%0,%1(%2)" : : "i"(vector), "i"(offset), "r"(address))

/**
 * Stores a VU0 register to memory.
 *
 * @behavior Emits one sqc2 instruction and nothing else.
 * @param vector constant number of the VU0 register
 * @param offset constant added to the address
 * @param address address of the quadword; MUST be 16-byte aligned
 * @hazard The compiler does not know that the instruction writes memory.
 */
#define EE_VU_STORE(vector, offset, address) __asm__ volatile("sqc2 $vf%0,%1(%2)" : : "i"(vector), "i"(offset), "r"(address))

/**
 * Moves a general register to a VU0 register.
 *
 * @behavior Emits one qmtc2 instruction and nothing else.
 * @param vector constant number of the VU0 register
 * @param value integer to move; its 64 bits become x and y, and z and w take the upper half of the register
 */
#define EE_VU_MOVE_TO(vector, value) __asm__ volatile("qmtc2 %1,$vf%0" : : "i"(vector), "r"(value))

/**
 * Moves a VU0 register to a general register.
 *
 * @behavior Emits one qmfc2 instruction and nothing else.
 * @param value variable that takes the bits; a 32 bit variable takes x
 * @param vector constant number of the VU0 register
 */
#define EE_VU_MOVE_FROM(value, vector) __asm__ volatile("qmfc2 %0,$vf%1" : "=r"(value) : "i"(vector))

/** Clears the VU0 status flags, the sticky ones too. Emits one ctc2 instruction and nothing else. */
#define EE_VU_CLEAR_FLAGS() __asm__ volatile("ctc2 $0,$vi16")

/**
 * Reads the VU0 status flags.
 *
 * @behavior Emits one cfc2 instruction and nothing else.
 * @param flags variable that takes the value; bits 6 and 7 (0xc0) are the sticky zero and sign flags
 * @note The flags of a vector instruction are ready five cycles after it.
 */
#define EE_VU_READ_FLAGS(flags) __asm__ volatile("cfc2 %0,$vi16" : "=r"(flags))

/** Lets one VU0 cycle pass. Emits one vnop instruction and nothing else. */
#define EE_VU_NOP() __asm__ volatile("vnop")

/** Adds two vectors, all four components. Emits one vadd.xyzw instruction and nothing else. */
#define EE_VU_ADD_XYZW(out, left, right) __asm__ volatile("vadd.xyzw $vf%0,$vf%1,$vf%2" : : "i"(out), "i"(left), "i"(right))

/** Adds w of two vectors. Emits one vadd.w instruction and nothing else. */
#define EE_VU_ADD_W(out, left, right) __asm__ volatile("vadd.w $vf%0,$vf%1,$vf%2" : : "i"(out), "i"(left), "i"(right))

/** Adds y of right to x of left. Emits one vaddy.x instruction and nothing else. */
#define EE_VU_ADD_X_Y(out, left, right) __asm__ volatile("vaddy.x $vf%0,$vf%1,$vf%2y" : : "i"(out), "i"(left), "i"(right))

/** Adds z of right to x of left. Emits one vaddz.x instruction and nothing else. */
#define EE_VU_ADD_X_Z(out, left, right) __asm__ volatile("vaddz.x $vf%0,$vf%1,$vf%2z" : : "i"(out), "i"(left), "i"(right))

/** Adds the Q register to x of left. Emits one vaddq.x instruction and nothing else. */
#define EE_VU_ADD_X_Q(out, left) __asm__ volatile("vaddq.x $vf%0,$vf%1,Q" : : "i"(out), "i"(left))

/** Subtracts right from left, all four components. Emits one vsub.xyzw instruction and nothing else. */
#define EE_VU_SUB_XYZW(out, left, right) __asm__ volatile("vsub.xyzw $vf%0,$vf%1,$vf%2" : : "i"(out), "i"(left), "i"(right))

/** Subtracts w of right from w of left. Emits one vsub.w instruction and nothing else. */
#define EE_VU_SUB_W(out, left, right) __asm__ volatile("vsub.w $vf%0,$vf%1,$vf%2" : : "i"(out), "i"(left), "i"(right))

/** Subtracts x, y and w of right from left. Emits one vsub.xyw instruction and nothing else. */
#define EE_VU_SUB_XYW(out, left, right) __asm__ volatile("vsub.xyw $vf%0,$vf%1,$vf%2" : : "i"(out), "i"(left), "i"(right))

/** Subtracts x and y of right from left. Emits one vsub.xy instruction and nothing else. */
#define EE_VU_SUB_XY(out, left, right) __asm__ volatile("vsub.xy $vf%0,$vf%1,$vf%2" : : "i"(out), "i"(left), "i"(right))

/** Multiplies two vectors, all four components. Emits one vmul.xyzw instruction and nothing else. */
#define EE_VU_MUL_XYZW(out, left, right) __asm__ volatile("vmul.xyzw $vf%0,$vf%1,$vf%2" : : "i"(out), "i"(left), "i"(right))

/** Multiplies x, y and z of two vectors. Emits one vmul.xyz instruction and nothing else. */
#define EE_VU_MUL_XYZ(out, left, right) __asm__ volatile("vmul.xyz $vf%0,$vf%1,$vf%2" : : "i"(out), "i"(left), "i"(right))

/** Multiplies x, y and z of left by the Q register. Emits one vmulq.xyz instruction and nothing else. */
#define EE_VU_MUL_XYZ_Q(out, left) __asm__ volatile("vmulq.xyz $vf%0,$vf%1,Q" : : "i"(out), "i"(left))

/** Sets the accumulator to left times x of right. Emits one vmulax.xyzw instruction and nothing else. */
#define EE_VU_MULA_XYZW_X(left, right) __asm__ volatile("vmulax.xyzw ACC,$vf%0,$vf%1x" : : "i"(left), "i"(right))

/** Adds left times y of right to the accumulator. Emits one vmadday.xyzw instruction and nothing else. */
#define EE_VU_MADDA_XYZW_Y(left, right) __asm__ volatile("vmadday.xyzw ACC,$vf%0,$vf%1y" : : "i"(left), "i"(right))

/** Adds left times z of right to the accumulator. Emits one vmaddaz.xyzw instruction and nothing else. */
#define EE_VU_MADDA_XYZW_Z(left, right) __asm__ volatile("vmaddaz.xyzw ACC,$vf%0,$vf%1z" : : "i"(left), "i"(right))

/** Writes the accumulator plus left times w of right. Emits one vmaddw.xyzw instruction and nothing else. */
#define EE_VU_MADD_XYZW_W(out, left, right) __asm__ volatile("vmaddw.xyzw $vf%0,$vf%1,$vf%2w" : : "i"(out), "i"(left), "i"(right))

/** Sets x, y and z of the accumulator to left times x of right. Emits one vmulax.xyz instruction and nothing else. */
#define EE_VU_MULA_XYZ_X(left, right) __asm__ volatile("vmulax.xyz ACC,$vf%0,$vf%1x" : : "i"(left), "i"(right))

/** Adds x, y and z of left times y of right to the accumulator. Emits one vmadday.xyz instruction and nothing else. */
#define EE_VU_MADDA_XYZ_Y(left, right) __asm__ volatile("vmadday.xyz ACC,$vf%0,$vf%1y" : : "i"(left), "i"(right))

/** Adds x, y and z of left times z of right to the accumulator. Emits one vmaddaz.xyz instruction and nothing else. */
#define EE_VU_MADDA_XYZ_Z(left, right) __asm__ volatile("vmaddaz.xyz ACC,$vf%0,$vf%1z" : : "i"(left), "i"(right))

/** Writes x, y and z of the accumulator plus left times z of right. Emits one vmaddz.xyz instruction and nothing else. */
#define EE_VU_MADD_XYZ_Z(out, left, right) __asm__ volatile("vmaddz.xyz $vf%0,$vf%1,$vf%2z" : : "i"(out), "i"(left), "i"(right))

/** Writes x, y and z of the accumulator plus left times w of right. Emits one vmaddw.xyz instruction and nothing else. */
#define EE_VU_MADD_XYZ_W(out, left, right) __asm__ volatile("vmaddw.xyz $vf%0,$vf%1,$vf%2w" : : "i"(out), "i"(left), "i"(right))

/** Sets the accumulator to the first half of a cross product. Emits one vopmula.xyz instruction and nothing else. */
#define EE_VU_OUTER_MULA(left, right) __asm__ volatile("vopmula.xyz ACC,$vf%0,$vf%1" : : "i"(left), "i"(right))

/** Subtracts the second half of a cross product from the accumulator. Emits one vopmsub.xyz instruction and nothing else. */
#define EE_VU_OUTER_MSUB(out, left, right) __asm__ volatile("vopmsub.xyz $vf%0,$vf%1,$vf%2" : : "i"(out), "i"(left), "i"(right))

/** Moves y, z, w and x of a vector to x, y, z and w. Emits one vmr32.xyzw instruction and nothing else. */
#define EE_VU_ROTATE(out, in) __asm__ volatile("vmr32.xyzw $vf%0,$vf%1" : : "i"(out), "i"(in))

/** Converts four floats to integers. Emits one vftoi0.xyzw instruction and nothing else. */
#define EE_VU_TO_FIXED0(out, in) __asm__ volatile("vftoi0.xyzw $vf%0,$vf%1" : : "i"(out), "i"(in))

/** Converts z and w to integers. Emits one vftoi0.zw instruction and nothing else. */
#define EE_VU_TO_FIXED0_ZW(out, in) __asm__ volatile("vftoi0.zw $vf%0,$vf%1" : : "i"(out), "i"(in))

/** Converts four floats to fixed point with 4 fraction bits. Emits one vftoi4.xyzw instruction and nothing else. */
#define EE_VU_TO_FIXED4(out, in) __asm__ volatile("vftoi4.xyzw $vf%0,$vf%1" : : "i"(out), "i"(in))

/** Converts four integers to floats. Emits one vitof0.xyzw instruction and nothing else. */
#define EE_VU_FROM_FIXED0(out, in) __asm__ volatile("vitof0.xyzw $vf%0,$vf%1" : : "i"(out), "i"(in))

/** Converts fixed point with 4 fraction bits to four floats. Emits one vitof4.xyzw instruction and nothing else. */
#define EE_VU_FROM_FIXED4(out, in) __asm__ volatile("vitof4.xyzw $vf%0,$vf%1" : : "i"(out), "i"(in))

/** Starts the division of w of left by x of right into the Q register. Emits one vdiv instruction and nothing else. */
#define EE_VU_DIV_W_X(left, right) __asm__ volatile("vdiv Q,$vf%0w,$vf%1x" : : "i"(left), "i"(right))

/** Starts the division of w of left by w of right into the Q register. Emits one vdiv instruction and nothing else. */
#define EE_VU_DIV_W_W(left, right) __asm__ volatile("vdiv Q,$vf%0w,$vf%1w" : : "i"(left), "i"(right))

/** Starts the square root of x into the Q register. Emits one vsqrt instruction and nothing else. */
#define EE_VU_SQRT_X(in) __asm__ volatile("vsqrt Q,$vf%0x" : : "i"(in))

/** Waits until the Q register holds the last result. Emits one vwaitq instruction and nothing else. */
#define EE_VU_WAIT_Q() __asm__ volatile("vwaitq")

#endif
