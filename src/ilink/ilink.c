#include "../../include/ilink.h"
#include "../../include/joy.h"
#include "../../include/lv.h"
/**
 * Creation hook of the i.Link module.
 *
 * @behavior Does nothing.
 */
void ilinkMake(void)
{
}

/**
 * Connection hook of the link, called for the link command line option.
 *
 * @behavior Does nothing.
 */
void ilinkConnect(void)
{
}



/**
 * Services the link once, which here only means the joypads.
 *
 * @behavior Calls joyTick.
 */
void ilinkTick(void)
{
	joyTick();
}

/**
 * Tells the main loop whether the game may advance a frame.
 *
 * @behavior Has no side effects and never makes the caller wait.
 * @return Always 1.
 */
int ilinkOKToTick(void)
{
	return 1;
}

/**
 * Gets the number of players on this console.
 *
 * @behavior Reads lvnumplayers.
 * @return The level player count.
 */
int ilinkGetNumLocalPlayers(void)
{
	return lvnumplayers;
}

/**
 * Hook for setting the number of players on this console.
 *
 * @behavior Does nothing.
 * @param n Requested count, ignored.
 */
void ilinkSetNumLocalPlayers(int n)
{
}

/**
 * Gets the number of the first player on this console.
 *
 * @behavior Has no side effects.
 * @return Always 0.
 */
int ilinkGetStartLocalPlayerNum(void)
{
	return 0;
}

/**
 * Tells whether this is a link game.
 *
 * @behavior Has no side effects.
 * @return Always 0.
 */
int ilinkIsILinkGame(void)
{
	return 0;
}

/**
 * Hook that shares the frame step over the link.
 *
 * @behavior Does nothing.
 * @param n Integer frame step of this tick, ignored.
 */
void ilinkSetFramesi(int n)
{
}

/**
 * Empty marker whose address splits code pointers from data pointers.
 *
 * @behavior Does nothing when called. menu.c treats a pointer value above this address as not being
 * a function.
 */
void textDataSplit(void)
{
}
