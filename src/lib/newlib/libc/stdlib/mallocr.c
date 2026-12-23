#include "../../../../../include/mallocr.h"
struct _reent;
struct chunk {
	unsigned int previous;
	unsigned int size;
	struct chunk *next, *prev;
};

#define bin(i) ((struct chunk *)&__malloc_av_[2 * (i)])

#define offset(p, n) ((struct chunk *)((char *)(p) + (n)))
/* The memory of a block starts behind its previous and size words. */
#define chunk2mem(p) ((char *)(p) + 8)
#define unlink_chunk(p) do { \
	back = (p)->prev; \
	front = (p)->next; \
	front->prev = back; \
	back->next = front; \
} while (0)

#ifdef OBJECT_0
#define pair(i) bin(i), bin(i)
#define bins(i) pair(i), pair(i+1), pair(i+2), pair(i+3)
#define group(i) bins(i), bins(i+4), bins(i+8), bins(i+12)

/* Each empty bin links to its own header. */
struct chunk *__malloc_av_[258] = {
	0, 0, group(0), group(16), group(32), group(48),
	group(64), group(80), group(96), group(112)
};
unsigned long long __malloc_trim_threshold __attribute__((section(".data"))) = 128 * 1024;
unsigned long long __malloc_top_pad __attribute__((section(".data"))) = 0;
char *__malloc_sbrk_base __attribute__((section(".data"))) = (char *)-1;
unsigned long long __malloc_max_sbrked_mem __attribute__((section(".data"))) = 0;
unsigned long long __malloc_max_total_mem __attribute__((section(".data"))) = 0;
int __malloc_current_mallinfo[10] = { 0 };

extern char *_sbrk_r(struct _reent *r, int increment);
extern void _free_r(struct _reent *r, void *mem);

#define top __malloc_av_[2]
#define arena __malloc_current_mallinfo[0]

void malloc_extend_top(struct _reent *r, unsigned int bytes)
{
	struct chunk *old = top;
	unsigned int old_size = old->size & ~3U;
	char *end = (char *)old + old_size;
	unsigned int size = bytes + __malloc_top_pad + 16;
	char *start, *limit;
	unsigned int alignment, correction;
	unsigned int *fence;
	register unsigned int extent __asm__("$2");
	long long padding;

	if (__malloc_sbrk_base != (char *)-1)
		size = (size + 4095ULL) & ~4095ULL;
	start = _sbrk_r(r, size);
	if (start == (char *)-1)
		return;
	if (start < end) {
		__asm__("" : "+r"(size));
		if (old != bin(0))
			return;
	}
	arena += size;
	if (start == end)
		top->size = (size + old_size) | 1;
	else {
		if (__malloc_sbrk_base == (char *)-1)
			__malloc_sbrk_base = start;
		else
			arena += start - end;
		/* Align the payload to 16 bytes and the new break to a page. */
		alignment = (unsigned int)(start + 8) & 15;
		if (alignment) {
			correction = 16 - alignment;
			start += correction;
		} else
			correction = 0;
		padding = 4096LL - ((unsigned int)(start + size) & 4095);
		__asm__("" : "+r"(padding));
		correction += (int)padding;
		limit = _sbrk_r(r, correction);
		if (limit == (char *)-1)
			return;
		extent = limit - start;
		arena += correction;
		top = (struct chunk *)start;
		top->size = (extent + correction) | 1;
		if (old != bin(0)) {
			if (old_size < 16) {
				top->size = 1;
				return;
			}
			/* Fence off the old region before returning its free space. */
			old_size = (old_size - 12) & ~15U;
			old->size = (old->size & 1) | old_size;
			fence = (unsigned int *)((char *)old + old_size);
			fence[2] = fence[1] = 5;
			if (old_size >= 16)
				_free_r(r, chunk2mem(old));
		}
	}
	if (arena > __malloc_max_sbrked_mem)
		__malloc_max_sbrked_mem = arena;
	if (arena > __malloc_max_total_mem)
		__malloc_max_total_mem = arena;
}

#define bin_index(size) (!(size >> 9) ? size >> 3 : \
				(size >> 9) <= 4 ? 56 + (size >> 6) : \
				(size >> 9) <= 20 ? 91 + (size >> 9) : \
				(size >> 9) <= 84 ? 110 + (size >> 12) : \
				(size >> 9) <= 340 ? 119 + (size >> 15) : \
				(size >> 9) <= 1364 ? 124 + (size >> 18) : 126)
extern void __malloc_lock(struct _reent *r);
extern void __malloc_unlock(struct _reent *r);

#define chunk_size(p) ((p)->size & ~3U)
#define difference(a, b) ((a) < (b) ? -(long long)((b) - (a)) : (long long)((a) - (b)))
#define bitmap (((struct chunk *)__malloc_av_)->size)
#define mark(i) (bitmap |= 1UL << ((i) / 4))

void *_malloc_r(struct _reent *r, unsigned int bytes)
{
	struct chunk *victim;
	unsigned int victim_size;
	int idx;
	struct chunk *current;
	struct chunk *remainder;
	long remainder_size;
	int remainder_index;
	unsigned long block;
	int startidx;
	struct chunk *front;
	struct chunk *back;
	struct chunk *q;
	unsigned int nb = bytes + 19 < 31 ? 16 : (bytes + 19) & ~15U;

	__malloc_lock(r);

	/* Small aligned requests can use their exact bin. */
	if (nb < 504) {
		idx = nb >> 3;
		q = bin(idx);
		victim = q->prev;
		if (victim != q) {
			victim_size = chunk_size(victim);
			back = victim->prev;
			front = victim->next;
			front->prev = back;
			back->next = front;
			offset(victim, victim_size)->size |= 1;
			__malloc_unlock(r);
			return chunk2mem(victim);
		}
		idx += 2;
	} else {
		idx = bin_index(nb);
		current = bin(idx);
		for (victim = current->prev; victim != current; victim = victim->prev) {
			victim_size = chunk_size(victim);
			remainder_size = difference(victim_size, nb);
			if (remainder_size >= 16) {
				--idx;
				break;
			} else if (remainder_size >= 0)
				goto take_large;
		}
		++idx;
	}

	/* Try the last split before searching the bitmap. */
	if ((victim = bin(1)->next) != bin(1)) {
		victim_size = chunk_size(victim);
		remainder_size = difference(victim_size, nb);
		if (remainder_size >= 16) {
			remainder = offset(victim, nb);
			victim->size = nb | 1;
			bin(1)->next = bin(1)->prev = remainder;
			remainder->next = remainder->prev = bin(1);
			remainder->size = remainder_size | 1;
			offset(remainder, remainder_size)->previous = remainder_size;
			__malloc_unlock(r);
			return chunk2mem(victim);
		}
		bin(1)->next = bin(1)->prev = bin(1);
		if (remainder_size >= 0) {
			offset(victim, victim_size)->size |= 1;
			__malloc_unlock(r);
			return chunk2mem(victim);
		}
		if (victim_size < 512) {
			remainder_index = victim_size >> 3;
			mark(remainder_index);
			back = bin(remainder_index);
			front = back->next;
			victim->prev = back;
			victim->next = front;
			front->prev = back->next = victim;
		} else {
			remainder_index = bin_index(victim_size);
			back = bin(remainder_index);
			front = back->next;
			if (front == back)
				mark(remainder_index);
			else {
				while (front != back && victim_size < chunk_size(front))
					front = front->next;
				back = front->prev;
			}
			victim->prev = back;
			victim->next = front;
			front->prev = back->next = victim;
		}
	}

	/* Each bit represents four adjacent bins. */
	if ((block = 1UL << (idx / 4)) <= bitmap) {
		if ((block & bitmap) == 0) {
			idx = (idx & ~3) + 4;
			block <<= 1;
			while ((block & bitmap) == 0) {
				idx += 4;
				block <<= 1;
			}
		}
		for (;;) {
			startidx = idx;
			current = q = bin(idx);
			do {
				for (victim = current->prev; victim != current;
				     victim = victim->prev) {
					victim_size = chunk_size(victim);
					remainder_size = difference(victim_size, nb);
					if (remainder_size >= 16)
						goto split_bin;
					else if (remainder_size >= 0)
						goto take_bin;
				}
				current = offset(current, 8);
				if (idx < 63) {
					current = offset(current, 8);
					++idx;
				}
			} while ((++idx & 3) != 0);
			do {
				if ((startidx & 3) == 0) {
					bitmap &= ~block;
					break;
				}
				--startidx;
				q = offset(q, -8);
			} while (q->next == q);
			if ((block <<= 1) <= bitmap && (block != 0)) {
				while ((block & bitmap) == 0) {
					idx += 4;
					block <<= 1;
				}
			} else
				break;
		}
	}

	/* Extend the arena if the top chunk cannot be split. */
	remainder_size = difference(chunk_size(top), nb);
	if (chunk_size(top) < nb || remainder_size < 16) {
		malloc_extend_top(r, nb);
		remainder_size = difference(chunk_size(top), nb);
		if (chunk_size(top) < nb || remainder_size < 16) {
			__malloc_unlock(r);
			return 0;
		}
	}
	goto use_top;

	/* Keep distinct unlock paths for the three successful bin searches. */
take_large:
	back = victim->prev;
	front = victim->next;
	front->prev = back;
	back->next = front;
	offset(victim, victim_size)->size |= 1;
	__malloc_unlock(r);
	__asm__ volatile("");
	return chunk2mem(victim);

split_bin:
	remainder = offset(victim, nb);
	victim->size = nb | 1;
	back = victim->prev;
	front = victim->next;
	front->prev = back;
	back->next = front;
	bin(1)->next = bin(1)->prev = remainder;
	remainder->next = remainder->prev = bin(1);
	remainder->size = remainder_size | 1;
	offset(remainder, remainder_size)->previous = remainder_size;
	__malloc_unlock(r);
	__asm__ volatile("");
	return chunk2mem(victim);

take_bin:
	offset(victim, victim_size)->size |= 1;
	back = victim->prev;
	front = victim->next;
	front->prev = back;
	back->next = front;
	__malloc_unlock(r);
	__asm__ volatile("");
	return chunk2mem(victim);

use_top:
	victim = top;
	victim->size = nb | 1;
	top = offset(victim, nb);
	top->size = remainder_size | 1;
	__malloc_unlock(r);
	return chunk2mem(victim);
}

__asm__(".text\n.align 3");
#endif

#ifdef OBJECT_1
extern struct chunk *__malloc_av_[258];
extern char *__malloc_sbrk_base __attribute__((section(".data")));
extern int __malloc_current_mallinfo[10];
extern void __malloc_lock(struct _reent *r);
extern void __malloc_unlock(struct _reent *r);
extern char *_sbrk_r(struct _reent *r, int increment);

#define top __malloc_av_[2]

extern unsigned long long __malloc_trim_threshold __attribute__((section(".data")));
extern unsigned long long __malloc_top_pad __attribute__((section(".data")));
int _malloc_trim_r(struct _reent *r, unsigned int pad);

#define mark(i) (((struct chunk *)__malloc_av_)->size |= 1ULL << ((i) / 4))

void _free_r(struct _reent *r, void *mem)
{
	struct chunk *p, *front, *back, *next;
	unsigned int size, previous, following;
	int index, remainder;
	struct chunk **av;
	unsigned int used;

	if (!mem)
		return;
	__malloc_lock(r);
	p = offset(mem, -8);
	size = p->size & ~1U;
	next = offset(p, size);
	following = next->size & ~3U;
	av = __malloc_av_;
	if (next == av[2]) {
		size += following;
		if (!(p->size & 1)) {
			previous = p->previous;
			size += previous;
			p = offset(p, -(int)previous);
			back = p->prev;
			front = p->next;
			front->prev = back;
			/* Keep the join after the final store on a word boundary. */
			__asm__ volatile("" : : "i"(&&link), "r"(front), "r"(back) : "$6");
		link:
			back->next = front;
		}
		p->size = size | 1;
		av[2] = p;
		if (size >= __malloc_trim_threshold)
			_malloc_trim_r(r, __malloc_top_pad);
		__malloc_unlock(r);
		return;
	}
	/* A coalesced last remainder stays in its own bin. */
	used = p->size & 1;
	next->size = following;
	remainder = 0;
	if (!used) {
		previous = p->previous;
		size += previous;
		p = offset(p, -(int)previous);
		if (p->next == bin(1))
			remainder = 1;
		else
			unlink_chunk(p);
	}
	if (!(offset(next, following)->size & 1)) {
		size += following;
		if (!remainder && next->next == bin(1)) {
			remainder = 1;
			bin(1)->next = bin(1)->prev = p;
			p->next = p->prev = bin(1);
		} else
			unlink_chunk(next);
	}
	p->size = size | 1;
	offset(p, size)->previous = size;
	if (!remainder) {
		if (size < 512) {
			index = size >> 3;
			back = bin(index);
			front = back->next;
			p->prev = back;
			p->next = front;
			back->next = p;
			front->prev = p;
			mark(index);
		} else {
			/* Large bins keep chunks in descending size order. */
			index = !(size >> 9) ? size >> 3 :
				(size >> 9) <= 4 ? 56 + (size >> 6) :
				(size >> 9) <= 20 ? 91 + (size >> 9) :
				(size >> 9) <= 84 ? 110 + (size >> 12) :
				(size >> 9) <= 340 ? 119 + (size >> 15) :
				(size >> 9) <= 1364 ? 124 + (size >> 18) : 126;
			back = bin(index);
			front = back->next;
			if (front == back)
				mark(index);
			else {
				while (front != back && size < (front->size & ~3U))
					front = front->next;
				back = front->prev;
			}
			p->prev = back;
			p->next = front;
			back->next = p;
			front->prev = p;
		}
	}
	__malloc_unlock(r);
}

extern unsigned long long __udivdi3(unsigned long long value, unsigned long long divisor);
extern long long __muldi3(long long a, long long b);

int _malloc_trim_r(struct _reent *r, unsigned int pad)
{
	long long size, extra;
	char *end;

	__malloc_lock(r);
	size = top->size & ~3U;
	/* Round down to whole pages while retaining a minimum chunk. */
	extra = __muldi3(__udivdi3(size - pad - 16 + 4095, 4096) - 1, 4096);
	if (extra < 4096)
		goto unchanged;
	end = _sbrk_r(r, 0);
	if (end != (char *)top + size)
		goto unchanged;
	if (_sbrk_r(r, -extra) == (char *)-1) {
		end = _sbrk_r(r, 0);
		size = end - (char *)top;
		if (size >= 16) {
			__malloc_current_mallinfo[0] = end - __malloc_sbrk_base;
			top->size = size | 1;
		}
unchanged:
		__malloc_unlock(r);
		return 0;
	}
	top->size = (size - extra) | 1;
	__malloc_current_mallinfo[0] -= extra;
	__malloc_unlock(r);
	return 1;
}

__asm__(".text\n.align 3");
#endif

#ifdef OBJECT_2
struct _reent;
extern void *_malloc_r(struct _reent *r, unsigned int size);
extern void *memset(void *dst, int c, unsigned int n);

void *_calloc_r(struct _reent *r, unsigned int count, unsigned int size)
{
	unsigned int *block = _malloc_r(r, count * size);
	unsigned int bytes;
	register unsigned int header __asm__("$3");
	unsigned int *p;

	if (!block) {
		__asm__ volatile("");
		return 0;
	}
	header = block[-1];
	__asm__("" : "+r"(header));
	bytes = (header & ~3U) - sizeof(unsigned int);
	if (bytes <= 36) {
		p = block;
		if (bytes >= 20) {
			*p++ = 0;
			*p++ = 0;
			if (bytes >= 28) {
				*p++ = 0;
				*p++ = 0;
				if (bytes >= 36) {
					*p++ = 0;
					*p++ = 0;
				}
			}
		}
		*p++ = 0;
		*p++ = 0;
		*p = 0;
	} else
		memset(block, 0, bytes);
	return block;
}

__asm__(".text\n.align 3");
#endif

#ifdef OBJECT_3
extern struct chunk *__malloc_av_[258];
extern void __malloc_lock(struct _reent *r);
extern void __malloc_unlock(struct _reent *r);

#define top __malloc_av_[2]

extern void *_malloc_r(struct _reent *r, unsigned int request);
extern void _free_r(struct _reent *r, void *mem);
extern void *memcpy(void *dst, const void *src, unsigned int n);

/* Small chunks contain three words plus up to three pairs of words. */
#define chunk_size(p) ((p)->size & ~3U)
#define copy_data(dest, finish) do { \
	unsigned int count = old_size - 4; \
	if (count <= 36) { \
		unsigned int *src = mem, *dst = result; \
		if (count >= 20) { \
			dst = (dest); \
			*dst++ = *src++; \
			*dst++ = *src++; \
			if (count >= 28) { \
				*dst++ = *src++; \
				*dst++ = *src++; \
				if (count >= 36) { \
					*dst++ = *src++; \
					*dst++ = *src++; \
				} \
			} \
		} \
		*dst++ = *src++; \
		*dst++ = *src++; \
		*dst = *src; \
		finish; \
	} else \
		memcpy(result, mem, count); \
} while (0)

/* Keep the chunk and its payload distinct through both in-place growth paths. */
void *_realloc_r(struct _reent *r, void *mem, unsigned int request)
{
	struct chunk *old, *p, *next, *prev, *rest;
	register struct chunk *front __asm__("$6"), *back __asm__("$2");
	unsigned int old_size, size, bytes, following, previous, remaining;
	void *result;
	unsigned int flags, combined;
	register unsigned int total __asm__("$3");
	register void *payload __asm__("$18");

	if (!mem)
		return _malloc_r(r, request);
	__malloc_lock(r);
	p = old = offset(mem, -8);
	size = old_size = chunk_size(old);
	bytes = request + 19 < 31 ? 16 : (request + 19) & ~15U;
	if (old_size < bytes) {
		next = offset(old, old_size);
		__asm__("" : "+r"(next) : "r"(p), "r"(mem), "r"(old_size), "r"(bytes) : "$6", "$20");
		if (next == top || !(offset(next, next->size & ~1U)->size & 1)) {
			following = chunk_size(next);
			if (next == top) {
				if (following + size >= bytes + 16) {
					size += following;
					top = offset(old, bytes);
					top->size = (size - bytes) | 1;
					old->size = (old->size & 1) | bytes;
					__malloc_unlock(r);
					return chunk2mem(old);
				}
			} else if (following + size >= bytes) {
				front = next->next;
				__asm__("" : "+r"(front));
				size += following;
				back = next->prev;
				result = chunk2mem(old);
				front->prev = back;
				back->next = front;
				goto split;
			}
		} else {
			next = 0;
			__asm__("" : "+r"(mem));
			following = 0;
		}
		if (!(old->size & 1)) {
			prev = offset(old, -old->previous);
			previous = chunk_size(prev);
			__asm__("" : "+r"(prev) : "r"(old_size), "r"(bytes) : "$17");
			if (next) {
				if (next == top) {
					if (following + previous + size >= bytes + 16) {
						size += following + previous;
						unlink_chunk(prev);
						p = prev;
						result = chunk2mem(p);
						copy_data(result, (void)0);
						top = offset(p, bytes);
						top->size = (size - bytes) | 1;
						p->size = (p->size & 1) | bytes;
						__malloc_unlock(r);
						return result;
					}
				} else if ((combined = following + previous + size) >= bytes) {
					register unsigned int extent __asm__("$5") = combined;
					p = prev;
					front = next->next;
					__asm__("" : "+r"(front), "+r"(p) : "r"(prev) : "$2");
					back = next->prev;
					__asm__("" : "+r"(extent), "+r"(p) : "r"(back));
					size = extent;
					result = chunk2mem(p);
					__asm__("" :  : "r"(result));
					front->prev = back;
					back->next = front;
					back = prev->prev;
					front = prev->next;
					goto move_previous;
				}
			}
			if (prev && (total = previous + size) >= bytes) {
				back = prev->prev;
				__asm__("" : "+r"(back), "+r"(prev) : "r"(old_size), "r"(bytes));
				front = prev->next;
				p = prev;
				__asm__("" : "+r"(total) : "r"(front), "r"(p));
				size = total;
				__asm__("" : "+r"(p) : "r"(size));
				result = chunk2mem(p);
			move_previous:
				front->prev = back;
				back->next = front;
				copy_data((void *)(chunk2mem(p)), { flags = prev->size; goto split_flags; });
				goto split;
			}
		}
		result = _malloc_r(r, request);
		if (!result) {
			__malloc_unlock(r);
			return 0;
		}
		p = offset(result, -8);
		if (p == offset(old, old->size & ~1U)) {
			__asm__("" : : "r"(p) : "$4");
			size += chunk_size(p);
			p = old;
			result = chunk2mem(p);
			goto split;
		} else {
			copy_data(result, (void)0);
			_free_r(r, mem);
			__malloc_unlock(r);
			return result;
		}
	}
	result = chunk2mem(p);
split:
	flags = p->size;
split_flags:
	payload = result;
	__asm__("" : "+r"(payload));
	remaining = size - bytes;
	if (remaining >= 16) {
		rest = offset(p, bytes);
		p->size = (flags & 1) | bytes;
		rest->size = remaining | 1;
		offset(rest, remaining)->size |= 1;
		_free_r(r, chunk2mem(rest));
	} else {
		p->size = (flags & 1) | size;
		offset(p, size)->size |= 1;
	}
	__malloc_unlock(r);
	return payload;
}

__asm__(".text\n.align 3");

#endif
