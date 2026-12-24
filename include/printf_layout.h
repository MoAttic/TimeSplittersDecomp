#ifndef PRINTF_LAYOUT_H
#define PRINTF_LAYOUT_H

typedef struct {
	char pad[84];
	void *data;
} PrintfFILE;

typedef char *va_list;

struct _reent;
extern struct _reent *_impure_ptr __attribute__((section(".data")));

#endif
