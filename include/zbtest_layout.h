#ifndef ZBTEST_LAYOUT_H
#define ZBTEST_LAYOUT_H

typedef struct {
	int pad[8];
	void *unk20;
	int pad2[3];
	float x, y, z;
	int pad3[3];
	float dx, dy;
	int pad4[2];
	float dz;
} TorchProp;

#endif
