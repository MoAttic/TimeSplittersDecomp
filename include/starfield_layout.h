#ifndef STARFIELD_LAYOUT_H
#define STARFIELD_LAYOUT_H

typedef struct {
	int pad[5], tex;
} StarTexture;

typedef union {
	float v[6];
	struct {
		float pad[5];
		unsigned int col;
	} data;
} Fire;

typedef struct {
	int pad[65];
	float fov;
	int rest[374];
	float *projection, *view;
} StarPlayer;

typedef struct {
	float x;
	float y;
	float z;
	float dx;
	float dy;
	float dz;
	unsigned int col;
} Star;

typedef struct {
	unsigned short qwc;
	unsigned char pad, id;
	unsigned int next, rest[2];
} DmaTag;

typedef struct {
	int x0, x1, xc, w, hw, y0, y1, yc, h, hh;
} StarWindow;

typedef struct { float xyz[3]; } StarOrigin;

#endif
