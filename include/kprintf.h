#ifndef KPRINTF_H
#define KPRINTF_H

int kputchar(int c);
void deci2Putchar(int c);
void serialPutchar(int c);
int ftoi(unsigned long long bits);
double itof(long long input);
int _printf(const char *format, char *input);
int kprintf(const char *fmt, ...);
int scePrintf(const char *fmt, ...);
extern char linebuf[128];
extern const char mantissa[], positivePower[], negativePower[];

typedef unsigned long long real_bits;

extern int lineCount __attribute__((section(".data")));
extern void (*_putchar)(int) __attribute__((section(".data")));
extern void (*putOctal)(int) __attribute__((section(".data")));
extern void (*putHex)(int) __attribute__((section(".data")));
extern void (*putSign)(int) __attribute__((section(".data")));
extern void (*putDecimal)(int) __attribute__((section(".data")));
extern void (*putUnsigned)(int) __attribute__((section(".data")));
extern void (*putZero)(int) __attribute__((section(".data")));
extern void (*putEmpty)(int) __attribute__((section(".data")));
extern void (*putString)(int) __attribute__((section(".data")));
extern void (*putChar)(int) __attribute__((section(".data")));
extern void (*putLiteral)(int) __attribute__((section(".data")));
extern const real_bits tenth;
extern const real_bits smallScale;
extern const real_bits lowerLimit;
extern const real_bits largeScale;

#endif
