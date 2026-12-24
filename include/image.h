#ifndef IMAGE_H
#define IMAGE_H

#include "image_layout.h"
#include "mem.h"
#include "file.h"

void imageLoad(char *filename, Image *img);
void imageLoadFromMem(void *data, Image *img);

extern unsigned char scratchbuffer[];

#endif
