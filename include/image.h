#ifndef IMAGE_H
#define IMAGE_H

#include "image_layout.h"

void ImageLoad(char *filename, Image *img);
void ImageLoadFromMem(void *data, Image *img);

#endif
