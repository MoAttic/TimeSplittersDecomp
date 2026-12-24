#ifndef DEMO_LAYOUT_H
#define DEMO_LAYOUT_H

/**
 * Game parameter block, 112 bytes, that demoStart builds on the stack to start a level for demo playback.
 * @behavior demoStart zeroes it, sets two words and passes it to gameDeferedReset, which copies it as GameGameParms. It
 * does not outlive the call.
 */
typedef struct {
	/** Left zero; corresponds to the player counts, teams and values of the game parameters. */
	int pad0[16];
	/** Level number to start (the levelnum word of the game parameters); demoStart stores the demo number here. */
	int levelIndex;
	/** Left zero; challenge, game type and difficulty. */
	int pad1[3];
	/** Game flag word; set to 0x2000, which the game reset tests to set up demo play. */
	int flagBits;
	/** Left zero; the remaining time, score and team words. */
	int pad2[7];
} DemoStart;

#endif
