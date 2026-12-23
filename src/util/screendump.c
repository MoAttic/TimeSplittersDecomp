#include "../../include/screendump.h" /* Section attributes keep the zero values in the data sections, as the program has them. */
char gs_simage[0x70] __attribute__((section(".data")));
int frame1 __attribute__((section(".sdata")));
int frame2 __attribute__((section(".sdata")));
int outfile __attribute__((section(".sdata")));

/**
 * Grabs the first frame for a screen dump. Does nothing.
 */
void screenDumpGetFrame1(void)
{
}

/**
 * Grabs the second frame for a screen dump. Does nothing.
 */
void screenDumpGetFrame2(void)
{
}

/**
 * Saves a screen dump. Does nothing.
 */
void screenDumpSave(void)
{
}

/**
 * Dumps the depth buffer. Does nothing.
 */
void zbDump(void)
{
}
