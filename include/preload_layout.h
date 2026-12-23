#ifndef PRELOAD_LAYOUT_H
#define PRELOAD_LAYOUT_H

typedef struct Preload {
	int type;
	struct Preload *next;
	int sector;
	void *name;
	void *arg;
	int loaded;
} Preload;

#endif
