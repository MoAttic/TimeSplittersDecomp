#include "../../include/rnd.h" /* TimeSplitters (USA) v2.00, util/rnd.c. */
unsigned long long newrndseedval __attribute__((section(".sdata"))) = 0x21454a53ULL;
int rndcount __attribute__((section(".sdata"))) = 0;

extern unsigned int newrnd2(void);

/**
 * Advances the 64 bit generator and returns the next value. Uses inline assembly for the multiply.
 *
 * @return The next random value.
 */
unsigned int newrnd2(void)
{
	register unsigned long long *p __asm__("$2") = &newrndseedval;
	register unsigned long long r __asm__("$7");
	__asm__ __volatile__(
		"ld $7,0(%1)\n"
		"dsll32 $9,$7,31\n"
		"dsrl $9,$9,31\n"
		"dsll $8,$7,31\n"
		"dsrl32 $8,$8,0\n"
		"or $9,$9,$8\n"
		"dsll32 $7,$7,12\n"
		"dsrl32 $7,$7,0\n"
		"xor $9,$9,$7\n"
		"dsrl $7,$9,20\n"
		"andi $7,$7,0xfff\n"
		"xor $7,$7,$9\n"
		"sd $7,0(%1)\n"
		: "=r"(r) : "r"(p) : "$8", "$9", "memory");
	return r;
}

/**
 * Gets the next random number and counts the call.
 *
 * @return The next random value.
 */
unsigned int newrnd(void)
{
	unsigned int n = rndcount + 1;
	rndcount = n;
	return newrnd2();
}

/**
 * Seeds the random generator and resets the call count.
 *
 * @param seed Seed value.
 */
void newrndseed(unsigned int seed)
{
	rndcount = 0;
	newrndseedval = (unsigned long long)seed + 1;
}
