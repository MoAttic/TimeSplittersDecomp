#ifndef INFLATE_H
#define INFLATE_H

struct huft;

void *allocMem(unsigned int size);
void allocReset(void);
int huftBuild(unsigned int *b, unsigned int n, unsigned int s, unsigned short *d, unsigned short *e, struct huft **t, int *m);
int inflateCodes(void *tlp, void *tdp, int bl, int bd);
int inflateStored(void);
int inflateFixed(void);
int inflateDynamic(void);
int inflateBlock(int *last);
void flushOut(void);
void getHeader(void);
int inflateData(void);
int fileInflate(unsigned char *in, int len, unsigned char *out);

extern unsigned int bk;
extern unsigned char *bufferout;
extern int bytes_out;
extern unsigned char *inbuf;
extern int inptr;
extern unsigned int insize;
extern unsigned int outcnt;
extern unsigned char *slide;
extern unsigned int spadalloc;

extern unsigned char scratchbuffer[];
extern unsigned int bb;
#endif
