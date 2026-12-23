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

#endif
