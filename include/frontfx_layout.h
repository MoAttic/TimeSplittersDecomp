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

#endif
