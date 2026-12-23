#ifndef IMAGE_H
#define IMAGE_H

#include "image_layout.h"

void imageLoad(char *filename, Image *img);
void imageLoadFromMem(void *data, Image *img);

extern unsigned char scratchbuffer[];

extern int imageFileSize(const char *filename) __asm__("fileSize");
extern void imageFileLoadTo(const char *filename, void *buf, int size) __asm__("fileLoadTo");
extern void imageBcopy(const void *src, void *dst, int len) __asm__("bcopy");
extern void *imageMemAlloc(unsigned int size, int align) __asm__("memAlloc");
extern void imageMemFree(void *ptr) __asm__("memFree");

#endif
