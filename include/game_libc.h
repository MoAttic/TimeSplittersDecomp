#ifndef GAME_LIBC_H
#define GAME_LIBC_H

extern void FlushCache(int mode);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern char *strchr(const char *, int);
extern char *strcpy(char *dst, const char *src);
extern int strncmp(const char *, const char *, unsigned int);
extern char *strncpy(char *dst, const char *src, unsigned int n);

typedef struct {
	unsigned char *p;
	int r;
} freadFILE;

extern int fread__srefill(freadFILE *fp) __asm__("__srefill");

#endif
