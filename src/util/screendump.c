#include "../../include/screendump.h" /* Section attributes keep the zero values in the data sections, as the program has them. */
char gs_simage[0x70] __attribute__((section(".data")));
int frame1 __attribute__((section(".sdata")));
int frame2 __attribute__((section(".sdata")));
int outfile __attribute__((section(".sdata")));

/**
 * Holds the place of the first frame grab of a screen dump.
 *
 * @behavior Does nothing.
 */
void screenDumpGetFrame1(void)
{
}

/**
 * Holds the place of the second frame grab of a screen dump.
 *
 * @behavior Does nothing.
 */
void screenDumpGetFrame2(void)
{
}

/**
 * Holds the place of saving a screen dump.
 *
 * @behavior Does nothing.
 */
void screenDumpSave(void)
{
}

/**
 * Holds the place of a depth buffer dump.
 *
 * @behavior Does nothing.
 */
void zbDump(void)
{
}
