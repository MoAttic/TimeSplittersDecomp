#ifndef ASSERT_H
#define ASSERT_H

void __assert(const char *file, int line, const char *failedexpr);
void gameAssertFail(void);

#endif
