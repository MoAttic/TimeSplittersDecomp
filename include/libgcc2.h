#ifndef LIBGCC2_H
#define LIBGCC2_H

void __do_global_dtors(void);
void __do_global_ctors(void);
void __main(void);
unsigned long long __udivdi3(unsigned long long x, unsigned long long y);
long long __divdi3(long long dividend, long long divisor);
void exit(int status);
unsigned long long __fixunsdfdi(double value);
double __floatdidf(long long value);
long long __moddi3(long long dividend, long long divisor);
long long __muldi3(long long x, long long y);
long long __fixdfdi(double value);
void _exit(int status);

#ifdef OBJECT_0
typedef void (*initializer)(void);
#endif

#ifdef OBJECT_0
extern initializer __DTOR_LIST__[];
#endif
#ifdef OBJECT_0
extern initializer __CTOR_LIST__[];
#endif

#endif
