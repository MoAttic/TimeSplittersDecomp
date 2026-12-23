#ifndef MALLOC_H
#define MALLOC_H

void *malloc(unsigned long n);
void free(void *p);

extern int *malloc_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));
extern void *malloc_malloc_r(int *reent, unsigned long n) __asm__("_malloc_r");
extern void malloc_free_r(int *reent, void *p) __asm__("_free_r");

#endif
