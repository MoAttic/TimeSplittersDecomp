#ifndef SIGNAL_H
#define SIGNAL_H

int raise(int number);
int _init_signal(void);
int __sigtramp(int number);

struct _reent;
extern struct _reent *signal_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));

#endif
