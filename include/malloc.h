#ifndef MALLOC_H
#define MALLOC_H

void *malloc(unsigned long n);
void free(void *p);

extern int *_impure_ptr __attribute__((section(".data")));

#endif
