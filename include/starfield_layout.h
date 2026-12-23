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

#endif
