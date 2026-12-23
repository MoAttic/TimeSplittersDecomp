#ifndef INFLATE_H
#define INFLATE_H

struct huft;

void *AllocMem(unsigned int size);
void AllocReset(void);
int huft_build(unsigned int *b, unsigned int n, unsigned int s, unsigned short *d, unsigned short *e, struct huft **t, int *m);
int inflate_codes(void *tlp, void *tdp, int bl, int bd);
int inflate_stored(void);
int inflate_fixed(void);
int inflate_dynamic(void);
int inflate_block(int *last);
void FlushOut(void);
void GetHeader(void);
int Inflate(void);
int fileInflate(unsigned char *in, int len, unsigned char *out);

#endif
