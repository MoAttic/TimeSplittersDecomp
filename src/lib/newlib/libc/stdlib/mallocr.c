#include "../../../../../include/mallocr.h"
#include "../../../../../include/libc_reent.h"
#include "../../../../../include/libgcc2.h"
#include "../../../../../include/mlock.h"
#include "../../../../../include/fx.h"
#include "../../../../../include/game_libc.h"
struct _reent;
/**
 * Header of one heap block in the dlmalloc arena.
 * @behavior A block MUST start with previous and size; the caller's memory starts at next, which is used as a link only
 * while the block is free. previous is the size of the block below, valid only when that block is free. size is the
 * block size in bytes, a multiple of 16, with bit 0 set while the block below is in use. next and prev are the forward
 * and backward links of a free bin.
 */
struct chunk {
	unsigned int previous;
	unsigned int size;
	struct chunk *next, *prev;
};

/* The allocator is the dlmalloc 2.6 of newlib. A free chunk is linked through next (fd) and prev (bk). */
#define bin(i) ((struct chunk *)&__malloc_av_[2 * (i)])
#define top __malloc_av_[2]
#define initial_top bin(0)
#define last_remainder bin(1)

#define offset(p, n) ((struct chunk *)((char *)(p) + (n)))
/* The memory of a block starts behind its previous and size words. */
#define chunk2mem(p) ((void *)((char *)(p) + 8))
#define mem2chunk(mem) ((struct chunk *)((char *)(mem) - 8))
#define chunk_size(p) ((p)->size & ~3U)
#define set_head_size(p, n) ((p)->size = ((p)->size & 1) | (n))
#define set_inuse_at(p, n) (offset(p, n)->size |= 1)
#define difference(a, b) ((unsigned long)(a) < (unsigned long)(b) ? -(long)((b) - (a)) : (long)((a) - (b)))
#define unlink_chunk(p, back, front) { \
	back = (p)->prev; \
	front = (p)->next; \
	front->prev = back; \
	back->next = front; \
}
#define link_last_remainder(p) { \
	last_remainder->next = last_remainder->prev = (p); \
	(p)->next = (p)->prev = last_remainder; \
}
#define bin_index(size) (((size) >> 9) == 0 ? (size) >> 3 : \
	((size) >> 9) <= 4 ? 56 + ((size) >> 6) : \
	((size) >> 9) <= 20 ? 91 + ((size) >> 9) : \
	((size) >> 9) <= 84 ? 110 + ((size) >> 12) : \
	((size) >> 9) <= 340 ? 119 + ((size) >> 15) : \
	((size) >> 9) <= 1364 ? 124 + ((size) >> 18) : 126)
/* Each bit represents four adjacent bins. */
#define binblocks (((struct chunk *)__malloc_av_)->size)
#define mark_binblock(i) (binblocks |= 1UL << ((i) / 4))
/* Large bins keep chunks in descending size order. */
#define frontlink(p, size, index, back, front) { \
	if ((size) < 512) { \
		index = (size) >> 3; \
		mark_binblock(index); \
		back = bin(index); \
		front = back->next; \
		(p)->prev = back; \
		(p)->next = front; \
		front->prev = back->next = (p); \
	} else { \
		index = bin_index(size); \
		back = bin(index); \
		front = back->next; \
		if (front == back) \
			mark_binblock(index); \
		else { \
			while (front != back && (size) < chunk_size(front)) \
				front = front->next; \
			back = front->prev; \
		} \
		(p)->prev = back; \
		(p)->next = front; \
		front->prev = back->next = (p); \
	} \
}
/* Small chunks hold three words plus up to three more pairs, cleared or copied in line. */
#define MALLOC_ZERO(dest, nbytes) do { \
	unsigned int zero_size = (nbytes); \
	if (zero_size <= 36) { \
		unsigned int *to = (unsigned int *)(dest); \
		if (zero_size >= 20) { \
			*to++ = 0; \
			*to++ = 0; \
			if (zero_size >= 28) { \
				*to++ = 0; \
				*to++ = 0; \
				if (zero_size >= 36) { \
					*to++ = 0; \
					*to++ = 0; \
				} \
			} \
		} \
		*to++ = 0; \
		*to++ = 0; \
		*to = 0; \
	} else \
		memset((dest), 0, zero_size); \
} while (0)
#define MALLOC_COPY(dest, src, nbytes) do { \
	unsigned int copy_size = (nbytes); \
	if (copy_size <= 36) { \
		unsigned int *from = (unsigned int *)(src); \
		unsigned int *to = (unsigned int *)(dest); \
		if (copy_size >= 20) { \
			*to++ = *from++; \
			*to++ = *from++; \
			if (copy_size >= 28) { \
				*to++ = *from++; \
				*to++ = *from++; \
				if (copy_size >= 36) { \
					*to++ = *from++; \
					*to++ = *from++; \
				} \
			} \
		} \
		*to++ = *from++; \
		*to++ = *from++; \
		*to = *from; \
	} else \
		memcpy((dest), (src), copy_size); \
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


#define arena __malloc_current_mallinfo[0]

/**
 * Grows the top chunk with memory from _sbrk_r.
 * @behavior MUST page align the new break after the first call, MUST fence off and free the old top when the new memory
 * is not adjacent, and MUST update the arena statistics. A failed _sbrk_r leaves the top chunk unchanged.
 * @param r reentrancy state passed to _sbrk_r.
 * @param nb request size in bytes that the top chunk has to serve.
 */
void malloc_extend_top(struct _reent *r, unsigned int nb)
{
	char *brk;
	unsigned int front_misalign;
	unsigned int correction;
	char *new_brk;
	unsigned int top_size;
	struct chunk *old_top = top;
	unsigned int old_top_size = chunk_size(old_top);
	char *old_end = (char *)offset(old_top, old_top_size);
	unsigned int sbrk_size = nb + __malloc_top_pad + 16;
	unsigned long pagesz = 4096;

	if (__malloc_sbrk_base != (char *)-1)
		sbrk_size = (sbrk_size + (pagesz - 1)) & ~(pagesz - 1);
	brk = _sbrk_r(r, sbrk_size);
	if (brk == (char *)-1 || (brk < old_end && old_top != initial_top))
		return;
	arena += sbrk_size;
	if (brk == old_end) {
		top_size = sbrk_size + old_top_size;
		top->size = top_size | 1;
	} else {
		if (__malloc_sbrk_base == (char *)-1)
			__malloc_sbrk_base = brk;
		else
			arena += brk - old_end;
		/* Align the payload to 16 bytes and the new break to a page. */
		front_misalign = (unsigned int)chunk2mem(brk) & 15;
		if (front_misalign > 0) {
			correction = 16 - front_misalign;
			brk += correction;
		} else
			correction = 0;
		correction += pagesz - ((unsigned int)(brk + sbrk_size) & (pagesz - 1));
		new_brk = _sbrk_r(r, correction);
		if (new_brk == (char *)-1)
			return;
		arena += correction;
		top = (struct chunk *)brk;
		top_size = new_brk - brk + correction;
		top->size = top_size | 1;
		if (old_top != initial_top) {
			if (old_top_size < 16) {
				top->size = 1;
				return;
			}
			/* Fence off the old region before returning its free space. */
			old_top_size = (old_top_size - 12) & ~15U;
			set_head_size(old_top, old_top_size);
			offset(old_top, old_top_size)->size = 5;
			offset(old_top, old_top_size + 4)->size = 5;
			if (old_top_size >= 16)
				_free_r(r, chunk2mem(old_top));
		}
	}
	if ((unsigned long)arena > __malloc_max_sbrked_mem)
		__malloc_max_sbrked_mem = arena;
	if ((unsigned long)arena > __malloc_max_total_mem)
		__malloc_max_total_mem = arena;
}

/**
 * Allocates a block from the free bins or the top chunk.
 * @behavior MUST hold the malloc lock while touching the arena and MUST return memory aligned to 16 bytes. It tries the
 * exact bin, the last remainder, larger bins and then the top chunk.
 * @hazard A request near the 32 bit limit wraps when padded and yields a small block.
 * @param r reentrancy state for the lock and _sbrk_r.
 * @param bytes requested size.
 * @return the block, or null when the arena cannot grow.
 */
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

	/* Small requests can use their exact bin. */
	if (nb < 504) {
		idx = nb >> 3;
		q = bin(idx);
		victim = q->prev;
		if (victim != q) {
			victim_size = chunk_size(victim);
			unlink_chunk(victim, back, front);
			set_inuse_at(victim, victim_size);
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
			} else if (remainder_size >= 0) {
				unlink_chunk(victim, back, front);
				set_inuse_at(victim, victim_size);
				__malloc_unlock(r);
				return chunk2mem(victim);
			}
		}
		++idx;
	}

	/* Try the last split before searching the bitmap. */
	if ((victim = last_remainder->next) != last_remainder) {
		victim_size = chunk_size(victim);
		remainder_size = difference(victim_size, nb);
		if (remainder_size >= 16) {
			remainder = offset(victim, nb);
			victim->size = nb | 1;
			link_last_remainder(remainder);
			remainder->size = remainder_size | 1;
			offset(remainder, remainder_size)->previous = remainder_size;
			__malloc_unlock(r);
			return chunk2mem(victim);
		}
		last_remainder->next = last_remainder->prev = last_remainder;
		if (remainder_size >= 0) {
			set_inuse_at(victim, victim_size);
			__malloc_unlock(r);
			return chunk2mem(victim);
		}
		frontlink(victim, victim_size, remainder_index, back, front);
	}

	if ((block = 1UL << (idx / 4)) <= binblocks) {
		if ((block & binblocks) == 0) {
			idx = (idx & ~3) + 4;
			block <<= 1;
			while ((block & binblocks) == 0) {
				idx += 4;
				block <<= 1;
			}
		}
		for (;;) {
			startidx = idx;
			current = q = bin(idx);
			do {
				for (victim = current->prev; victim != current; victim = victim->prev) {
					victim_size = chunk_size(victim);
					remainder_size = difference(victim_size, nb);
					if (remainder_size >= 16) {
						remainder = offset(victim, nb);
						victim->size = nb | 1;
						unlink_chunk(victim, back, front);
						link_last_remainder(remainder);
						remainder->size = remainder_size | 1;
						offset(remainder, remainder_size)->previous = remainder_size;
						__malloc_unlock(r);
						return chunk2mem(victim);
					} else if (remainder_size >= 0) {
						set_inuse_at(victim, victim_size);
						unlink_chunk(victim, back, front);
						__malloc_unlock(r);
						return chunk2mem(victim);
					}
				}
				current = offset(current, 8);
				if (idx < 63) {
					current = offset(current, 8);
					++idx;
				}
			} while ((++idx & 3) != 0);
			do {
				if ((startidx & 3) == 0) {
					binblocks &= ~block;
					break;
				}
				--startidx;
				q = offset(q, -8);
			} while (q->next == q);
			if ((block <<= 1) <= binblocks && (block != 0)) {
				while ((block & binblocks) == 0) {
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
	victim = top;
	victim->size = nb | 1;
	top = offset(victim, nb);
	top->size = remainder_size | 1;
	__malloc_unlock(r);
	return chunk2mem(victim);
}

#endif

#ifdef OBJECT_1

int _malloc_trim_r(struct _reent *r, unsigned int pad);

/**
 * Returns a block to the arena.
 * @behavior MUST ignore null, MUST merge with free neighbours, and MUST trim the arena when the top chunk reaches the
 * trim threshold.
 * @hazard mem MUST be a live block of this allocator; no check is made.
 * @param r reentrancy state for the lock.
 * @param mem block from _malloc_r, _calloc_r or _realloc_r, or null.
 */
void _free_r(struct _reent *r, void *mem)
{
	struct chunk *p;
	unsigned int hd;
	unsigned int sz;
	int idx;
	struct chunk *next;
	unsigned int nextsz;
	unsigned int prevsz;
	struct chunk *bck;
	struct chunk *fwd;
	int islr;

	if (mem == 0)
		return;
	__malloc_lock(r);
	p = mem2chunk(mem);
	hd = p->size;
	sz = hd & ~1U;
	next = offset(p, sz);
	nextsz = chunk_size(next);
	if (next == top) {
		sz += nextsz;
		if (!(hd & 1)) {
			prevsz = p->previous;
			p = offset(p, -(long)prevsz);
			sz += prevsz;
			unlink_chunk(p, bck, fwd);
		}
		p->size = sz | 1;
		top = p;
		if ((unsigned long)sz >= __malloc_trim_threshold)
			_malloc_trim_r(r, __malloc_top_pad);
		__malloc_unlock(r);
		return;
	}
	/* A coalesced last remainder stays in its own bin. */
	next->size = nextsz;
	islr = 0;
	if (!(hd & 1)) {
		prevsz = p->previous;
		p = offset(p, -(long)prevsz);
		sz += prevsz;
		if (p->next == last_remainder)
			islr = 1;
		else
			unlink_chunk(p, bck, fwd);
	}
	if (!(offset(next, nextsz)->size & 1)) {
		sz += nextsz;
		if (!islr && next->next == last_remainder) {
			islr = 1;
			link_last_remainder(p);
		} else
			unlink_chunk(next, bck, fwd);
	}
	p->size = sz | 1;
	offset(p, sz)->previous = sz;
	if (!islr)
		frontlink(p, sz, idx, bck, fwd);
	__malloc_unlock(r);
}

/**
 * Gives whole pages at the end of the arena back through _sbrk_r.
 * @behavior MUST keep at least pad bytes plus a minimum chunk on top and MUST release nothing when the break was moved
 * by someone else.
 * @param r reentrancy state for the lock and _sbrk_r.
 * @param pad bytes to keep free on top.
 * @return 1 when memory was released, else 0.
 */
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

#endif

#ifdef OBJECT_2

/**
 * Allocates a zeroed array.
 * @behavior MUST clear the whole usable block, in line for blocks up to 36 bytes and with memset above.
 * @hazard count times size is not checked for overflow.
 * @param r reentrancy state.
 * @param count number of elements.
 * @param size bytes per element.
 * @return the block, or null.
 */
void *_calloc_r(struct _reent *r, unsigned int count, unsigned int size)
{
	struct chunk *p;
	unsigned int csz;
	unsigned int sz = count * size;
	void *mem = _malloc_r(r, sz);

	if (mem == 0)
		return 0;
	else {
		p = mem2chunk(mem);
		csz = chunk_size(p);
		MALLOC_ZERO(mem, csz - sizeof(unsigned int));
		return mem;
	}
}

#endif

#ifdef OBJECT_3

/**
 * Resizes a block, moving it only when it cannot grow in place.
 * @behavior A null oldmem MUST allocate. Growth MUST try the following chunk, then the preceding one, then a new block.
 * Excess of 16 bytes or more MUST be freed. A failure MUST leave the old block valid.
 * @hazard oldmem MUST NOT be used after a successful call that returns a different address.
 * @param r reentrancy state.
 * @param oldmem live block of this allocator, or null.
 * @param bytes new size.
 * @return the resized block, or null.
 */
void *_realloc_r(struct _reent *r, void *oldmem, unsigned int bytes)
{
	unsigned int nb;
	struct chunk *oldp;
	unsigned int oldsize;
	struct chunk *newp;
	unsigned int newsize;
	void *newmem;
	struct chunk *next;
	unsigned int nextsize;
	struct chunk *prev;
	unsigned int prevsize;
	struct chunk *remainder;
	unsigned int remainder_size;
	struct chunk *bck;
	struct chunk *fwd;

	if (oldmem == 0)
		return _malloc_r(r, bytes);
	__malloc_lock(r);
	newp = oldp = mem2chunk(oldmem);
	newsize = oldsize = chunk_size(oldp);
	nb = bytes + 19 < 31 ? 16 : (bytes + 19) & ~15U;
	if ((long)oldsize < (long)nb) {
		next = offset(oldp, oldsize);
		if (next == top || !(offset(next, next->size & ~1U)->size & 1)) {
			nextsize = chunk_size(next);
			if (next == top) {
				if ((long)(nextsize + newsize) >= (long)(nb + 16)) {
					newsize += nextsize;
					top = offset(oldp, nb);
					top->size = (newsize - nb) | 1;
					set_head_size(oldp, nb);
					__malloc_unlock(r);
					return chunk2mem(oldp);
				}
			} else if ((long)(nextsize + newsize) >= (long)nb) {
				unlink_chunk(next, bck, fwd);
				newsize += nextsize;
				goto split;
			}
		} else {
			next = 0;
			nextsize = 0;
		}
		if (!(oldp->size & 1)) {
			prev = offset(oldp, -(long)oldp->previous);
			prevsize = chunk_size(prev);
			if (next != 0) {
				if (next == top) {
					if ((long)(nextsize + prevsize + newsize) >= (long)(nb + 16)) {
						unlink_chunk(prev, bck, fwd);
						newp = prev;
						newsize += prevsize + nextsize;
						newmem = chunk2mem(newp);
						MALLOC_COPY(newmem, oldmem, oldsize - 4);
						top = offset(newp, nb);
						top->size = (newsize - nb) | 1;
						set_head_size(newp, nb);
						__malloc_unlock(r);
						return newmem;
					}
				} else if ((long)(nextsize + prevsize + newsize) >= (long)nb) {
					unlink_chunk(next, bck, fwd);
					unlink_chunk(prev, bck, fwd);
					newp = prev;
					newsize += nextsize + prevsize;
					newmem = chunk2mem(newp);
					MALLOC_COPY(newmem, oldmem, oldsize - 4);
					goto split;
				}
			}
			if (prev != 0 && (long)(prevsize + newsize) >= (long)nb) {
				unlink_chunk(prev, bck, fwd);
				newp = prev;
				newsize += prevsize;
				newmem = chunk2mem(newp);
				MALLOC_COPY(newmem, oldmem, oldsize - 4);
				goto split;
			}
		}
		newmem = _malloc_r(r, bytes);
		if (newmem == 0) {
			__malloc_unlock(r);
			return 0;
		}
		if ((newp = mem2chunk(newmem)) == offset(oldp, oldp->size & ~1U)) {
			newsize += chunk_size(newp);
			newp = oldp;
			goto split;
		}
		MALLOC_COPY(newmem, oldmem, oldsize - 4);
		_free_r(r, oldmem);
		__malloc_unlock(r);
		return newmem;
	}

split:
	remainder_size = newsize - nb;
	if (remainder_size >= 16) {
		remainder = offset(newp, nb);
		set_head_size(newp, nb);
		remainder->size = remainder_size | 1;
		set_inuse_at(remainder, remainder_size);
		_free_r(r, chunk2mem(remainder));
	} else {
		set_head_size(newp, newsize);
		set_inuse_at(newp, newsize);
	}
	__malloc_unlock(r);
	return chunk2mem(newp);
}

#endif
