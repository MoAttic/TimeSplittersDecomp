#ifndef MALLOCR_H
#define MALLOCR_H

struct _reent;

void malloc_extend_top(struct _reent *r, unsigned int bytes);
void *_malloc_r(struct _reent *r, unsigned int bytes);
void _free_r(struct _reent *r, void *mem);
int _malloc_trim_r(struct _reent *r, unsigned int pad);
void *_calloc_r(struct _reent *r, unsigned int count, unsigned int size);
void *_realloc_r(struct _reent *r, void *mem, unsigned int request);

#endif
