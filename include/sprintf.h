#ifndef SPRINTF_H
#define SPRINTF_H

int _sprintf_r(int *reent, char *str, const char *fmt, ...);
int sprintf(char *str, const char *fmt, ...);

extern int *sprintf_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));

#endif
