#ifndef VFPRINTF_LAYOUT_H
#define VFPRINTF_LAYOUT_H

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
	struct VfprintfReent *data;
} VfprintfFILE;

struct VfprintfReent {
	char pad[56];
	int sdidinit;
};

#endif
