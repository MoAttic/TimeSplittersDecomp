#ifndef PRINTF_LAYOUT_H
#define PRINTF_LAYOUT_H

typedef struct {
	char pad[84];
	void *data;
} PrintfFILE;

typedef char *va_list;

struct _reent;
extern struct _reent *printf_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));
extern int printf_vfprintf_r(struct _reent *r, PrintfFILE *fp, const char *fmt, va_list ap) __asm__("_vfprintf_r");

#endif
