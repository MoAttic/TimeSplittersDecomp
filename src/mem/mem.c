/* TimeSplitters (USA) v2.00, mem/mem.c. */
int mem_eternal_at __attribute__((section(".sdata"))) = 0;
int mem_eternal_end __attribute__((section(".sdata"))) = 0;
int mem_eternal_free __attribute__((section(".sdata"))) = 0;
int mem_level_at __attribute__((section(".sdata"))) = 0;
int mem_level_end __attribute__((section(".sdata"))) = 0;
int mem_level_free __attribute__((section(".sdata"))) = 0;
int mem_local_at __attribute__((section(".sdata"))) = 0;
int mem_allow_eter __attribute__((section(".sdata"))) = 1;
unsigned char *memBuffer __attribute__((section(".sdata"))) = 0;
int memBufferSize __attribute__((section(".sdata"))) = 0;

extern int restart;
extern void *memset(void *s, int c, unsigned int n);
extern void exit(int status);
void memRestart(void);

void memMark(unsigned char *from, unsigned char *to)
{
	while (from < to) {
#ifdef VERSION_US_1_1
		from[0] = 0;
		from[1] = 0;
		from[2] = 0;
		from[3] = 0;
		from[4] = 0;
		from[5] = 0;
		from[6] = 0;
		from[7] = 0;
#else
		from[0] = 'm';
		from[1] = 'e';
		from[2] = 'm';
		from[3] = '_';
		from[4] = 'm';
		from[5] = 'a';
		from[6] = 'r';
		from[7] = 'k';
#endif
		from += 8;
	}
}

int memCheck(unsigned char *from)
{
#ifdef VERSION_US_1_1
	if (from[0] != 0 || from[1] != 0 || from[2] != 0 || from[3] != 0
		|| from[4] != 0 || from[5] != 0 || from[6] != 0 || from[7] != 0) {
		return 0;
	}
	return 1;
#else
	if (from[0] != 'm' || from[1] != 'e' || from[2] != 'm' || from[3] != '_'
		|| from[4] != 'm' || from[5] != 'a' || from[6] != 'r' || from[7] != 'k') {
		return 0;
	}
	return 1;
#endif
}

void memMake(unsigned char *buf, int size)
{
	memBuffer = buf;
	memBufferSize = size;
	mem_eternal_at = (int)buf;
	mem_eternal_end = (int)(buf + 0x72b000);
	mem_eternal_free = mem_eternal_end - mem_eternal_at;
	mem_level_at = mem_eternal_end;
	mem_level_end = (int)(buf + size);
	mem_level_free = mem_level_end - mem_level_at;
	mem_local_at = mem_level_end;
	memMark((unsigned char *)mem_eternal_at, (unsigned char *)mem_eternal_end);
	memMark((unsigned char *)mem_level_at, (unsigned char *)mem_level_end);
}

void memRestart(void)
{
}

void memReset(void)
{
	unsigned char *lvl = memBuffer + 0x72b000;
	unsigned char *end = memBuffer + memBufferSize;
	mem_level_at = (int)lvl;
	mem_level_end = (int)end;
	mem_level_free = end - lvl;
	memset(lvl, 0, memBufferSize - 0x72b000);
	mem_local_at = mem_level_end;
	memMark((unsigned char *)mem_level_at, (unsigned char *)mem_level_end);
	memRestart();
}

void memEnd(void)
{
	if (!restart) {
		mem_level_at = 0;
		mem_level_end = 0;
		mem_level_free = 0;
		mem_local_at = 0;
	}
}

void *memAlloc(int size, int type)
{
	register void *ptr __asm__("$7");
	unsigned int *hdr;
	switch (type) {
	case 0: {
		int total = size + 16;
		int avail = mem_level_free;
		int base;
		if (avail < total)
			exit(1);
		base = mem_local_at - total;
		hdr = (unsigned int *)base;
		hdr[0] = 0x41434f4c;
		ptr = hdr + 4;
		hdr[1] = 0x4d454d4c;
		avail -= 16;
		avail -= size;
		__asm__("" : "+r"(avail));
		__asm__("" : : "r"(avail) : "memory");
		mem_local_at = base;
		hdr[2] = size;
		mem_level_free = avail;
		hdr[3] = (unsigned int)hdr;
		break;
	}
	case 1:
		if (mem_level_free < size)
			exit(1);
		ptr = (void *)mem_level_at;
		mem_level_free -= size;
		mem_level_at += size;
		break;
	case 2:
		if (mem_eternal_free < size)
			exit(1);
		ptr = (void *)mem_eternal_at;
		mem_eternal_free -= size;
		mem_eternal_at += size;
		break;
	default:
		ptr = 0;
	}
	return ptr;
}

void *memAllocAlign64(int size, int type)
{
	int d;
	switch (type) {
	case 1:
		d = ((mem_level_at + 63) & 0xffffffc0) - mem_level_at;
		mem_level_at += d;
		mem_level_free -= d;
		break;
	case 2:
		d = ((mem_eternal_at + 63) & 0xffffffc0) - mem_eternal_at;
		mem_eternal_at += d;
		mem_eternal_free -= d;
		break;
	}
	return memAlloc(size, type);
}

void memFree(void *ptr)
{
	unsigned int *hdr = (unsigned int *)ptr - 4;
	int size;
	if (hdr[0] != 0x41434f4cU || hdr[1] != 0x4d454d4cU) {
		exit(1);
	}
	if ((int)hdr[3] != mem_local_at) {
		exit(1);
	}
	size = hdr[2];
	{
		int adj = size + 16;
		mem_local_at = (int)hdr[3] + adj;
	}
	mem_level_free += size + 16;
	memMark((unsigned char *)hdr, (unsigned char *)ptr + size);
}

void memLocalFree(void)
{
	int freed = mem_level_end - mem_local_at;
	mem_local_at = mem_level_end;
	mem_level_free += freed;
}

int memGetFreeLevel(void)
{
	return mem_level_end - mem_level_at;
}

int memGetFreeEter(void)
{
	return mem_eternal_end - mem_eternal_at;
}

void memPrintFree(void)
{
}
