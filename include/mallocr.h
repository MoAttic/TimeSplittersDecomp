#ifndef MALLOCR_H
#define MALLOCR_H

struct _reent;

void malloc_extend_top(struct _reent *r, unsigned int bytes);
void *_malloc_r(struct _reent *r, unsigned int bytes);
void _free_r(struct _reent *r, void *mem);
int _malloc_trim_r(struct _reent *r, unsigned int pad);
void *_calloc_r(struct _reent *r, unsigned int count, unsigned int size);
void *_realloc_r(struct _reent *r, void *mem, unsigned int request);
struct chunk;

extern struct chunk *__malloc_av_[258];
extern int __malloc_current_mallinfo[10];

#if defined(OBJECT_1)
extern char *__malloc_sbrk_base __attribute__((section(".data")));
#endif
#if defined(OBJECT_1)
extern unsigned long long __malloc_trim_threshold __attribute__((section(".data")));
#endif
#if defined(OBJECT_1)
extern unsigned long long __malloc_top_pad __attribute__((section(".data")));
#endif

#endif
