#include "../../include/memdb.h"
#include "../../include/mem.h"

int printfree __attribute__((section(".sdata"))) = 0;
int buflen __attribute__((section(".sdata"))) = 0;
char *memdbbuffer __attribute__((section(".sdata"))) = 0;
int dballoc __attribute__((section(".sdata"))) = 0;
char *curbuf __attribute__((section(".sbss")));
char *lastbuf __attribute__((section(".sbss")));
char *curbufat __attribute__((section(".sbss")));
char dbuf[20496] __attribute__((section(".bss")));

/**
 * Selects the pair of per frame scratch buffers and rewinds allocation.
 * @behavior Sets buflen, curbuf, lastbuf and curbufat. Modes 1 and 2 use the two halves of
 *   memdbbuffer, other values use the two 10240 byte halves of the static dbuf.
 * @param which 1 for 0x40000 bytes per buffer, 2 for 0x200000, anything else for the static buffer.
 * @hazard Modes 1 and 2 require memdbReset to have allocated memdbbuffer at least that large.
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
 * Allocates the scratch buffers of a level and selects them.
 * @behavior For modes 1 and 2 allocates twice the buffer size from the level pool into memdbbuffer.
 *   Then calls memdbRestart. Other values allocate nothing and select the static buffer.
 * @param which 1 for 0x40000 bytes per buffer, 2 for 0x200000, anything else for the static buffer.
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
 * Swaps the two scratch buffers once a frame.
 * @behavior Exchanges curbuf and lastbuf, rewinds curbufat to the new current buffer and clears
 *   printfree.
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
 * Takes scratch space from the current frame buffer.
 * @behavior Advances curbufat and adds n to dballoc.
 * @param n Number of bytes.
 * @return Pointer to the space, valid until the buffer is reused two ticks later.
 * @hazard There is no bounds check against buflen.
 */
char *memdbAlloc(int n)
{
	char *p = curbufat;

	curbufat += n;
	dballoc += n;
	return p;
}

/**
 * Requests a scratch memory report from the debug menu.
 * @behavior Sets printfree.
 * @note memdbTick only clears the flag, so nothing is printed.
 */
void memdbPrintFree(void)
{
	printfree = 1;
}
