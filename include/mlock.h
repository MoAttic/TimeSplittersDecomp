#ifndef MLOCK_H
#define MLOCK_H

void __malloc_lock(void *reent);
void __malloc_unlock(void *reent);

#endif
