#include "../../include/ilink.h"
#include "../../include/joy.h"
#include "../../include/lv.h"
/**
 * Creates the link module. Does nothing because i.Link is not used.
 */
void ilinkMake(void)
{
}

/**
 * Connects the link. Does nothing.
 */
void ilinkConnect(void)
{
}



/**
 * Ticks the link, which only polls the joypads here.
 */
void ilinkTick(void)
{
	joyTick();
}

/**
 * Tells whether the game may tick.
 *
 * @return Always 1.
 */
int ilinkOKToTick(void)
{
	return 1;
}

/**
 * Gets the number of local players.
 *
 * @return The level player count.
 */
int ilinkGetNumLocalPlayers(void)
{
	return lvnumplayers;
}

/**
 * Sets the number of local players. Does nothing.
 *
 * @param n Requested count, ignored.
 */
void ilinkSetNumLocalPlayers(int n)
{
}

/**
 * Gets the first local player number.
 *
 * @return Always 0.
 */
int ilinkGetStartLocalPlayerNum(void)
{
	return 0;
}

/**
 * Tells whether this is a link game.
 *
 * @return Always 0.
 */
int ilinkIsILinkGame(void)
{
	return 0;
}

/**
 * Sets the integer frame count. Does nothing.
 *
 * @param n Frame count, ignored.
 */
void ilinkSetFramesi(int n)
{
}

/**
 * Empty marker function that splits the text and data sections of the link.
 */
void textDataSplit(void)
{
}
