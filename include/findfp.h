#ifndef FINDFP_H
#define FINDFP_H

#include "findfp_layout.h"

struct FindfpReent;
struct glue;

void std(FindfpFILE *ptr, int flags, int file, struct FindfpReent *data);
struct glue *__sfmoreglue(struct FindfpReent *d, int n);
FindfpFILE *__sfp(struct FindfpReent *d);
void _cleanup_r(struct FindfpReent *d);
void _cleanup(void);
void __sinit(struct FindfpReent *s);

#endif
