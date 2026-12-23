#ifndef FFLUSH_LAYOUT_H
#define FFLUSH_LAYOUT_H

typedef struct {
	unsigned char *p;
	int r;
	int w;
	short flags;
	short file;
	unsigned char *base;
	int size;
	int lbfsize;
	void *cookie;
	int (*read)(void *, char *, int);
	int (*write)(void *, const char *, int);
	char pad[44];
	struct FflushReent *data;
} FILE;

struct FflushReent {
	char pad[56];
	int sdidinit;
};

struct FflushReent;
extern struct FflushReent *fflush_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));

#endif
