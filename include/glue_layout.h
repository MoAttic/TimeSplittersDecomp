#ifndef GLUE_LAYOUT_H
#define GLUE_LAYOUT_H

struct stat {
	unsigned int dev;
	unsigned int mode;
	char pad[64];
	long long blocks;
};

#endif
