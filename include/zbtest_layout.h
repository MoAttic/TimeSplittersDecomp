#ifndef ZBTEST_LAYOUT_H
#define ZBTEST_LAYOUT_H

typedef struct {
	int pad[8];
	void *inst;
	int pad2[3];
	float x, y, z;
	int pad3[3];
	float dx, dy;
	int pad4[2];
	float dz;
} TorchProp;

typedef struct {
	int player;
	int tagA;
	int tagB;
	int vram;
	unsigned short prevDepth;
	unsigned short z;
	int weight;
} ZBPoint;

typedef struct {
	int player;
	int tagA;
	int tagB;
	float x;
	float y;
	int size;
	unsigned int col;
} Glow;

typedef struct {
	int player;
	int tagA;
	float x;
	float y;
	float z;
	int weight;
} FlareFx;

typedef struct {
	int player;
	int tagA;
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
