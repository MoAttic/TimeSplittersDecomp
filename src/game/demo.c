#include "../../include/demo.h"
#include "../../include/demo_layout.h"
#include "../../include/libgcc2.h"
#include "../../include/mem.h"
#include "../../include/misc.h"
#include "../../include/fx.h"

#include "../../include/file.h"
#include "../../include/joy.h"
#include "../../include/game.h"

static int *demoheader __attribute__((section(".sdata"))) = 0;

/**
 * Allocates the demo header buffer.
 *
 * @behavior Allocates 112 bytes and keeps the pointer as the demo header.
 * @note Exits the program when the allocation fails.
 */
void demoMakeHeader(void)
{
	demoheader = memAlloc(112, 1);
	if (demoheader == 0)
		exit(-1);
}

/**
 * Builds the host file path of a demo recording.
 *
 * @behavior Formats the path with vafmt. eu uses the paldemo names.
 * @param n Demo number, written with two digits.
 * @return The path in the shared format buffer, valid until the next vafmt call.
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
 * Loads a demo recording and arms replay playback.
 *
 * @behavior Loads the file, keeps its start as the demo header and calls replayReset in playback
 *   mode with the first word of the file.
 * @param n Demo number. Its file MUST exist.
 * @note The loaded file replaces the pointer demoMakeHeader allocated.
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
 * @behavior Reads the header pointer. No side effects.
 * @return The header, which starts with the recorded game parameters.
 */
int *demoGetHeader(void)
{
	return demoheader;
}

/**
 * Requests a game session that plays a demo.
 *
 * @behavior Calls gameDeferedReset with the demo flag 0x2000 and the demo number in place of the
 *   level.
 * @param n Demo number.
 */
void demoStart(int n)
{
	DemoStart start;

	memset(&start, 0, 112);
	start.levelIndex = n;
	start.flagBits = 8192;
	gameDeferedReset(&start);
}

/**
 * Ends demo playback.
 *
 * @behavior Sets gamestate to 5, leaving the level.
 */
void demoEnd(void)
{
	gamestate = 5;
}

/* The program leaves four more bytes after demoheader in this unit. */
__asm__(".section .sdata\n.space 4\n.previous");
