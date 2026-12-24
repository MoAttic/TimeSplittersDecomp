#include "../../../include/glue.h"
#include "../../../include/ps2regs.h"
#include "include/syscall.h"
#include "../../../include/libc_reent.h"

#include "../../../include/glue_layout.h"

struct mem_info {
	int size;
	int banks;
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

int open(const char *path, int flags, int mode)
{
	*__errno() = 5;
	return -1;
}

int close(int fd)
{
	return -1;
}

int ioctl(int fd, int request, void *arg)
{
	return -1;
}

int lseek(int fd, int offset, int whence)
{
	return -1;
}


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

int isatty(int fd)
{
	return 1;
}

int fstat(int fd, struct stat *st)
{
	st->mode = 0x2000;
	st->blocks = 0;
	return 0;
}

int getpid(void)
{
	return 1;
}

int kill(int pid, int sig)
{
	if (pid == 1)
		Exit(sig);
	return 0;
}

int stat(const char *path, struct stat *st)
{
	*__errno() = 5;
	return -1;
}

int unlink(const char *path)
{
	*__errno() = 5;
	return -1;
}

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

void get_mem_info(struct mem_info *info)
{
	info->size = 0x200000;
	info->banks = 0;
	info->reserved = 0;
}
