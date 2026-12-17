extern char *memAlloc(int size, int flags);

int printfree __attribute__((section(".sdata"))) = 0;
int buflen __attribute__((section(".sdata"))) = 0;
char *memdbbuffer __attribute__((section(".sdata"))) = 0;
int dballoc __attribute__((section(".sdata"))) = 0;
char *curbuf __attribute__((section(".sbss")));
char *lastbuf __attribute__((section(".sbss")));
char *curbufat __attribute__((section(".sbss")));
char dbuf[20496] __attribute__((section(".bss")));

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

char *memdbAlloc(int n)
{
	char *p = curbufat;

	curbufat += n;
	dballoc += n;
	return p;
}

void memdbPrintFree(void)
{
	printfree = 1;
}
