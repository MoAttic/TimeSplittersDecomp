#ifndef SCE_SYSCALL_H
#define SCE_SYSCALL_H

#define STATUS_EIE 0x10000

/* Fill the interrupt loop delay slot with the first packet operation. */
#define DISABLE_AND_SET(high, operation, operand) \
	__asm__ volatile(".set push\n.set arch=r5900\n" \
		"li $3,0x10000\n.align 3\n" \
		".macro bne status,z,target\n.purgem bne\nbne \\status,\\z,\\target\n" \
		".macro nop\n.purgem nop\n" operation "\n.endm\n.endm\n" \
		".Ldisable%=:\n\tdi\n\tsync.p\n.set pop\n\tmfc0 %0,$12\n\tand %0,%0,$3\n" \
		"bne %0,$0,.Ldisable%=" \
		: "=r"(high) : operand : "$3", "memory")

static inline void disableInterrupts(void)
{
	int status;

	do {
		__asm__ volatile(".set push\n.set arch=r5900\ndi\n.set pop" ::: "memory");
		__asm__ volatile(".set push\n.set arch=r5900\nsync.p\n.set pop" ::: "memory");
		__asm__ volatile("mfc0 %0,$12" : "=r"(status));
	} while (status & STATUS_EIE);
}

static inline int suspendInterrupts(void)
{
	int enabled;

	__asm__ volatile("mfc0 %0,$12" : "=r"(enabled));
	enabled &= STATUS_EIE;
	if (enabled)
		disableInterrupts();
	return enabled;
}

static inline void restoreInterrupts(int enabled)
{
	if (enabled)
		__asm__ volatile(".set push\n.set arch=r5900\nei\n.set pop" ::: "memory");
}

/* Pad a short R5900 loop and leave the next assignment for the branch delay slot. */
#define PAD_SHORT_LOOP(value) { \
	__asm__ volatile("" : : "r"(value)); \
	__asm__ volatile("nop"); \
	__asm__ volatile("nop"); \
	__asm__ volatile("nop"); \
	__asm__ volatile(""); \
}

/* The IOP binding delay keeps the last decrement in the branch delay slot. */
#define RPC_BIND_DELAY(count) do { \
	register int end __asm__("$3"); \
	end = -1; \
	__asm__("" : "+r"(end), "+r"(count)); \
	count--; \
	do { \
		register int current __asm__("$2") = count; \
		PAD_SHORT_LOOP(current); \
		__asm__("" : "+r"(count)); \
		if (current == end) \
			break; \
		count--; \
	} while (1); \
	count--; \
	__asm__ volatile("" : : "r"(count)); \
} while (0)

/* The SCE calling convention saves floating arguments before the integer arguments. */
static inline char *sceArgs(char *end)
{
	register float f12 __asm__("$f12");
	register float f14 __asm__("$f14");
	register float f16 __asm__("$f16");
	register float f18 __asm__("$f18");

	__asm__("" : "=f"(f12), "=f"(f14), "=f"(f16), "=f"(f18) : : "memory");
	*(volatile float *)(end - 72) = f12;
	*(volatile float *)(end - 68) = f14;
	*(volatile float *)(end - 64) = f16;
	*(volatile float *)(end - 60) = f18;
	return end - 56;
}

#endif
