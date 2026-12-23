#ifndef MAKEBUF_LAYOUT_H
#define MAKEBUF_LAYOUT_H

struct MakebufReent {
	char pad[60];
	void (*cleanup)(struct MakebufReent *);
};

typedef struct {
	int dev;
	int mode;
	char pad[104];
} MakebufStat;

#endif
