#ifndef UNGETC_LAYOUT_H
#define UNGETC_LAYOUT_H

struct UngetcReent {
	char pad[56];
	int sdidinit;
};

#endif
