#ifndef GAME_LIBC_H
#define GAME_LIBC_H

extern void FlushCache(int mode);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern char *strchr(const char *, int);
extern char *strcpy(char *dst, const char *src);
extern int strncmp(const char *, const char *, unsigned int);
extern char *strncpy(char *dst, const char *src, unsigned int n);

/**
 * The first two members of a stdio stream, the read pointer and unread count, as fread needs them.
 * @behavior A view of a C library FILE owned by the stdio layer. fread copies from the buffer and calls __srefill to
 * replenish it.
 */
typedef struct {
	/** Next unread byte in the stream buffer; advanced as data is copied. */
	unsigned char *p;
	/** Number of unread bytes left in the buffer. fread treats a negative value as 0. */
	int r;
} freadFILE;


#endif
