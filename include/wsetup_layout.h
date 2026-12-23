#ifndef WSETUP_LAYOUT_H
#define WSETUP_LAYOUT_H

struct WsetupReent {
	char pad[56];
	int sdidinit;
};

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
	int (*seek)(void *, int, int);
	int (*close)(void *);
	unsigned char *ubase;
	int usize;
	unsigned char *up;
	int ur;
	unsigned char ubuf[3];
	unsigned char nbuf[1];
	unsigned char *lbase;
	int lsize;
	int blksize;
	int offset;
	struct WsetupReent *data;
} wsetupFILE;

struct WsetupReent;
extern struct WsetupReent *wsetup_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));
extern void wsetup__smakebuf(wsetupFILE *fp) __asm__("__smakebuf");

#endif
