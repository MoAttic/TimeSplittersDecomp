#ifndef VSPRINTF_LAYOUT_H
#define VSPRINTF_LAYOUT_H

typedef struct {
	char *p;
	int r;
	int w;
	short flags;
	short file;
	char *base;
	int size;
	char pad[60];
	void *data;
} VsprintfFILE;

extern int *vsprintf_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));

#endif
