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

/**
 * Allocates the demo header buffer.
 *
 * @note Exits when the allocation fails.
 */
void demoMakeHeader(void)
{
	demoheader = memAlloc(112, 1);
	if (demoheader == 0)
		exit(-1);
}

/**
 * Builds the file path of a demo recording.
 *
 * @param n Demo number.
 * @return Path in the shared format buffer.
 * @note eu uses the pal demo file names.
 */
char *demoFileName(int n)
{
#ifdef VERSION_EU
	return vafmt("host0:game/demos/paldemo%02d.raw", n);
#else
	return vafmt("host0:game/demos/demo%02d.raw", n);
#endif
}

/**
 * Loads a demo recording and starts its playback.
 *
 * @param n Demo number.
 */
void demoLoad(int n)
{
	int size;
	int *file = fileLoad(demoFileName(n), 1, &size);

	demoheader = file;
	replayReset(1, *file, file, size);
}

/**
 * Gets the header of the loaded demo.
 *
 * @return Pointer to the demo header.
 */
int *demoGetHeader(void)
{
	return demoheader;
}

/**
 * Starts a game session that plays a demo.
 *
 * @param n Demo number.
 */
void demoStart(int n)
{
	DemoStart start;

	memset(&start, 0, 112);
	start.field40 = n;
	start.field50 = 8192;
	gameDeferedReset(&start);
}

/**
 * Ends demo playback by switching the game state to leaving the level.
 */
void demoEnd(void)
{
	gamestate = 5;
}

/* The program leaves four more bytes after demoheader in this unit. */
__asm__(".section .sdata\n.space 4\n.previous");
