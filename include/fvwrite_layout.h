#ifndef FVWRITE_LAYOUT_H
#define FVWRITE_LAYOUT_H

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
	struct _reent *data;
} FvwriteFILE;

#endif
