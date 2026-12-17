typedef struct {
	int pad0[16];
	int field40;
	int pad1[3];
	int field50;
	int pad2[7];
} DemoStart;

extern int gamestate;
extern int *memAlloc(int size, int flags);
extern void exit(int status);
extern void *memset(void *p, int c, int n);
extern char *vafmt(char *fmt, ...);
extern int *fileLoad(char *name, int flags, int *size);
extern void replayReset(int mode, int first, int *data, int size);
extern void gameDeferedReset(DemoStart *start);

static int *demoheader __attribute__((section(".sdata"))) = 0;

void demoMakeHeader(void)
{
	demoheader = memAlloc(112, 1);
	if (demoheader == 0)
		exit(-1);
}

char *demoFileName(int n)
{
#ifdef VERSION_EU
	return vafmt("host0:game/demos/paldemo%02d.raw", n);
#else
	return vafmt("host0:game/demos/demo%02d.raw", n);
#endif
}

void demoLoad(int n)
{
	int size;
	int *file = fileLoad(demoFileName(n), 1, &size);

	demoheader = file;
	replayReset(1, *file, file, size);
}

int *demoGetHeader(void)
{
	return demoheader;
}

void demoStart(int n)
{
	DemoStart start;

	memset(&start, 0, 112);
	start.field40 = n;
	start.field50 = 8192;
	gameDeferedReset(&start);
}

void demoEnd(void)
{
	gamestate = 5;
}

/* The program leaves four more bytes after demoheader in this unit. */
__asm__(".section .sdata\n.space 4\n.previous");
