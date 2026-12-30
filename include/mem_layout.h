#ifndef MEM_LAYOUT_H
#define MEM_LAYOUT_H

/**
 * Header in front of each block of the local stack.
 * @behavior memAlloc writes it for pool 0 and returns the address behind it. memFree checks both tags and that the block
 * is the newest one before it pops it.
 */
typedef struct {
	/** First half of the tag text, LOCA. */
	int tag0;
	/** Second half of the tag text, LMEM. */
	int tag1;
	/** Bytes of the block without this header. */
	int size;
	/** Address of this header, which is the local cursor while the block is the newest. */
	char *self;
} MemLocalHeader;

#endif
