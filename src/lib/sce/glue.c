#include "../../../include/glue.h"
#include "../../../include/ps2regs.h"
#include "include/syscall.h"
#include "../../../include/libc_reent.h"

#include "../../../include/glue_layout.h"

/**
 * Memory description handed to the C library.
 *
 * @behavior Filled by get_mem_info.
 */
struct mem_info {
	/** Memory size in bytes. */
	int size;
	/** Bank count, reported as 0. */
	int banks;
	/** Reported as 0. */
	int reserved;
};

#include "../../../include/tty.h"

/* The first byte past the zero filled data, where the heap starts. */
#if defined(VERSION_US_1_1)
#define HEAP_START 0x01fedb90
#elif defined(VERSION_EU)
#define HEAP_START 0x01ff1e10
#else
#define HEAP_START 0x01ff5390
#endif

int ttyinit __attribute__((section(".data"))) = 0;
char *heap_ptr __attribute__((section(".data"))) = (char *)HEAP_START;

/**
 * Waits for the next vertical blank.
 *
 * @behavior MUST clear the vertical blank flag, spin until it is set again, then clear it.
 * @note Vertical blank start is bit 2 of the interrupt status register.
 */
void VSync(void)
{
	unsigned int mask;
	register volatile unsigned int *status = (volatile unsigned int *)EE_INTC_STAT;

	__asm__("" : "+r"(status));
	*status = 4;
	do {
		unsigned int ready = *status & 4;
		PAD_SHORT_LOOP(ready);
		mask = 4;
		if (ready)
			break;
	} while (1);
	*status = mask;
}

/**
 * Waits for the next vertical blank and returns the kernel field count.
 *
 * @behavior MUST register two stack words with SetVSyncFlag and return when either the blank
 *   flag or the kernel flag is set.
 * @return the count the kernel stored, as registered by SetVSyncFlag
 * @hazard The count is indeterminate when the kernel has not written it yet.
 */
long long VSync2(void)
{
	volatile int flag;
	volatile long long count;
	register volatile unsigned int *status;

	SetVSyncFlag(&flag, &count);
	status = (volatile unsigned int *)EE_INTC_STAT;
	flag = 0;
	__asm__("" : "+r"(status));
	*status = 4;
	while (!(*status & 4) && !flag)
		;
	*status = 4;
	return count;
}

/**
 * C library write hook for the console.
 *
 * @behavior MUST open the TTY on first use and send only to descriptors 1 and 2.
 * @param fd descriptor, 1 is stdout and 2 stderr
 * @param buf bytes to write
 * @param len byte count
 * @return the sceTtyWrite result, or -1 on any other descriptor or when the TTY cannot open
 */
int write(int fd, const void *buf, int len)
{
	if (fd == 1 || fd == 2) {
		if (!ttyinit) {
			if (!sceTtyInit())
				return -1;
			ttyinit = 1;
		}
		return sceTtyWrite(buf, len);
	}
	return -1;
}

/**
 * C library read hook for the console.
 *
 * @behavior MUST open the TTY on first use and read only from descriptor 0.
 * @param fd descriptor, 0 is stdin
 * @param buf destination buffer
 * @param len buffer size in bytes
 * @return the sceTtyRead result, or -1 on any other descriptor or when the TTY cannot open
 */
int read(int fd, void *buf, int len)
{
	if (fd == 0) {
		if (!ttyinit) {
			if (!sceTtyInit())
				return -1;
			ttyinit = 1;
		}
		return sceTtyRead(buf, len);
	}
	return -1;
}

/**
 * C library open hook without a file system.
 *
 * @behavior MUST set errno to 5 and fail.
 * @param path ignored
 * @param flags ignored
 * @param mode ignored
 * @return always -1
 */
int open(const char *path, int flags, int mode)
{
	*__errno() = 5;
	return -1;
}

/**
 * C library close hook without a file system.
 *
 * @behavior MUST fail without side effects.
 * @param fd ignored
 * @return always -1
 */
int close(int fd)
{
	return -1;
}

/**
 * C library ioctl hook.
 *
 * @behavior MUST fail without side effects.
 * @param fd ignored
 * @param request ignored
 * @param arg ignored
 * @return always -1
 */
int ioctl(int fd, int request, void *arg)
{
	return -1;
}

/**
 * C library seek hook.
 *
 * @behavior MUST fail without side effects.
 * @param fd ignored
 * @param offset ignored
 * @param whence ignored
 * @return always -1
 */
int lseek(int fd, int offset, int whence)
{
	return -1;
}


/**
 * Grows the C heap.
 *
 * @behavior MUST move the heap break with interrupts off and set errno to 12 when the break
 *   passes EndOfHeap.
 * @param incr byte count to add to the break, MAY be negative
 * @return the previous break, or (char *)-1 on failure
 * @note The failure path enables interrupts even when they were off on entry.
 */
char *sbrk(int incr)
{
	int enabled;
	char *old;
	char *next;

	__asm__ volatile("mfc0 %0,$12" : "=r"(enabled));
	enabled &= STATUS_EIE;
	if (enabled)
		__asm__ volatile(".set push\n.set arch=r5900\n.set noreorder\n"
			"li $3,0x10000\n.align 3\n1:\n\tdi\n\tsync.p\n\tmfc0 $2,$12\n\t"
			"and $2,$2,$3\n\tnop\n\tbnez $2,1b\n\tnop\n.set pop"
			: : "m"(heap_ptr) : "$2", "$3", "memory");
	__asm__ volatile("" ::: "memory");
	next = heap_ptr + incr;
	if (next > EndOfHeap()) {
		*__errno() = 12;
		restoreInterrupts(1);
		return (char *)-1;
	}
	old = heap_ptr;
	heap_ptr = next;
	restoreInterrupts(enabled);
	return old;
}

/**
 * C library terminal test.
 *
 * @behavior MUST report every descriptor as a terminal.
 * @param fd ignored
 * @return always 1
 */
int isatty(int fd)
{
	return 1;
}

/**
 * C library status hook.
 *
 * @behavior MUST describe every descriptor as a character device with no blocks.
 * @param fd ignored
 * @param st receives mode 0x2000 and a block count of 0
 * @return always 0
 */
int fstat(int fd, struct stat *st)
{
	st->mode = 0x2000;
	st->blocks = 0;
	return 0;
}

/**
 * C library process id hook.
 *
 * @behavior MUST report the single process.
 * @return always 1
 */
int getpid(void)
{
	return 1;
}

/**
 * C library signal hook.
 *
 * @behavior MUST exit the program when the signal targets process 1.
 * @param pid process id
 * @param sig signal number, passed to Exit as the status
 * @return always 0
 */
int kill(int pid, int sig)
{
	if (pid == 1)
		Exit(sig);
	return 0;
}

/**
 * C library path status hook.
 *
 * @behavior MUST set errno to 5 and fail.
 * @param path ignored
 * @param st ignored
 * @return always -1
 */
int stat(const char *path, struct stat *st)
{
	*__errno() = 5;
	return -1;
}

/**
 * C library remove hook.
 *
 * @behavior MUST set errno to 5 and fail.
 * @param path ignored
 * @return always -1
 */
int unlink(const char *path)
{
	*__errno() = 5;
	return -1;
}

/**
 * Prints a word as eight lowercase hexadecimal digits.
 *
 * @behavior MUST print leading zeros and no prefix or newline.
 * @param value value to print
 */
void putnum(unsigned int value)
{
	char text[9];
	char *p = text;
	int i;

	for (i = 7; i >= 0; i--) {
		int digit = (value >> (i * 4)) & 15;
		if (digit < 10)
			digit += '0';
		else
			digit += 'a' - 10;
		*p++ = digit;
	}
	*p = 0;
	print(text);
}

/**
 * Reports the memory size to the C library.
 *
 * @behavior MUST report 2 MiB, no banks and a zero reserved word.
 * @param info receives the description
 */
void get_mem_info(struct mem_info *info)
{
	info->size = 0x200000;
	info->banks = 0;
	info->reserved = 0;
}
