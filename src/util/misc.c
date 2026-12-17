extern int vsprintf(char *buf, char *fmt, char *ap);
char *vafmt(char *fmt, ...)
{
	static char string[1024];
	char *ap;

	ap = (char *)__builtin_next_arg(fmt) - 56;
	vsprintf(string, fmt, ap);
	return string;
}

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
