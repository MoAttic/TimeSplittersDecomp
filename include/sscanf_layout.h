#ifndef SSCANF_LAYOUT_H
#define SSCANF_LAYOUT_H

typedef struct {
	const char *p;
	int r;
	int w;
	short flags;
	short file;
	const char *base;
	int size;
	char pad[8];
	int (*read)(void *, char *, int);
	char reserved[12];
	char *unget;
	char unused[16];
	char *line;
	char tail[12];
	void *data;
} SscanfFILE;

extern void *sscanf_impure_ptr __asm__("_impure_ptr") __attribute__((section(".data")));

#endif
