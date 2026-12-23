#ifndef REFILL_LAYOUT_H
#define REFILL_LAYOUT_H

struct RefillReent {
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
	long (*seek)(void *, long, int);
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
	struct RefillReent *data;
} refillFILE;

struct RefillReent;
extern struct RefillReent *refill_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));
extern void refill__smakebuf(refillFILE *fp) __asm__("__smakebuf");
extern int refillFflush(refillFILE *fp) __asm__("fflush");

#endif
