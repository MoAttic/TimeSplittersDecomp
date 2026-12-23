#ifndef LOADING_LAYOUT_H
#define LOADING_LAYOUT_H

typedef struct {
	int pad0[16];
	int level;
	int pad1[3];
	int pad2[8];
} LoadingDemoStart;

typedef struct {
	int pad0;
	int x, y, w, h;
} LoadingPlayer;

typedef struct {
	int pad0[2];
	int centrex;
	int pad1[3];
	int bottom;
	int centrey;
} LoadRect;

typedef struct {
	int pad0[5];
	int tex;
} TexName;

#ifdef VERSION_EU
typedef struct {
	int pad[3];
	int h;
} MenuFont;
#endif

#endif
