#ifndef UNGETC_LAYOUT_H
#define UNGETC_LAYOUT_H

struct UngetcReent {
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
	struct UngetcReent *data;
} ungetcFILE;

struct UngetcReent;
extern struct UngetcReent *ungetc_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));
extern int ungetcFflush(ungetcFILE *fp) __asm__("fflush");

#endif
