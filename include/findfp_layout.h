#ifndef FINDFP_LAYOUT_H
#define FINDFP_LAYOUT_H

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
	struct FindfpReent *data;
} FindfpFILE;

struct glue {
	struct glue *next;
	int niobs;
	FindfpFILE *iobs;
};

struct FindfpReent {
	int err;
	char pad[52];
	int sdidinit;
	void (*cleanup)(struct FindfpReent *);
	char pad2[408];
	struct glue sglue;
	FindfpFILE sf[3];
};

#endif
