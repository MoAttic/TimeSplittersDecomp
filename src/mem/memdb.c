#include "../../include/memdb.h"
extern char *memAlloc(int size, int flags);

int printfree __attribute__((section(".sdata"))) = 0;
int buflen __attribute__((section(".sdata"))) = 0;
char *memdbbuffer __attribute__((section(".sdata"))) = 0;
int dballoc __attribute__((section(".sdata"))) = 0;
char *curbuf __attribute__((section(".sbss")));
char *lastbuf __attribute__((section(".sbss")));
char *curbufat __attribute__((section(".sbss")));
char dbuf[20496] __attribute__((section(".bss")));

/**
 * Points the debug text buffers back at the start of their storage and sizes them.
 *
 * @param which Debug memory mode, 1 for small, 2 for large and anything else for the default size.
 */
void memdbRestart(int which)
{
	int size;

	if ((unsigned int)(which - 1) < 2) {
		size = which == 2 ? 0x200000 : 0x40000;
		buflen = size;
		curbuf = memdbbuffer;
		lastbuf = memdbbuffer + size;
		curbufat = memdbbuffer;
	} else {
		buflen = 10240;
		curbuf = dbuf;
		lastbuf = dbuf + 10240;
		curbufat = dbuf;
	}
}

/**
 * Allocates the double debug text buffer for a mode and restarts it.
 *
 * @param which Debug memory mode, 1 for small, 2 for large and anything else keeps the old buffer.
 */
void memdbReset(int which)
{
	int size;

	if ((unsigned int)(which - 1) < 2) {
		size = which == 2 ? 0x200000 : 0x40000;
		buflen = size;
		memdbbuffer = memAlloc(size * 2, 1);
	}
	memdbRestart(which);
}

/**
 * Flips the two debug buffers once a frame and clears the pending free print request.
 */
void memdbTick(void)
{
	char *cur = curbuf;
	char *last;

	if (printfree)
		printfree = 0;
	last = lastbuf;
	lastbuf = cur;
	curbuf = last;
	curbufat = last;
}

/**
 * Hands out debug text space from the current buffer.
 *
 * @param n Number of bytes wanted.
 * @return Pointer to the reserved space.
 * @note There is no bounds check, the buffer length is trusted.
 */
char *memdbAlloc(int n)
{
	char *p = curbufat;

	curbufat += n;
	dballoc += n;
	return p;
}

/**
 * Asks for the free memory listing to be printed on the next tick.
 */
void memdbPrintFree(void)
{
	printfree = 1;
}
