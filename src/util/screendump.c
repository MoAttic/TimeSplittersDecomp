/* Section attributes keep the zero values in the data sections, as the program has them. */
char gs_simage[0x70] __attribute__((section(".data")));
int frame1 __attribute__((section(".sdata")));
int frame2 __attribute__((section(".sdata")));
int outfile __attribute__((section(".sdata")));

void screenDumpGetFrame1(void)
{
}

void screenDumpGetFrame2(void)
{
}

void screenDumpSave(void)
{
}

void zbDump(void)
{
}
