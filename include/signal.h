#ifndef SIGNAL_H
#define SIGNAL_H

int raise(int number);
int _init_signal(void);
int __sigtramp(int number);

struct _reent;

#endif
