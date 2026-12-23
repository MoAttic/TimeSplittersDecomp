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

typedef struct {
	int unk00;
	int unk04;
	int unk08;
	int vram;
	unsigned short unk10;
	unsigned short z;
	int unk14;
} ZBPoint;

typedef struct {
	int unk00;
	int unk04;
	int unk08;
	float x;
	float y;
	int size;
	unsigned int col;
} Glow;

typedef struct {
	int unk00;
	int unk04;
	float x;
	float y;
	float z;
	int unk14;
} FlareFx;

typedef struct {
	int unk00;
	int unk04;
	float x, y, z;
	float dx, dy, dz;
} Torch;

typedef unsigned long GSWord;

typedef struct { unsigned int tag[4]; GSWord data[12]; } ImagePacket;

typedef unsigned int ImageQuad __attribute__((mode(TI)));

typedef struct {
	int count;
	float offset[10], scale[10];
	int tex[10];
	float rgb[10][3];
} FlareData;

typedef struct { unsigned short w, h; int pad[9]; } GlowTexInfo;

typedef struct { int pad; GlowTexInfo *texinfos; } GlowTexBuffer;

#endif
