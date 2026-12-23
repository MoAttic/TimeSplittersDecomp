#include "../../include/misc.h"
extern int vsprintf(char *buf, char *fmt, char *ap);
/**
 * Formats a message with printf rules into one shared buffer. Quirk: the result is overwritten by
 * the next call and holds at most 1024 characters.
 *
 * @param fmt Format string, followed by the format arguments.
 * @return The shared buffer.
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
 * Gets the exponent of the smallest power of two that holds a value.
 *
 * @param n Value to fit.
 * @return The exponent.
 */
int PowerOf2(int n)
{
	int r = 0;

	n--;
	while (n) {
		n >>= 1;
		r++;
	}
	return r;
}

typedef struct {
	int key;
	int pad;
} SortItem;

/**
 * Sorts items by key from highest to lowest. Writes pointers to the items and leaves the items in
 * place.
 *
 * @param items Items to sort.
 * @param out Receives pointers to the items in order.
 * @param n Number of items.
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
