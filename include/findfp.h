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

struct FindfpReent;
extern struct FindfpReent *findfp_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));

#endif
