#ifndef ASSERT_H
#define ASSERT_H

void __assert(const char *file, int line, const char *failedexpr);

struct _reent;
extern struct _reent *_impure_ptr __attribute__((section(".data")));

#endif
