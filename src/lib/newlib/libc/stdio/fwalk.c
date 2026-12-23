#include "../../../../../include/fwalk_layout.h"
#include "../../../../../include/fwalk.h"


int _fwalk(struct FwalkReent *ptr, int (*function)(FwalkFILE *))
{
	FwalkFILE *fp;
	int n, ret = 0;
	struct FwalkGlue *g;

	for (g = &ptr->sglue; g != 0; g = g->next)
		for (fp = g->iobs, n = g->niobs; --n >= 0; fp++)
			if (fp->flags != 0)
				ret |= (*function)(fp);
	return ret;
}

/* The program leaves four bytes after the code of this unit. */
__asm__(".text\n.word 0");
