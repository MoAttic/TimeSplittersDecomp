#ifndef FRONTFX_LAYOUT_H
#define FRONTFX_LAYOUT_H

typedef struct {
	unsigned short w;
	unsigned short h;
	unsigned char pad[36];
} FrontTexInfo;

typedef struct {
	int pad[5];
	int id;
} FrontTexture;

typedef struct {
	int pad;
	FrontTexInfo *texinfos;
} FrontTexBuf;
typedef struct {
	int count;
	float offset[6];
	float scale[6];
	int tex[6];
	float colour[6][3];
} FrontFlares;
typedef struct {
	int id;
	float start, end;
	float x, y, tx, ty;
	float rgba[4], target[4];
} LogoLayer;
typedef struct {
	unsigned short qwc;
	unsigned char pad, id;
	unsigned int next, reserved[2];
} WaveTag;

#endif
