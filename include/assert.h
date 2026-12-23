#ifndef ASSERT_H
#define ASSERT_H

void __assert(const char *file, int line, const char *failedexpr);
void gameAssertFail(void);

struct _reent;
extern struct _reent *assert_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));

#endif
