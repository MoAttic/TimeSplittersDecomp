typedef struct {
	char pad[12];
	short flags;
	char pad2[74];
} FILE;

struct glue {
	struct glue *next;
	int niobs;
	FILE *iobs;
};

struct _reent {
	char pad[472];
	struct glue sglue;
};

int _fwalk(struct _reent *ptr, int (*function)(FILE *))
{
	FILE *fp;
	int n, ret = 0;
	struct glue *g;

	for (g = &ptr->sglue; g != 0; g = g->next)
		for (fp = g->iobs, n = g->niobs; --n >= 0; fp++)
			if (fp->flags != 0)
				ret |= (*function)(fp);
	return ret;
}

/* The program leaves four bytes after the code of this unit. */
__asm__(".text\n.word 0");
