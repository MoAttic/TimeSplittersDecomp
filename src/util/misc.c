#include "../../include/misc.h"
#include "../../include/libc_stdio.h"
/**
 * Formats a printf-style message into one shared static buffer.
 *
 * @behavior Runs vsprintf on the variadic arguments and overwrites the 1024 byte buffer.
 * @param fmt printf format string. The formatted result MUST fit in 1024 bytes with its
 *   terminator.
 * @return The shared buffer. Its text is valid until the next call.
 * @hazard The length is not checked, so a longer result writes past the buffer.
 */
char *vafmt(char *fmt, ...)
{
	static char string[1024];
	char *ap;

	ap = (char *)__builtin_next_arg(fmt) - 56;
	vsprintf(string, fmt, ap);
	return string;
}

/**
 * Finds the exponent of the smallest power of two that is not below a value.
 *
 * @behavior Counts the right shifts needed to clear n - 1. No side effects.
 * @param n Value to cover. It MUST be 1 or more.
 * @return The exponent e with (1 << e) >= n, so 0 for an n of 1.
 * @hazard An n of 0 or less makes n - 1 negative, which never shifts down to 0, so the loop does
 *   not end.
 */
int powerOf2(int n)
{
	int r = 0;

	n--;
	while (n) {
		n >>= 1;
		r++;
	}
	return r;
}






/**
 * Ranks items by key from highest to lowest without moving them.
 *
 * @behavior Picks the largest unused key n times and writes pointers to out. Equal keys keep
 *   their input order. The items are not changed.
 * @param items Array of n items to rank.
 * @param out Receives n pointers into items in rank order. It MUST have room for n pointers.
 * @param n Number of items. It sizes a stack array.
 * @note A key equal to the smallest int is never picked, and items[0] is written in its place.
 */
void bubbleSort(SortItem *items, SortItem **out, int n)
{
	unsigned char used[n];
	int i, j, best, max;

	for (i = 0; i < n; i++)
		used[i] = 0;
	for (i = 0; i < n; i++) {
		max = 0x80000000;
		best = 0;
		for (j = 0; j < n; j++) {
			if (!used[j] && items[j].key > max) {
				max = items[j].key;
				best = j;
			}
		}
		out[i] = &items[best];
		used[best] = 1;
	}
}
